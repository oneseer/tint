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

  // Used to mark expressions as not or no longer having side-effects.
  std::unordered_set<const ast::Expression*> no_side_effects;

  // Returns true if `expr` has side-effects. Unlike invoking
  // sem::Expression::HasSideEffects(), this function takes into account whether
  // `expr` has been hoisted, returning false in that case. Furthermore, it
  // returns the correct result on parent expression nodes by traversing the
  // expression tree, memoizing the results to ensure O(1) amortized lookup.
  bool HasSideEffects(const ast::Expression* expr) {
    if (no_side_effects.count(expr)) {
      return false;
    }

    return Switch(
        expr,
        [&](const ast::CallExpression* e) -> bool {
          return sem.Get(e)->HasSideEffects();
        },
        [&](const ast::BinaryExpression* e) {
          if (HasSideEffects(e->lhs) || HasSideEffects(e->rhs)) {
            return true;
          }
          no_side_effects.insert(e);
          return false;
        },
        [&](const ast::IndexAccessorExpression* e) {
          if (HasSideEffects(e->object) || HasSideEffects(e->index)) {
            return true;
          }
          no_side_effects.insert(e);
          return false;
        },
        [&](const ast::MemberAccessorExpression* e) {
          if (HasSideEffects(e->structure) || HasSideEffects(e->member)) {
            return true;
          }
          no_side_effects.insert(e);
          return false;
        },
        [&](const ast::BitcastExpression* e) {  //
          if (HasSideEffects(e->expr)) {
            return true;
          }
          no_side_effects.insert(e);
          return false;
        },

        [&](const ast::UnaryOpExpression* e) {  //
          if (HasSideEffects(e->expr)) {
            return true;
          }
          no_side_effects.insert(e);
          return false;
        },
        [&](const ast::IdentifierExpression* e) {
          no_side_effects.insert(e);
          return false;
        },
        [&](const ast::LiteralExpression* e) {
          no_side_effects.insert(e);
          return false;
        },
        [&](const ast::PhonyExpression* e) {
          no_side_effects.insert(e);
          return false;
        },
        [&](Default) {
          TINT_ICE(Transform, b.Diagnostics()) << "Unhandled expression type";
          return false;
        });
  }

  // Type for list of expressions to maybe hoist.
  using MaybeHoistList = std::vector<const ast::Expression*>;

  // Hoists `e` to a let
  void Hoist(const ast::Expression* e) {
    hoist_to_decl_before.Add(sem.Get(e), e, true);
    no_side_effects.insert(e);
  }

  // Hoists any expressions in `maybe_hoist` and clears it
  void Flush(MaybeHoistList& maybe_hoist) {
    for (auto* m : maybe_hoist) {
      Hoist(m);
    }
    maybe_hoist.clear();
  }

  void FlushIfNeeded(MaybeHoistList& maybe_hoist, size_t min_size) {
    if (maybe_hoist.size() >= min_size && HasSideEffects(maybe_hoist.back())) {
      Flush(maybe_hoist);
    }
  }

  // Decomposes `e`; if it returns true (maybe hoist), we flush any pending
  // hoists in `maybe_hoist` if the last expression to hoist has side-effects,
  // and append `e` to it. We do this to allow the last side-effecting
  // expression to not be hoisted unnecessarily
  // (e.g. let r = hoisted_let + a());
  void DefaultDecompose(const ast::Expression* e, MaybeHoistList& maybe_hoist) {
    auto maybe = DecomposeExpression(e, maybe_hoist);
    if (maybe) {
      FlushIfNeeded(maybe_hoist, 1);
      maybe_hoist.emplace_back(e);
    }
  }

  // Recursive function that decomposes expressions for side-effects. It
  // traverses the expression tree child before parent, left-to-right. Each call
  // returns whether the input expression should maybe be hoisted, allowing the
  // parent node to decide whether to hoist or not. Generally:
  // * When 'true' is returned, the expression is added to the maybe_hoist list.
  // * When a side-effecting expression is met, we flush the expressions in the
  // maybe_hoist list, as they are potentially receivers of the side-effects.
  // * For index and member accessor expressions, special care is taken to not
  // over-hoist the lhs expressions, as these may be be chained to refer to a
  // single memory location.
  bool DecomposeExpression(const ast::Expression* expr,
                           MaybeHoistList& maybe_hoist) {
    auto decompose = [&](const ast::Expression* e) -> bool {
      return DecomposeExpression(e, maybe_hoist);
    };

    auto default_decompose = [&](const ast::Expression* e) {
      DefaultDecompose(e, maybe_hoist);
    };

    auto accessor_decompose = [&](auto* lhs, auto* rhs) {
      auto maybe = decompose(lhs);
      // If lhs is a variable, let parent node hoist otherwise flush it right
      // away. This is to avoid over-hoisting the lhs of accessor chains (e.g.
      // for "v[a][b][c] + g()" we want to hoist all of "v[a][b][c]", not "t1 =
      // v[a]", then "t2 = t1[b]" then "t3 = t2[c]").
      if (maybe && HasSideEffects(lhs)) {
        maybe_hoist.emplace_back(lhs);
        Flush(maybe_hoist);
        maybe = false;
      }
      default_decompose(rhs);
      // Eagerly flush in case the rhs was a side-effecting expression,
      // otherwise the lhs will be hoisted in a parent accessor because this
      // expression will be considered side-effecting.
      FlushIfNeeded(maybe_hoist, 1);
      return maybe;
    };

    return Switch(
        expr,
        [&](const ast::CallExpression* e) -> bool {
          Flush(maybe_hoist);
          TINT_SCOPED_ASSIGNMENT(maybe_hoist, {});
          for (auto* a : e->args) {
            default_decompose(a);
          }
          FlushIfNeeded(maybe_hoist, 1);

          // Hoist this call if it has side-effects, or if any of its args need
          // to be hoisted.
          return HasSideEffects(e) || !maybe_hoist.empty();
        },
        [&](const ast::IdentifierExpression* e) {
          if (auto* sem_e = sem.Get(e)) {
            if (auto* var_user = sem_e->As<sem::VariableUser>()) {
              // Don't hoist constants.
              if (var_user->ConstantValue().IsValid()) {
                return false;
              }
              // Don't hoist read-only variables as they cannot receive
              // side-effects.
              if (var_user->Variable()->Access() == ast::Access::kRead) {
                return false;
              }
              return true;
            }
          }
          return false;
        },
        [&](const ast::BinaryExpression* e) {
          default_decompose(e->lhs);
          default_decompose(e->rhs);
          return false;
        },
        [&](const ast::BitcastExpression* e) {  //
          return decompose(e->expr);
        },
        [&](const ast::UnaryOpExpression* e) {  //
          return decompose(e->expr);
        },
        [&](const ast::IndexAccessorExpression* e) {
          return accessor_decompose(e->object, e->index);
        },
        [&](const ast::MemberAccessorExpression* e) {
          return accessor_decompose(e->structure, e->member);
        },
        [&](const ast::LiteralExpression*) {
          // Leaf
          return false;
        },
        [&](const ast::PhonyExpression*) {
          // Leaf
          return false;
        },
        [&](Default) {
          TINT_ICE(Transform, b.Diagnostics()) << "Unhandled expression type";
          return false;
        });
  }

  // Starts the recursive decomposition of a statement's expression(s) to hoist
  // side-effects to lets.
  void DecomposeStatement(const ast::Expression* expr) {
    if (!expr) {
      return;
    }

    MaybeHoistList maybe_hoist;
    DefaultDecompose(expr, maybe_hoist);
    FlushIfNeeded(maybe_hoist, 2);
  }

  // Special case for decomposing assignment statement expressions, as we must
  // evaluate the rhs before the lhs, and possibly hoist the rhs expression.
  void DecomposeAssignment(const ast::Expression* lhs,
                           const ast::Expression* rhs) {
    // Evaluate rhs before lhs
    MaybeHoistList maybe_hoist;
    DefaultDecompose(rhs, maybe_hoist);

    // If the lhs is not a variable or phony, hoist the rhs if it's more than
    // just a single side-effecting expression to make sure the rhs executes
    // first.
    if (!lhs->IsAnyOf<ast::IdentifierExpression, ast::PhonyExpression>()) {
      FlushIfNeeded(maybe_hoist, 1);
    }

    maybe_hoist.clear();
    DefaultDecompose(lhs, maybe_hoist);
  }

  void Run() {
    // Traverse all statements, recursively decomposing their expression tree(s)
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
          [&](const ast::CallStatement* s) {  //
            DecomposeStatement(s->expr);
          },
          [&](const ast::ElseStatement* s) {
            DecomposeStatement(s->condition);
          },
          [&](const ast::ForLoopStatement* s) {
            DecomposeStatement(s->condition);
          },
          [&](const ast::IfStatement* s) {  //
            DecomposeStatement(s->condition);
          },
          [&](const ast::ReturnStatement* s) {  //
            DecomposeStatement(s->value);
          },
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
