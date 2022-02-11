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

#include "src/tint/transform/promote_side_effects_to_decl.h"

#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "src/tint/ast/traverse_expressions.h"
#include "src/tint/sem/block_statement.h"
#include "src/tint/sem/call.h"
#include "src/tint/sem/member_accessor_expression.h"
#include "src/tint/sem/variable.h"
#include "src/tint/transform/manager.h"
#include "src/tint/transform/utils/hoist_to_decl_before.h"
#include "src/tint/utils/scoped_assignment.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::PromoteSideEffectsToDecl);

namespace tint::transform {
namespace {

// Base state class for common members
class StateBase {
 protected:
  CloneContext& ctx;
  ProgramBuilder& b;
  const sem::Info& sem;

  explicit StateBase(CloneContext& ctx_in)
      : ctx(ctx_in), b(*ctx_in.dst), sem(ctx_in.src->Sem()) {}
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
    if (!binary_expr->IsLogical()) {
      return;
    }

    auto* sem_binary_expr = sem.Get(binary_expr);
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
        BinaryToLet(binary_expr);
      }
    }

    // Hoist to lets
    for (auto const& [_, expr] : hoist_to_lets) {
      auto* before_expr = sem.Get(expr);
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
  // Returns true if `binary_expr` should be decomposed for shoirt-circuit eval.
  bool ShouldDecompose(const ast::BinaryExpression* binary_expr) {
    if (!binary_expr->IsLogical()) {
      return false;
    }
    if (sem.Get(binary_expr->lhs)->HasSideEffects() ||
        sem.Get(binary_expr->rhs)->HasSideEffects()) {
      return true;
    }
    return false;
  }

  // Recursive function used to decompose an expression for short-circuit eval.
  const ast::Expression* Decompose(
      std::unique_ptr<ast::StatementList>& root_stmts,
      const ast::Expression* expr,
      ast::StatementList* curr_stmts = nullptr) {
    // Helper to avoid passing in same args
    auto decompose = [&](auto& e) {
      return Decompose(root_stmts, e, curr_stmts);
    };

    return Switch(
        expr,
        [&](const ast::BinaryExpression* bin_expr) -> const ast::Expression* {
          if (!ShouldDecompose(bin_expr)) {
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

 public:
  explicit State(CloneContext& ctx_in) : StateBase(ctx_in) {}

  void Run() {
    ctx.ReplaceAll([&](const ast::VariableDeclStatement* decl)
                       -> const ast::Statement* {
      if (!decl->variable->constructor) {
        return nullptr;
      }

      // If this variable decl has a logical binary expression to decompose,
      // then LogicalBinaryToLet would have hoisted it so that its parent is
      // a block (not in a for-loop or else-if).
      auto* sem_stmt = sem.Get(decl);
      auto* block = sem_stmt->Parent()->As<sem::BlockStatement>();
      if (!block) {
        return nullptr;
      }

      auto* var = decl->variable;

      // Decompose the constructor expression
      std::unique_ptr<ast::StatementList> root_stmts;
      ctx.Replace(var->constructor, Decompose(root_stmts, var->constructor));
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
          ctx.InsertAfter(block->Declaration()->statements, decl, s);
        }
        ctx.InsertAfter(block->Declaration()->statements, decl, new_var_decl);

        return result;

      } else {
        // For non-root statements, we can simply return the new decl, as
        // we've already inserted any statements into the body of the parent
        // `if` statement.
        return new_var_decl;
      }
    });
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

  // Type for list of expressions to maybe hoist.
  using MaybeHoistList = std::vector<const ast::Expression*>;

  // Whether to hoist the result of DecomposeExpression. Maybe means the
  // expression should be hoisted if a later call returns Yes.
  enum class Hoist { Yes, No, Maybe };

  // Hoists `e` to a let
  void HoistExpression(const ast::Expression* e) {
    hoist_to_decl_before.Add(sem.Get(e), e, true);
  }

  // Recursive function that decomposes expressions for side-effects. It
  // traverses the expression tree child before parent, left-to-right. Each call
  // returns whether the input expression should be hoisted (Yes), not hoisted
  // (No), or maybe hoisted (Maybe). Generally:
  // * Call expressions that have side-effects return Yes.
  // * Identifier expressions that are variables return Maybe.
  // * For compound expressions (Binary, Call, etc.), if a child expression
  // returns Maybe, it is added to maybe_hoist; if it returns Yes, it hoists all
  // expressions in maybe_hoist followed by the child expression. The idea is
  // that a side-effecting function call may affect any variable to the left of
  // it.
  // * For index and member accessor expressions, special care is taken to not
  // over-hoist the lhs expressions, as these may be be chained to refer to a
  // single memory location.
  Hoist DecomposeExpression(const ast::Expression* expr,
                            MaybeHoistList& maybe_hoist) {
    auto hoist = [&](const ast::Expression* e) {
      for (auto* m : maybe_hoist) {
        HoistExpression(m);
      }
      maybe_hoist.clear();
      HoistExpression(e);
    };

    auto decompose = [&](const ast::Expression* e) -> Hoist {
      return DecomposeExpression(e, maybe_hoist);
    };

    auto eager_decompose = [&](const ast::Expression* expr) -> Hoist {
      auto r = decompose(expr);
      if (r == Hoist::Yes) {
        hoist(expr);
      }
      if (r == Hoist::Maybe) {
        maybe_hoist.emplace_back(expr);
      }
      return Hoist::No;
    };

    return Switch(
        expr,
        [&](const ast::CallExpression* e) -> Hoist {
          // Decompose args first
          {
            // Input vars to maybe_hoist will be hoisted along with our current
            // call expression by our parent. Further, any vars we add to this
            // list while decomposing args should not be hoisted with the
            // current call expression.
            TINT_SCOPED_ASSIGNMENT(maybe_hoist, {});

            for (auto* a : e->args) {
              eager_decompose(a);
            }
          }

          if (sem.Get(e)->HasSideEffects()) {
            return Hoist::Yes;
          }
          return Hoist::No;
        },
        [&](const ast::IdentifierExpression* e) {
          if (auto* sem_e = sem.Get(e)) {
            if (auto* var_user = sem_e->As<sem::VariableUser>()) {
              // Don't hoist constants
              if (!var_user->ConstantValue().IsValid()) {
                return Hoist::Maybe;
              }
            }
          }
          return Hoist::No;
        },
        [&](const ast::BinaryExpression* e) {
          eager_decompose(e->lhs);
          eager_decompose(e->rhs);
          return Hoist::No;
        },
        [&](const ast::BitcastExpression* e) {  //
          return decompose(e->expr);
        },
        [&](const ast::IndexAccessorExpression* e) {
          auto* lhs = e->object;
          auto* rhs = e->index;

          auto r = decompose(lhs);
          if (r == Hoist::Yes) {
            hoist(lhs);
            r = Hoist::No;
          }
          // Note: if r == Hoist::Maybe, we don't hoist eagerly, we return this
          // result to parent

          eager_decompose(rhs);
          return r;
        },
        [&](const ast::MemberAccessorExpression* e) {
          auto* lhs = e->structure;
          auto* rhs = e->member;

          auto r = decompose(lhs);
          if (r == Hoist::Yes) {
            hoist(lhs);
            r = Hoist::No;
          }
          // Note: if r == Hoist::Maybe, we don't hoist eagerly, we return this
          // result to parent

          eager_decompose(rhs);
          return r;
        },
        [&](const ast::UnaryOpExpression* e) {  //
          return decompose(e->expr);
        },
        [&](const ast::IdentifierExpression*) {
          // Leaf
          return Hoist::No;
        },
        [&](const ast::LiteralExpression*) {
          // Leaf
          return Hoist::No;
        },
        [&](const ast::PhonyExpression*) {
          // Leaf
          return Hoist::No;
        },
        [&](Default) {
          TINT_ICE(Transform, b.Diagnostics()) << "Unhandled expression type";
          return Hoist::No;
        });
  }

  // Starts the recursive decomposition of a statement's expression(s) to hoist
  // side-effects to lets.
  Hoist DecomposeStatement(const ast::Expression* expr) {
    if (!expr) {
      return Hoist::No;
    }

    MaybeHoistList maybe_hoist;
    return DecomposeExpression(expr, maybe_hoist);
  }

  // Special case for decomposing assignment statement expressions, as we must
  // evaluate the rhs before the lhs, and possibly hoist the rhs expression.
  void DecomposeAssignment(const ast::Expression* lhs,
                           const ast::Expression* rhs) {
    // Evaluate rhs before lhs
    auto r = DecomposeStatement(rhs);

    // If the rhs has side-effects, it may affect the lhs, so hoist it.
    if (r == Hoist::Yes) {
      // Technically, we can always hoist rhs, but don't bother doing so when
      // the lhs is just a variable or phony.
      if (!lhs->IsAnyOf<ast::IdentifierExpression, ast::PhonyExpression>()) {
        HoistExpression(rhs);
      }
    }

    DecomposeStatement(lhs);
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
            DecomposeAssignment(s->lhs, s->rhs);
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
