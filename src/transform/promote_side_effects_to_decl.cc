// Copyright 2021 The Tint Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "src/transform/promote_side_effects_to_decl.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/call.h"
#include "src/sem/expression.h"
#include "src/sem/for_loop_statement.h"
#include "src/sem/function.h"
#include "src/sem/if_statement.h"
#include "src/sem/statement.h"
#include "src/sem/type_constructor.h"
#include "src/transform/manager.h"
#include "src/utils/reverse.h"
#include "src/utils/scoped_assignment.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::PromoteSideEffectsToDecl);
TINT_INSTANTIATE_TYPEINFO(tint::transform::PromoteSideEffectsToDecl::Config);

namespace tint::transform {
namespace {
using Config = PromoteSideEffectsToDecl::Config;

/// Base state class for common members
class StateBase {
 protected:
  CloneContext& ctx;
  const Config& cfg;
  ProgramBuilder& b;

  /// Expressions marked as no longer having side-effects
  std::unordered_set<const ast::Expression*> no_side_effects;

  // Returns true if at least one arg of `binary_expr` can be affected by
  // side-effects.
  bool CanReceiveSideEffects(const ast::BinaryExpression* binary_expr) const {
    auto& sem = ctx.src->Sem();
    auto* lhs = sem.Get(binary_expr->lhs);
    auto* rhs = sem.Get(binary_expr->rhs);
    auto can_receive_side_effects = [](const sem::Expression* e) {
      // For now, only constant values cannot receive side effects
      return !e->ConstantValue().IsValid();
    };
    return can_receive_side_effects(lhs) && can_receive_side_effects(rhs);
  }

  StateBase(CloneContext& ctx_in, const Config& cfg_in)
      : ctx(ctx_in), cfg(cfg_in), b(*ctx_in.dst) {}
};

struct ExpressionsToDecls : Castable<PromoteSideEffectsToDecl, Transform> {
  class State;
  void Run(CloneContext& ctx, const DataMap& inputs, DataMap&) const override;
};

class ExpressionsToDecls::State : public StateBase {
  /// Holds information about a for-loop that needs to be decomposed into a
  /// loop, so that declaration statements can be inserted before the
  /// condition expression or continuing statement.
  struct LoopInfo {
    ast::StatementList cond_decls;
    ast::StatementList cont_decls;
  };

  /// Holds information about 'if's with 'else-if' statements that need to be
  /// decomposed into 'if {else}' so that declaration statements can be
  /// inserted before the condition expression.
  struct IfInfo {
    /// Info for each else-if that needs decomposing
    struct ElseIfInfo {
      /// Decls to insert before condition
      ast::StatementList cond_decls;
    };

    /// 'else if's that need to be decomposed to 'else { if }'
    std::unordered_map<const sem::ElseStatement*, ElseIfInfo> else_ifs;
  };

  /// For-loops that need to be decomposed to loops.
  std::unordered_map<const sem::ForLoopStatement*, LoopInfo> loops;

  /// If statements with 'else if's that need to be decomposed to 'else { if
  /// }'
  std::unordered_map<const sem::IfStatement*, IfInfo> ifs;

  ///// Expressions marked as no longer having side-effects
  // std::unordered_set<const ast::Expression*> no_side_effects;

  /// Expressions to hoist to a let, keyed off the owning statement so that the
  /// root-most expression of the statement is hoisted.
  std::vector<std::pair<const sem::Statement*, const ast::Expression*>>
      hoist_to_lets;

  // Inserts `decl` before `sem_expr`, possibly marking a for-loop to be
  // converted to a loop, or an else-if to an else { if }.
  bool InsertBefore(const sem::Expression* sem_expr,
                    const ast::VariableDeclStatement* decl) {
    auto* sem_stmt = sem_expr->Stmt();
    auto* stmt = sem_stmt->Declaration();

    if (auto* else_if = sem_stmt->As<sem::ElseStatement>()) {
      // Expression used in 'else if' condition.
      // Need to convert 'else if' to 'else { if }'.
      auto& if_info = ifs[else_if->Parent()->As<sem::IfStatement>()];
      if_info.else_ifs[else_if].cond_decls.push_back(decl);
      return true;
    }

    if (auto* fl = sem_stmt->As<sem::ForLoopStatement>()) {
      // Expression used in for-loop condition.
      // For-loop needs to be decomposed to a loop.
      loops[fl].cond_decls.emplace_back(decl);
      return true;
    }

    auto* parent = sem_stmt->Parent();  // The statement's parent
    if (auto* block = parent->As<sem::BlockStatement>()) {
      // Expression's statement sits in a block. Simple case.
      // Insert the decl before the parent statement
      ctx.InsertBefore(block->Declaration()->statements, stmt, decl);
      return true;
    }

    if (auto* fl = parent->As<sem::ForLoopStatement>()) {
      // Expression is used in a for-loop. These require special care.
      if (fl->Declaration()->initializer == stmt) {
        // Expression used in for-loop initializer.
        // Insert the let above the for-loop.
        ctx.InsertBefore(fl->Block()->Declaration()->statements,
                         fl->Declaration(), decl);
        return true;
      }

      if (fl->Declaration()->continuing == stmt) {
        // Expression used in for-loop continuing.
        // For-loop needs to be decomposed to a loop.
        loops[fl].cont_decls.emplace_back(decl);
        return true;
      }

      TINT_ICE(Transform, b.Diagnostics())
          << "unhandled use of expression in for-loop";
      return false;
    }

    TINT_ICE(Transform, b.Diagnostics())
        << "unhandled expression parent statement type: "
        << parent->TypeInfo().name;
    return false;
  }

  // Hoists `expr` to a `let` or `var` with optional `decl_name`, inserting it
  // before `before_expr`.
  bool HoistToDeclBefore(const sem::Expression* before_expr,
                         const ast::Expression* expr,
                         bool as_const,
                         const char* decl_name = "") {
    // Construct the let/var that holds the hoisted expr
    auto name = b.Symbols().New(decl_name);
    auto* v = as_const ? b.Const(name, nullptr, ctx.Clone(expr))
                       : b.Var(name, nullptr, ctx.Clone(expr));
    auto* decl = b.Decl(v);

    if (!InsertBefore(before_expr, decl)) {
      return false;
    }

    // Replace the initializer expression with a reference to the let
    ctx.Replace(expr, b.Expr(name));
    return true;
  }

  // Hoists array and structure initializers to a constant variable, declared
  // just before the statement of usage.
  bool TypeConstructorToLet(const ast::CallExpression* expr) {
    auto* ctor = ctx.src->Sem().Get(expr);
    if (!ctor->Target()->Is<sem::TypeConstructor>()) {
      return true;
    }
    auto* sem_stmt = ctor->Stmt();
    if (!sem_stmt) {
      // Expression is outside of a statement. This usually means the
      // expression is part of a global (module-scope) constant declaration.
      // These must be constexpr, and so cannot contain the type of
      // expressions that must be sanitized.
      return true;
    }

    auto* stmt = sem_stmt->Declaration();

    if (auto* src_var_decl = stmt->As<ast::VariableDeclStatement>()) {
      if (src_var_decl->variable->constructor == expr) {
        // This statement is just a variable declaration with the
        // initializer as the constructor value. This is what we're
        // attempting to transform to, and so ignore.
        return true;
      }
    }

    auto* src_ty = ctor->Type();
    if (!src_ty->IsAnyOf<sem::Array, sem::Struct>()) {
      // We only care about array and struct initializers
      return true;
    }

    return HoistToDeclBefore(ctor, expr, true);
  }

  // Extracts array and matrix values that are dynamically indexed to a
  // temporary `var` local that is then indexed.
  bool DynamicIndexToVar(const ast::IndexAccessorExpression* access_expr) {
    auto* index_expr = access_expr->index;
    auto* object_expr = access_expr->object;
    auto& sem = ctx.src->Sem();

    if (sem.Get(index_expr)->ConstantValue()) {
      // Index expression resolves to a compile time value.
      // As this isn't a dynamic index, we can ignore this.
      return true;
    }

    auto* indexed = sem.Get(object_expr);
    if (!indexed->Type()->IsAnyOf<sem::Array, sem::Matrix>()) {
      // We only care about array and matrices.
      return true;
    }

    // TODO(bclayton): group multiple accesses in the same object.
    // e.g. arr[i] + arr[i+1] // Don't create two vars for this
    return HoistToDeclBefore(indexed, object_expr, false, "var_for_index");
  }

  // To ensure evaluation order, hoists the lhs of side-effecting non-logical
  // binary expressions to a let. Logical binary expressions are scheduled for
  // later decomposition to ensure short-circuiting behaviour.
  bool BinaryToLet(const ast::BinaryExpression* binary_expr) {
    auto& sem = ctx.src->Sem();
    auto* lhs = sem.Get(binary_expr->lhs);
    auto* rhs = sem.Get(binary_expr->rhs);

    // Determine if lhs has side-effects. If lhs is a binary expression, we may
    // have hoisted it to a let, so check no_side_effects as well.
    const bool lhs_has_se =
        lhs->HasSideEffects() && !no_side_effects.count(binary_expr->lhs);

    const bool rhs_has_se = rhs->HasSideEffects();

    if (!CanReceiveSideEffects(binary_expr)) {
      if (!lhs_has_se && !rhs_has_se) {
        no_side_effects.insert(binary_expr);
      }
      return true;
    }

    if (!binary_expr->IsLogical()) {
      // Regular binary operation, no short-circuiting required

      if (lhs_has_se || rhs_has_se) {
        // If lhs or rhs have side-effects, it's enough to hoist only the lhs
        // to a let.
        auto* sem_expr = sem.Get(binary_expr);
        if (!HoistToDeclBefore(sem_expr, binary_expr->lhs, true)) {
          return false;
        }
      }

      // We may have hoisted lhs to a let, but rhs may still have side-effects.
      if (!rhs_has_se) {
        no_side_effects.insert(binary_expr);
      }

    } else {
      // During this pass, hoist root-most logical binary expressions that
      // are not in a variable decl to a let. We then decompose them in
      // ExpressionsToDecls.
      // TODO(amaiorano): Support more than just VariableDecl: Call, If, Return,
      // and Switch.
      if (lhs_has_se || rhs_has_se) {
        auto* sem_stmt = sem.Get(binary_expr)->Stmt();
        auto* stmt = sem_stmt->Declaration();
        if (!(stmt->Is<ast::VariableDeclStatement>() &&
              sem_stmt->Parent()->Is<sem::BlockStatement>())) {
          // We process children before parentsorder, so only check the back of
          // the vector.
          if (!hoist_to_lets.empty() &&
              hoist_to_lets.back().first == sem_stmt) {
            hoist_to_lets.back().second = binary_expr;
          } else {
            hoist_to_lets.emplace_back(sem_stmt, binary_expr);
          }
        }
      }
    }

    return true;
  }

  // Hoists expressions in `hoist_to_lets` to lets.
  bool HoistToLets() {
    for (auto const& [_, expr] : hoist_to_lets) {
      auto* before_expr = ctx.src->Sem().Get(expr);
      if (!HoistToDeclBefore(before_expr, expr, true)) {
        return false;
      }
    }
    return true;
  }

  // Converts any for-loops marked for conversion to loops, inserting
  // registered declaration statements before the condition or continuing
  // statement.
  void ForLoopsToLoops() {
    if (loops.empty()) {
      return;
    }

    // At least one for-loop needs to be transformed into a loop.
    ctx.ReplaceAll(
        [&](const ast::ForLoopStatement* stmt) -> const ast::Statement* {
          auto& sem = ctx.src->Sem();

          if (auto* fl = sem.Get(stmt)) {
            if (auto it = loops.find(fl); it != loops.end()) {
              auto& info = it->second;
              auto* for_loop = fl->Declaration();
              // For-loop needs to be decomposed to a loop.
              // Build the loop body's statements.
              // Start with any let declarations for the conditional
              // expression.
              auto body_stmts = info.cond_decls;
              // If the for-loop has a condition, emit this next as:
              //   if (!cond) { break; }
              if (auto* cond = for_loop->condition) {
                // !condition
                auto* not_cond = b.create<ast::UnaryOpExpression>(
                    ast::UnaryOp::kNot, ctx.Clone(cond));
                // { break; }
                auto* break_body = b.Block(b.create<ast::BreakStatement>());
                // if (!condition) { break; }
                body_stmts.emplace_back(b.If(not_cond, break_body));
              }
              // Next emit the for-loop body
              body_stmts.emplace_back(ctx.Clone(for_loop->body));

              // Finally create the continuing block if there was one.
              const ast::BlockStatement* continuing = nullptr;
              if (auto* cont = for_loop->continuing) {
                // Continuing block starts with any let declarations used by
                // the continuing.
                auto cont_stmts = info.cont_decls;
                cont_stmts.emplace_back(ctx.Clone(cont));
                continuing = b.Block(cont_stmts);
              }

              auto* body = b.Block(body_stmts);
              auto* loop = b.Loop(body, continuing);
              if (auto* init = for_loop->initializer) {
                return b.Block(ctx.Clone(init), loop);
              }
              return loop;
            }
          }
          return nullptr;
        });
  }

  void ElseIfsToElseWithNestedIfs() {
    if (ifs.empty()) {
      return;
    }

    ctx.ReplaceAll([&](const ast::IfStatement* if_stmt)  //
                   -> const ast::IfStatement* {
      auto& sem = ctx.src->Sem();
      auto* sem_if = sem.Get(if_stmt);
      if (!sem_if) {
        return nullptr;
      }

      auto it = ifs.find(sem_if);
      if (it == ifs.end()) {
        return nullptr;
      }
      auto& if_info = it->second;

      // This if statement has "else if"s that need to be converted to "else
      // { if }"s

      ast::ElseStatementList next_else_stmts;
      next_else_stmts.reserve(if_stmt->else_statements.size());

      for (auto* else_stmt : utils::Reverse(if_stmt->else_statements)) {
        if (else_stmt->condition == nullptr) {
          // The last 'else', keep as is
          next_else_stmts.insert(next_else_stmts.begin(), ctx.Clone(else_stmt));

        } else {
          auto* sem_else_if = sem.Get(else_stmt);

          auto it2 = if_info.else_ifs.find(sem_else_if);
          if (it2 == if_info.else_ifs.end()) {
            // 'else if' we don't need to modify (no decls to insert), so
            // keep as is
            next_else_stmts.insert(next_else_stmts.begin(),
                                   ctx.Clone(else_stmt));

          } else {
            // 'else if' we need to replace with 'else <decls> { if }'
            auto& else_if_info = it2->second;

            // Build the else body's statements, starting with let decls for
            // the conditional expression
            auto& body_stmts = else_if_info.cond_decls;

            // Build nested if
            body_stmts.emplace_back(b.If(ctx.Clone(else_stmt->condition),
                                         ctx.Clone(else_stmt->body),
                                         next_else_stmts));

            // Build else
            auto* else_with_nested_if = b.Else(b.Block(body_stmts));

            // This will be used in parent if (either another nested if, or
            // top-level if)
            next_else_stmts = {else_with_nested_if};
          }
        }
      }

      // Build a new top-level if with new else statements
      if (next_else_stmts.empty()) {
        TINT_ICE(Transform, b.Diagnostics())
            << "Expected else statements to insert into new if";
      }
      auto* new_if = b.If(ctx.Clone(if_stmt->condition),
                          ctx.Clone(if_stmt->body), next_else_stmts);
      return new_if;
    });
  }

 public:
  State(CloneContext& ctx_in, const Config& cfg_in)
      //: ctx(ctx_in), cfg(cfg_in), b(*ctx_in.dst) {}
      : StateBase(ctx_in, cfg_in) {}

  /// Runs the transform
  void Run() {
    for (auto* node : ctx.src->ASTNodes().Objects()) {
      if (cfg.type_ctor_to_let) {
        if (auto* call_expr = node->As<ast::CallExpression>()) {
          if (!TypeConstructorToLet(call_expr)) {
            return;
          }
        }
      }

      if (cfg.dynamic_index_to_var) {
        if (auto* access_expr = node->As<ast::IndexAccessorExpression>()) {
          if (!DynamicIndexToVar(access_expr)) {
            return;
          }
        }
      }

      if (cfg.ensure_order_of_eval) {
        if (auto* binary_expr = node->As<ast::BinaryExpression>()) {
          if (!BinaryToLet(binary_expr)) {
            return;
          }
        }
      }
    }

    HoistToLets();
    ForLoopsToLoops();
    ElseIfsToElseWithNestedIfs();

    ctx.Clone();
  }
};

void ExpressionsToDecls::Run(CloneContext& ctx,
                             const DataMap& inputs,
                             DataMap&) const {
  auto* cfg = inputs.Get<Config>();
  if (cfg == nullptr) {
    ctx.dst->Diagnostics().add_error(
        diag::System::Transform,
        "missing transform data for " + std::string(TypeInfo().name));
    return;
  }

  State state(ctx, *cfg);
  state.Run();
}

struct DecomposeForShortCircuitEval
    : Castable<PromoteSideEffectsToDecl, Transform> {
  class State;
  void Run(CloneContext& ctx, const DataMap& inputs, DataMap&) const override;
};

class DecomposeForShortCircuitEval::State : public StateBase {
  /// Holds information about binary expressions that need to be decomposed to
  /// ensure short-circuit evaluation order.
  struct ShortCircuitInfo {
    std::unordered_set<const ast::BinaryExpression*> binary_expressions;
  };
  /// Statements that need to be replaced by one with its expression tree
  /// decomposed to ensure short-circuit evaluation order.
  std::unordered_map<const sem::Statement*, ShortCircuitInfo> short_circuits;

  // Gathers logical binary expressions to decompose for short-circuit
  // evaluation into `short_circuits`, handled later by
  // DecomposeShortCircuitBinaryExpressions().
  bool GatherShortCircuitBinary(const ast::BinaryExpression* binary_expr) {
    if (!binary_expr->IsLogical()) {
      return true;
    }

    auto& sem = ctx.src->Sem();
    auto* lhs = sem.Get(binary_expr->lhs);
    auto* rhs = sem.Get(binary_expr->rhs);

    // Determine if lhs has side-effects. For short-circuit decomposition, we
    // process nodes recursively in the order: lhs, curr, rhs; so we only care
    // of the lhs was marked as having no more side effects.
    const bool lhs_has_se =
        lhs->HasSideEffects() && !no_side_effects.count(binary_expr->lhs);

    const bool rhs_has_se = rhs->HasSideEffects();

    if (!CanReceiveSideEffects(binary_expr)) {
      if (!lhs_has_se && !rhs_has_se) {
        no_side_effects.insert(binary_expr);
      }
      return true;
    }

    if (lhs_has_se || rhs_has_se) {
      auto* owner_stmt = sem.Get(binary_expr)->Stmt();
      short_circuits[owner_stmt].binary_expressions.insert(binary_expr);
    }

    no_side_effects.insert(binary_expr);

    return true;
  }

  // Recursive function used to decompose an expression for short-circuit eval.
  const ast::Expression* Decompose(
      std::unique_ptr<ast::StatementList>& root_stmts,
      const ast::Expression* expr,
      const ShortCircuitInfo& info,
      ast::StatementList* curr_stmts = nullptr) {
    // Helper to avoid passing in same args
    auto decompose = [&](auto& e) {
      return Decompose(root_stmts, e, info, curr_stmts);
    };

    if (auto* bin_expr = expr->As<ast::BinaryExpression>()) {
      if (!info.binary_expressions.count(bin_expr)) {
        // No short-circuit, emit usual binary expr
        ctx.Replace(bin_expr->lhs, decompose(bin_expr->lhs));
        ctx.Replace(bin_expr->rhs, decompose(bin_expr->rhs));
        return ctx.Clone(bin_expr);
      }

      // Decompose into ifs to implement short-circuiting

      if (!root_stmts) {
        root_stmts.reset(new ast::StatementList());
        curr_stmts = root_stmts.get();
      }

      auto name = b.Sym();
      curr_stmts->push_back(
          b.Decl(b.Var(name, nullptr, decompose(bin_expr->lhs))));

      const ast::Expression* if_cond = nullptr;
      if (bin_expr->IsLogicalOr()) {
        if_cond = b.Not(name);
      } else {
        if_cond = b.Expr(name);
      }

      const ast::BlockStatement* if_body = nullptr;
      {
        ast::StatementList stmts;
        TINT_SCOPED_ASSIGNMENT(curr_stmts, &stmts);
        auto* new_rhs = decompose(bin_expr->rhs);
        curr_stmts->push_back(b.Assign(name, new_rhs));
        if_body = b.Block(std::move(*curr_stmts));
      }

      curr_stmts->push_back(b.If(if_cond, if_body));

      return b.Expr(name);

    } else if (auto* idx = expr->As<ast::IndexAccessorExpression>()) {
      ctx.Replace(idx->object, decompose(idx->object));
      ctx.Replace(idx->index, decompose(idx->index));
      return ctx.Clone(idx);

    } else if (auto* bitcast = expr->As<ast::BitcastExpression>()) {
      ctx.Replace(bitcast->expr, decompose(bitcast->expr));
      return ctx.Clone(bitcast);

    } else if (auto* call = expr->As<ast::CallExpression>()) {
      if (call->target.name) {
        ctx.Replace(call->target.name, decompose(call->target.name));
      }
      for (auto* a : call->args) {
        ctx.Replace(a, decompose(a));
      }
      return ctx.Clone(call);

    } else if (auto* member = expr->As<ast::MemberAccessorExpression>()) {
      ctx.Replace(member->structure, decompose(member->structure));
      ctx.Replace(member->member, decompose(member->member));
      return ctx.Clone(member);

    } else if (auto* unary = expr->As<ast::UnaryOpExpression>()) {
      ctx.Replace(unary->expr, decompose(unary->expr));
      return ctx.Clone(unary);

    } else if (expr->IsAnyOf<ast::LiteralExpression, ast::IdentifierExpression,
                             ast::PhonyExpression>()) {
      // Leaf expression, just clone as is
      return ctx.Clone(expr);
    }

    TINT_ICE(AST, b.Diagnostics())
        << "unhandled expression type: " << expr->TypeInfo().name;
    return nullptr;
  }

  // Replaces statements in `short_circuits` by ones with its expression tree
  // decomposed to ensure short-circuit evaluation order.
  void DecomposeShortCircuitBinaryExpressions() {
    ctx.ReplaceAll([&](const ast::Statement* stmt) -> const ast::Statement* {
      // Process statements that are scheduled for short-circuit decomposition.
      // These must be variable declarations in blocks by now.

      auto& sem = ctx.src->Sem();
      auto* sem_stmt = sem.Get(stmt);
      auto it = short_circuits.find(sem_stmt);
      if (it == short_circuits.end()) {
        return nullptr;
      }
      auto& info = it->second;

      if (auto* var_decl = stmt->As<ast::VariableDeclStatement>()) {
        auto* block = sem_stmt->Parent()->As<sem::BlockStatement>();
        if (!block) {
          TINT_ICE(Transform, b.Diagnostics())
              << "VariableDeclStatement should have been hoisted to a "
                 "let/var in a previous pass";
          return nullptr;
        }

        auto* var = var_decl->variable;

        // Decompose the constructor expression
        std::unique_ptr<ast::StatementList> root_stmts;
        ctx.Replace(var->constructor,
                    Decompose(root_stmts, var->constructor, info));
        const ast::Statement* new_var_decl = b.Decl(ctx.Clone(var));

        if (root_stmts) {
          // What we want is to replace the input variable decl with the new
          // one we just made, inserting statements in root_stmts above it.
          // But we cannot insert above the node we're currently processing,
          // so instead, we will return the first statement in root_stmts, and
          // insert the rest + the new variable decl after it.
          auto* result = root_stmts->front();
          root_stmts->erase(root_stmts->begin());

          for (auto* s : *root_stmts) {
            ctx.InsertAfter(block->Declaration()->statements, stmt, s);
          }
          ctx.InsertAfter(block->Declaration()->statements, stmt, new_var_decl);

          return result;

        } else {
          // For non-root statements, we can simply return the new decl, as
          // we've already inserted any statements into the body of the parent
          // `if` statement.
          return new_var_decl;
        }
      }

      // Not handled yet -- maybe we never want to handle these (always
      // hoist binary expressions into a let)
      TINT_ICE(Transform, b.Diagnostics())
          << "Short-circuit binary expressions should have been hoisted to a "
             "let/var in a previous pass";
      return nullptr;
    });
  }

 public:
  State(CloneContext& ctx_in, const Config& cfg_in)
      //: ctx(ctx_in), cfg(cfg_in), b(*ctx_in.dst) {}
      : StateBase(ctx_in, cfg_in) {}

  /// Runs the transform
  void Run() {
    if (cfg.ensure_order_of_eval) {
      for (auto* node : ctx.src->ASTNodes().Objects()) {
        if (auto* binary_expr = node->As<ast::BinaryExpression>()) {
          if (!GatherShortCircuitBinary(binary_expr)) {
            return;
          }
        }
      }

      DecomposeShortCircuitBinaryExpressions();
    }

    ctx.Clone();
  }
};

void DecomposeForShortCircuitEval::Run(CloneContext& ctx,
                                       const DataMap& inputs,
                                       DataMap&) const {
  auto* cfg = inputs.Get<Config>();
  if (cfg == nullptr) {
    ctx.dst->Diagnostics().add_error(
        diag::System::Transform,
        "missing transform data for " + std::string(TypeInfo().name));
    return;
  }

  State state(ctx, *cfg);
  state.Run();
}

}  // namespace

PromoteSideEffectsToDecl::PromoteSideEffectsToDecl() = default;
PromoteSideEffectsToDecl::~PromoteSideEffectsToDecl() = default;

Output PromoteSideEffectsToDecl::Run(const Program* program,
                                     const DataMap& data) const {
  transform::Manager manager;
  manager.append(std::make_unique<ExpressionsToDecls>());
  manager.append(std::make_unique<DecomposeForShortCircuitEval>());
  auto output = manager.Run(program, data);
  return output;
}

PromoteSideEffectsToDecl::Config::Config(bool type_ctor_to_let_in,
                                         bool dynamic_index_to_var_in,
                                         bool ensure_order_of_eval_in)
    : type_ctor_to_let(type_ctor_to_let_in),
      dynamic_index_to_var(dynamic_index_to_var_in),
      ensure_order_of_eval(ensure_order_of_eval_in) {}

PromoteSideEffectsToDecl::Config::~Config() = default;

}  // namespace tint::transform
