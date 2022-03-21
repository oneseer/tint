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

#include "src/tint/transform/unwind_discard_functions.h"

#include <memory>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

#include "src/tint/ast/discard_statement.h"
#include "src/tint/program_builder.h"

#include "src/tint/ast/traverse_expressions.h"
#include "src/tint/sem/block_statement.h"
#include "src/tint/sem/call.h"
#include "src/tint/sem/for_loop_statement.h"
#include "src/tint/sem/if_statement.h"
//#include "src/tint/sem/if_statement.h"
//#include "src/tint/sem/member_accessor_expression.h"
//#include "src/tint/sem/variable.h"
//#include "src/tint/transform/manager.h"
//#include "src/tint/transform/utils/hoist_to_decl_before.h"
//#include "src/tint/utils/scoped_assignment.h"
#include "src/tint/ast/return_statement.h"
#include "src/tint/sem/function.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::UnwindDiscardFunctions);

namespace tint::transform {
namespace {

class State {
 private:
  CloneContext& ctx;
  ProgramBuilder& b;
  const sem::Info& sem;

  // bool module_discard_bool_added = false;
  Symbol module_discard_var_name;

  bool MayDiscard(const sem::Expression* sem_expr) {
    if (!sem_expr || !sem_expr->HasSideEffects()) {
      return false;
    }

    // Find a call expression that may discard
    // TODO: Inefficient, should Resolver add sem::Expression::MayDiscard()?
    bool may_discard = false;
    ast::TraverseExpressions(
        sem_expr->Declaration(), b.Diagnostics(),
        [&](const ast::CallExpression* call) {
          if (auto* f = sem.Get(call)->Target()->As<sem::Function>()) {
            if (f->MayDiscard()) {
              may_discard = true;
              return ast::TraverseAction::Stop;
            }
          }
          return ast::TraverseAction::Descend;
        });
    return may_discard;
  }

  // TODO: This was copied from PromoteSideEffectsToDecl. Move to a transform
  // util. For the input statement, returns the block and statement within that
  // block to insert before/after.
  std::pair<const sem::BlockStatement*, const ast::Statement*>
  GetInsertionPoint(const ast::Statement* stmt) {
    auto* sem_stmt = sem.Get(stmt);
    if (sem_stmt) {
      auto* parent = sem_stmt->Parent();
      if (auto* block = parent->As<sem::BlockStatement>()) {
        // Common case, just insert in the current block above the input
        // statement.
        return {block, stmt};
      }
      if (auto* fl = parent->As<sem::ForLoopStatement>()) {
        if (fl->Declaration()->initializer == stmt) {
          // For loop init, insert above the for loop itself.
          return {fl->Block(), fl->Declaration()};
        }
      }
    }
    return {};
  }

  const ast::IfStatement* IfDiscardReturn(const sem::Expression* sem_expr) {
    // Create return statement for current function
    const ast::Expression* ret_val = nullptr;
    auto* ret_type = sem_expr->Stmt()->Function()->Declaration()->return_type;
    if (!ret_type->Is<ast::Void>()) {
      ret_val = b.Construct(ctx.Clone(ret_type));
    }

    auto* if_discard_return =
        b.If(module_discard_var_name, b.Block(b.Return(ret_val)));

    return if_discard_return;
  }

  void HoistAndInsertBefore(const ast::Statement* stmt,
                            const sem::Expression* sem_expr) {
    auto* expr = sem_expr->Declaration();

    auto ip = GetInsertionPoint(stmt);
    auto var_name = b.Sym();
    auto decl = b.Decl(b.Var(var_name, nullptr, ctx.Clone(expr)));
    ctx.InsertBefore(ip.first->Declaration()->statements, ip.second, decl);

    ctx.InsertBefore(ip.first->Declaration()->statements, ip.second,
                     IfDiscardReturn(sem_expr));

    ctx.Replace(expr, b.Expr(var_name));
  }

  void InsertAfter(const ast::Statement* stmt,
                   const sem::Expression* sem_expr) {
    if (auto* sem_block = sem.Get(stmt)->Parent()) {
      if (auto* sem_fl = sem_block->As<sem::ForLoopStatement>()) {
        if (sem_fl->Declaration()->initializer == stmt) {
          HoistAndInsertBefore(stmt, sem_expr);
          return;
        }
      }
    }

    auto ip = GetInsertionPoint(stmt);
    ctx.InsertAfter(ip.first->Declaration()->statements, ip.second,
                    IfDiscardReturn(sem_expr));
  }

  void Statement(const ast::Statement* stmt) {
    Switch(
        stmt,
        [&](const ast::DiscardStatement* s) {
          if (!module_discard_var_name.IsValid()) {
            module_discard_var_name = b.Sym("tint_discard");

            ctx.dst->AST().AddGlobalVariable(
                b.Var(module_discard_var_name, b.ty.bool_(),
                      ast::StorageClass::kPrivate));
          }

          auto* assign = b.Assign(module_discard_var_name, true);
          ctx.Replace(s, assign);
        },

        //[&](const ast::AssignmentStatement* s) {
        //    if (!sem.Get(s->lhs)->HasSideEffects() &&
        //        !sem.Get(s->rhs)->HasSideEffects()) {
        //        return nullptr;
        //    }
        //    // rhs before lhs
        //    ast::StatementList stmts;
        //    ctx.Replace(s->rhs, Decompose(s->rhs, &stmts));
        //    ctx.Replace(s->lhs, Decompose(s->lhs, &stmts));
        //    InsertBefore(stmts, s);
        //    return ctx.CloneWithoutTransform(s);
        //},
        [&](const ast::CallStatement* s) {
          auto sem_expr = sem.Get(s->expr);
          if (!MayDiscard(sem_expr)) {
            return;
          }
          InsertAfter(s, sem_expr);
        },
        [&](const ast::ElseStatement* s) {
          if (MayDiscard(sem.Get(s->condition))) {
            TINT_ICE(Transform, b.Diagnostics())
                << "Unexpected ElseIf condition that may discard. Make sure "
                   "transform::PromoteSideEffectsToDecl was run first.";
          }
        },
        [&](const ast::ForLoopStatement* s) {
          if (MayDiscard(sem.Get(s->condition))) {
            TINT_ICE(Transform, b.Diagnostics())
                << "Unexpected ForLoopStatement condition that may discard. "
                   "Make sure transform::PromoteSideEffectsToDecl was run "
                   "first.";
          }
        },
        [&](const ast::IfStatement* s) {
          auto sem_expr = sem.Get(s->condition);
          if (!MayDiscard(sem_expr)) {
            return;
          }
          HoistAndInsertBefore(s, sem_expr);
        },
        [&](const ast::ReturnStatement* s) {
          auto sem_expr = sem.Get(s->value);
          if (!MayDiscard(sem_expr)) {
            return;
          }
          HoistAndInsertBefore(s, sem_expr);
        },
        [&](const ast::SwitchStatement* s) {
          auto sem_expr = sem.Get(s->condition);
          if (!MayDiscard(sem_expr)) {
            return;
          }
          HoistAndInsertBefore(s, sem_expr);
        },
        [&](const ast::VariableDeclStatement* s) {
          auto* var = s->variable;
          if (!var->constructor) {
            return;
          }

          auto sem_expr = sem.Get(var->constructor);
          if (!MayDiscard(sem_expr)) {
            return;
          }
          InsertAfter(s, sem_expr);
        }
        //    [](Default) {
        //    // Other statement types don't have expressions
        //    return nullptr;
        //}

    );
  }

 public:
  explicit State(CloneContext& ctx_in)
      : ctx(ctx_in), b(*ctx_in.dst), sem(ctx_in.src->Sem()) {}

  void Run() {
    ctx.ReplaceAll(
        [&](const ast::BlockStatement* block) -> const ast::Statement* {
          // If this block is for an else-if statement, process the else-if now.
          auto* sem_block = sem.Get(block);
          if (auto* sem_else = sem_block->Parent()->As<sem::ElseStatement>()) {
            Statement(sem_else->Declaration());
          }

          for (auto* stmt : block->statements) {
            Statement(stmt);

            // Handle for loops, as they are the only other AST node that
            // contains statements outside of BlockStatements.
            if (auto* fl = stmt->As<ast::ForLoopStatement>()) {
              Statement(fl->initializer);
              Statement(fl->continuing);
            }
          }

          return nullptr;
        }

    );

    ctx.Clone();
  }
};

}  // namespace

UnwindDiscardFunctions::UnwindDiscardFunctions() = default;
UnwindDiscardFunctions::~UnwindDiscardFunctions() = default;

void UnwindDiscardFunctions::Run(CloneContext& ctx,
                                 const DataMap&,
                                 DataMap&) const {
  State state(ctx);
  state.Run();
}

}  // namespace tint::transform
