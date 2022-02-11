// Copyright 2022 The Tint Authors.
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

#include "src/ast/traverse_expressions.h"
#include "src/sem/block_statement.h"
#include "src/sem/call.h"
#include "src/sem/member_accessor_expression.h"
#include "src/sem/variable.h"
#include "src/transform/manager.h"
#include "src/transform/utils/hoist_to_decl_before.h"
#include "src/utils/scoped_assignment.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::PromoteSideEffectsToDecl);

namespace tint::transform {
namespace {

// Base state class for common members
class StateBase {
 protected:
  CloneContext& ctx;
  ProgramBuilder& b;

  explicit StateBase(CloneContext& ctx_in) : ctx(ctx_in), b(*ctx_in.dst) {}
};

// Hoists root-most *logical* binary expressions that are not on the RHS of a
// variable decl to a let. The reason we do this is so that we can then more
// easily decompose these logical binary expressions to ensure short-circuit
// evaluation in DecomposeForShortCircuitEval.
struct LogicalBinaryToLet : Castable<PromoteSideEffectsToDecl, Transform> {
  class State;
  void Run(CloneContext& ctx, const DataMap& inputs, DataMap&) const override;
};

class LogicalBinaryToLet::State : public StateBase {
  // Expressions to hoist to a let, keyed off the owning statement so that the
  // root-most expression of the statement is hoisted.
  std::vector<std::pair<const sem::Statement*, const ast::Expression*>>
      hoist_to_lets;

  HoistToDeclBefore hoist_to_decl_before;

  // Adds root-most logical binary expressions for hoisting to lets into
  // `hoist_to_lets`.
  void BinaryToLet(const ast::BinaryExpression* binary_expr) {
    auto* sem_binary_expr = ctx.src->Sem().Get(binary_expr);
    if (sem_binary_expr && sem_binary_expr->HasSideEffects()) {
      auto* sem_stmt = sem_binary_expr->Stmt();
      auto* stmt = sem_stmt->Declaration();
      if (!(stmt->Is<ast::VariableDeclStatement>() &&
            sem_stmt->Parent()->Is<sem::BlockStatement>())) {
        // We process children before parents, so only check the back of the
        // vector.
        if (!hoist_to_lets.empty() && hoist_to_lets.back().first == sem_stmt) {
          hoist_to_lets.back().second = binary_expr;
        } else {
          hoist_to_lets.emplace_back(sem_stmt, binary_expr);
        }
      }
    }
  }

 public:
  explicit State(CloneContext& ctx_in)
      : StateBase(ctx_in), hoist_to_decl_before(ctx_in) {}

  void Run() {
    for (auto* node : ctx.src->ASTNodes().Objects()) {
      if (auto* binary_expr = node->As<ast::BinaryExpression>()) {
        if (binary_expr->IsLogical()) {
          BinaryToLet(binary_expr);
        }
      }
    }

    // Hoist to lets
    for (auto const& [_, expr] : hoist_to_lets) {
      auto* before_expr = ctx.src->Sem().Get(expr);
      if (!hoist_to_decl_before.Add(before_expr, expr, true)) {
        return;
      }
    }
    hoist_to_decl_before.Apply();

    ctx.Clone();
  }
};

void LogicalBinaryToLet::Run(CloneContext& ctx,
                             const DataMap&,
                             DataMap&) const {
  State state(ctx);
  state.Run();
}

// Decomposes logical binary expressions to ensure short-circuit evaluation.
// Assumes LogicalBinaryToLet was run just before it.
//
// With this transform, 'let r = a && b' becomes:
//
// var temp = a;
// if (temp) {
//   temp = b;
// }
// let r = temp;
//
// and similarly, 'let r = a || b' becomes:
//
// var temp = a;
// if (!temp) {
//     temp = b;
// }
// let r = temp;
//
// Further, compound logical binary expressions are also handled recursively,
// for example, 'let r = (a && (b && c))' becomes:
//
// var temp = a;
// if (temp) {
//     var temp2 = b;
//     if (temp2) {
//         temp2 = c;
//     }
//     temp = temp2;
// }
// let r = temp;
//
struct DecomposeForShortCircuitEval
    : Castable<PromoteSideEffectsToDecl, Transform> {
  class State;
  void Run(CloneContext& ctx, const DataMap& inputs, DataMap&) const override;
};

class DecomposeForShortCircuitEval::State : public StateBase {
  // Holds information about binary expressions that need to be decomposed to
  // ensure short-circuit evaluation order.
  struct ShortCircuitInfo {
    std::unordered_set<const ast::BinaryExpression*> binary_expressions;
  };

  // Statements that need to be replaced by one with its expression tree
  // decomposed to ensure short-circuit evaluation order.
  std::unordered_map<const sem::Statement*, ShortCircuitInfo> short_circuits;

  // Gathers logical binary expressions to decompose for short-circuit
  // evaluation into `short_circuits`, handled later by
  // DecomposeShortCircuits().
  void GatherShortCircuits(const ast::BinaryExpression* binary_expr) {
    if (!binary_expr->IsLogical()) {
      return;
    }

    auto& sem = ctx.src->Sem();
    if (sem.Get(binary_expr->lhs)->HasSideEffects() ||
        sem.Get(binary_expr->rhs)->HasSideEffects()) {
      auto* owner_stmt = sem.Get(binary_expr)->Stmt();
      short_circuits[owner_stmt].binary_expressions.insert(binary_expr);
    }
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

    return Switch(
        expr,
        [&](const ast::BinaryExpression* bin_expr) -> const ast::Expression* {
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
        },
        [&](const ast::IndexAccessorExpression* idx) {
          ctx.Replace(idx->object, decompose(idx->object));
          ctx.Replace(idx->index, decompose(idx->index));
          return ctx.Clone(idx);
        },
        [&](const ast::BitcastExpression* bitcast) {
          ctx.Replace(bitcast->expr, decompose(bitcast->expr));
          return ctx.Clone(bitcast);
        },
        [&](const ast::CallExpression* call) {
          if (call->target.name) {
            ctx.Replace(call->target.name, decompose(call->target.name));
          }
          for (auto* a : call->args) {
            ctx.Replace(a, decompose(a));
          }
          return ctx.Clone(call);
        },
        [&](const ast::MemberAccessorExpression* member) {
          ctx.Replace(member->structure, decompose(member->structure));
          ctx.Replace(member->member, decompose(member->member));
          return ctx.Clone(member);
        },
        [&](const ast::UnaryOpExpression* unary) {
          ctx.Replace(unary->expr, decompose(unary->expr));
          return ctx.Clone(unary);
        },
        [&](const ast::LiteralExpression* lit) {
          return ctx.Clone(lit);  // Leaf expression, just clone as is
        },
        [&](const ast::IdentifierExpression* id) {
          return ctx.Clone(id);  // Leaf expression, just clone as is
        },
        [&](const ast::PhonyExpression* phony) {
          return ctx.Clone(phony);  // Leaf expression, just clone as is
        },
        [&](Default) {
          TINT_ICE(AST, b.Diagnostics())
              << "unhandled expression type: " << expr->TypeInfo().name;
          return nullptr;
        });
  }

  // Replaces statements in `short_circuits` by ones with its expression tree
  // decomposed to ensure short-circuit evaluation order.
  void DecomposeShortCircuits() {
    ctx.ReplaceAll([&](const ast::Statement* stmt) -> const ast::Statement* {
      // Process statements that are scheduled for short-circuit decomposition.
      auto& sem = ctx.src->Sem();
      auto* sem_stmt = sem.Get(stmt);
      auto it = short_circuits.find(sem_stmt);
      if (it == short_circuits.end()) {
        return nullptr;
      }
      auto& info = it->second;

      // These must be variable declarations in blocks by now.
      auto* var_decl = stmt->As<ast::VariableDeclStatement>();
      if (!var_decl) {
        TINT_ICE(Transform, b.Diagnostics())
            << "Short-circuit binary expressions should have been hoisted to a "
               "let/var in a previous pass";
        return nullptr;
      }

      // And should have been hoisted if in a for-loop or else-if, for example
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
    });
  }

 public:
  explicit State(CloneContext& ctx_in) : StateBase(ctx_in) {}

  void Run() {
    for (auto* node : ctx.src->ASTNodes().Objects()) {
      if (auto* binary_expr = node->As<ast::BinaryExpression>()) {
        GatherShortCircuits(binary_expr);
      }
    }

    DecomposeShortCircuits();
    ctx.Clone();
  }
};

void DecomposeForShortCircuitEval::Run(CloneContext& ctx,
                                       const DataMap&,
                                       DataMap&) const {
  State state(ctx);
  state.Run();
}

// Hoists side-effecting expressions to a `let` to ensure left-to-right order
// of evaluation. Assumes DecomposeForShortCircuitEval was run just before it.
struct DecomposeSideEffects : Castable<PromoteSideEffectsToDecl, Transform> {
  class State;
  void Run(CloneContext& ctx, const DataMap& inputs, DataMap&) const override;
};

class DecomposeSideEffects::State : public StateBase {
  std::vector<const sem::Expression*> to_hoist;
  HoistToDeclBefore hoist_to_decl_before;

 public:
  explicit State(CloneContext& ctx_in)
      : StateBase(ctx_in), hoist_to_decl_before(ctx_in) {}

  // Returns true if sem_expr is a/the root expression of its owning statement.
  bool IsRootExpressionOfStatement(const sem::Expression* sem_expr) {
    auto* stmt = sem_expr->Stmt();
    auto* expr = sem_expr->Declaration();
    return Switch(
        stmt->Declaration(),
        [&](const ast::AssignmentStatement* s) {
          // Don't hoist root expressions on the lhs; but we must for the rhs if
          // the lhs has side-effects.
          auto& sem = ctx.src->Sem();
          if (s->lhs == expr) {
            return true;
          }
          if (s->rhs == expr && !sem.Get(s->lhs)->HasSideEffects()) {
            return true;
          }
          return false;
        },
        [&](const ast::CallStatement* s) { return s->expr == expr; },
        [&](const ast::ElseStatement* s) { return s->condition == expr; },
        [&](const ast::ForLoopStatement* s) { return s->condition == expr; },
        [&](const ast::IfStatement* s) { return s->condition == expr; },
        [&](const ast::ReturnStatement* s) { return s->value == expr; },
        [&](const ast::SwitchStatement* s) { return s->condition == expr; },
        [&](const ast::VariableDeclStatement* s) {
          return s->variable->constructor == expr;
        },
        [&](const Default&) { return true; });
  }

  // Returns true if `sem_expr` should be hoisted to a let. If the expression is
  // a root expression of its owning statement, there is no need to hoist it.
  bool ShouldHoist(const sem::Expression* sem_expr) {
    return !IsRootExpressionOfStatement(sem_expr);
  }

  // Recursive function that decomposes expressions for side-effects. It
  // traverses the expression tree child before parent, in right-to-left order;
  // when a side-effecting call expression is reached, it hoists it, and hoists
  // all variables seen subsequently on the assumption that the call may affect
  // these variables.
  void DecomposeExpression(const ast::Expression* expr, bool& hoist_vars) {
    auto& sem = ctx.src->Sem();

    auto decompose = [&](const ast::Expression* e) {
      return DecomposeExpression(e, hoist_vars);
    };

    auto hoist = [&](const sem::Expression* e) {
      if (ShouldHoist(e)) {
        to_hoist.push_back(e);
      }
    };

    Switch(
        expr,
        [&](const ast::CallExpression* e) {
          // For calls, visit current node first, then children from right to
          // left. This ensures proper reverse ordering of lets.
          auto* sem_e = sem.Get(e);
          bool has_side_effects = sem_e->HasSideEffects();
          if (has_side_effects) {
            hoist(sem_e);
          }

          for (auto* a : utils::Reverse(e->args)) {
            decompose(a);
          }

          // We wait until after processing children to set hoist_vars because
          // we don't want to hoist its args, but rather the variables to the
          // left of this call.
          if (has_side_effects) {
            hoist_vars = true;
          }
        },
        [&](const ast::IdentifierExpression* e) {
          if (hoist_vars) {
            // If the identifier is a variable, hoist it
            if (auto* sem_e = sem.Get(e)) {
              if (auto* var_user = sem_e->As<sem::VariableUser>()) {
                // Don't hoist constants
                if (var_user->ConstantValue().IsValid()) {
                  return;
                }
                hoist(sem_e);
              }
            }
          }
        },
        [&](const ast::BinaryExpression* e) {
          decompose(e->rhs);
          decompose(e->lhs);
        },
        [&](const ast::BitcastExpression* e) {  //
          decompose(e->expr);
        },
        [&](const ast::IndexAccessorExpression* e) {
          decompose(e->index);

          // If indexing an identifier, we don't want to hoist it.
          if (!e->object->Is<ast::IdentifierExpression>()) {
            decompose(e->object);
          }
        },
        [&](const ast::MemberAccessorExpression* e) {
          decompose(e->member);

          // If accessing an identifier, we don't want to hoist it
          if (!e->structure->Is<ast::IdentifierExpression>()) {
            decompose(e->structure);
          }
        },
        [&](const ast::UnaryOpExpression* e) {  //
          decompose(e->expr);
        },
        [&](const ast::IdentifierExpression*) {
          // Leaf
        },
        [&](const ast::LiteralExpression*) {
          // Leaf
        },
        [&](const ast::PhonyExpression*) {
          // Leaf
        },
        [&](Default) {
          TINT_ICE(Transform, b.Diagnostics()) << "Unhandled expression type";
        });
  }

  // Starts the recursive decomposition of a statement's expression(s) to hoist
  // side-effects to lets.
  void DecomposeStatement(const ast::Expression* expr1,
                          const ast::Expression* expr2 = nullptr) {
    if (!expr1) {
      return;
    }

    auto add_hoists = [&] {
      // After recursively processing the expression tree of a statement,
      // we can now add the hoists in reverse order.
      for (auto* e : utils::Reverse(to_hoist)) {
        hoist_to_decl_before.Add(e, e->Declaration(), true);
      }
      to_hoist.clear();
    };

    // Initially, we don't hoist variables.
    bool hoist_vars = false;

    DecomposeExpression(expr1, hoist_vars);
    add_hoists();

    if (expr2) {
      DecomposeExpression(expr2, hoist_vars);
      add_hoists();
    }
  }

  void Run() {
    // Traverse all statements, recursively decomopsing their expression tree(s)
    // to hoist side-effects to lets.
    for (auto* node : ctx.src->ASTNodes().Objects()) {
      auto* stmt = node->As<ast::Statement>();
      if (!stmt) {
        continue;
      }

      Switch(
          stmt,
          [&](const ast::AssignmentStatement* s) {
            // For assignment, evaluate rhs first, then lhs
            DecomposeStatement(s->rhs, s->lhs);
          },
          [&](const ast::CallStatement* s) { DecomposeStatement(s->expr); },
          [&](const ast::ElseStatement* s) {
            DecomposeStatement(s->condition);
          },
          [&](const ast::ForLoopStatement* s) {
            DecomposeStatement(s->condition);
          },
          [&](const ast::IfStatement* s) { DecomposeStatement(s->condition); },
          [&](const ast::ReturnStatement* s) { DecomposeStatement(s->value); },
          [&](const ast::SwitchStatement* s) {
            DecomposeStatement(s->condition);
          },
          [&](const ast::VariableDeclStatement* s) {
            DecomposeStatement(s->variable->constructor);
          },
          [](Default) {
            // Other statement types don't have expressions
          });
    }

    hoist_to_decl_before.Apply();
    ctx.Clone();
  }
};

void DecomposeSideEffects::Run(CloneContext& ctx,
                               const DataMap&,
                               DataMap&) const {
  State state(ctx);
  state.Run();
}

}  // namespace

PromoteSideEffectsToDecl::PromoteSideEffectsToDecl() = default;
PromoteSideEffectsToDecl::~PromoteSideEffectsToDecl() = default;

Output PromoteSideEffectsToDecl::Run(const Program* program,
                                     const DataMap& data) const {
  transform::Manager manager;
  manager.Add<LogicalBinaryToLet>();
  manager.Add<DecomposeForShortCircuitEval>();
  manager.Add<DecomposeSideEffects>();

  auto output = manager.Run(program, data);
  return output;
}

}  // namespace tint::transform
