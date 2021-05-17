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

#include "src/transform/inline_pointer_lets.h"

#include <unordered_map>
#include <utility>

#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/function.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"
#include "src/utils/scoped_assignment.h"

namespace tint {
namespace transform {
namespace {

/// Traverses the expression `expr` calling `cb` for each non-const variables
/// that is not the originating variable for the expression. These variables
/// should be saved when inlining a pointer typed `let` expression.
/// @param program the program that owns all the expression nodes
/// @param expr the expression to traverse
/// @param contains_orig_var true if `expr` contains the originating variable
/// @param cb a function like object with the signature
/// `void(const ast::Function*)`, which is called for each variable to save
template <typename F>
void CollectSavedVariables(const Program* program,
                           const ast::Expression* expr,
                           bool contains_orig_var,
                           F&& cb) {
  if (auto* m = expr->As<ast::MemberAccessorExpression>()) {
    CollectSavedVariables(program, m->structure(), contains_orig_var, cb);
    return;
  }

  if (auto* a = expr->As<ast::ArrayAccessorExpression>()) {
    CollectSavedVariables(program, a->array(), contains_orig_var, cb);
    CollectSavedVariables(program, a->idx_expr(), false, cb);
    return;
  }

  if (auto* b = expr->As<ast::BinaryExpression>()) {
    CollectSavedVariables(program, b->lhs(), contains_orig_var, cb);
    CollectSavedVariables(program, b->rhs(), false, cb);
    return;
  }

  if (auto* u = expr->As<ast::UnaryOpExpression>()) {
    CollectSavedVariables(program, u->expr(), contains_orig_var, cb);
    return;
  }

  if (!contains_orig_var) {
    if (auto* i = expr->As<ast::IdentifierExpression>()) {
      if (auto* user = program->Sem().Get<sem::VariableUser>(i)) {
        auto* var = user->Variable()->Declaration();
        if (!var->is_const()) {
          cb(var);
        }
      }
    }
  }
}

}  // namespace

InlinePointerLets::InlinePointerLets() = default;

InlinePointerLets::~InlinePointerLets() = default;

Output InlinePointerLets::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);

  struct PtrLet {
    std::unordered_map<const ast::Variable*, Symbol> saved_vars;
  };

  // Find all the pointer typed `let`s.
  // Note that these must be function-scoped, as module-scoped `let`s are not
  // permitted.
  std::unordered_map<const ast::Variable*, PtrLet> ptr_lets;
  for (auto* node : in->ASTNodes().Objects()) {
    if (auto* let = node->As<ast::VariableDeclStatement>()) {
      if (!let->variable()->is_const()) {
        // Not a `let` declaration. Ignore.
        continue;
      }

      auto* var = in->Sem().Get(let->variable());
      if (!var->Type()->Is<sem::Pointer>()) {
        // Not a pointer type. Ignore.
        continue;
      }

      auto* block = ctx.src->Sem().Get(let)->Block()->Declaration();

      PtrLet ptr_let;
      CollectSavedVariables(
          ctx.src, var->Declaration()->constructor(), true,
          [&](const ast::Variable* to_save) {
            auto to_save_name = ctx.Clone(to_save->symbol());
            auto saved_name = ctx.dst->Symbols().New(
                ctx.src->Symbols().NameFor(var->Declaration()->symbol()) + "_" +
                ctx.src->Symbols().NameFor(to_save->symbol()) + "_save");
            auto* saved = ctx.dst->Decl(ctx.dst->Const(
                saved_name, nullptr, ctx.dst->Expr(to_save_name)));
            ctx.InsertAfter(block->statements(), let, saved);
            ptr_let.saved_vars.emplace(to_save, saved_name);
          });

      ptr_lets.emplace(let->variable(), std::move(ptr_let));
      ctx.Remove(block->statements(), let);
    }
  }

  // Replace all identifiers that resolve to the pointer-typed `let`
  // declarations with their initializer value. Special care needs to be made
  // for identifiers inside the inlined expression that resolve to mutable
  // variables. These need to be replaced with the saved variables, which
  // capture the value of the mutable variables at the point of the original
  // ptr-let declaration.
  PtrLet* current_ptr_let = nullptr;
  ctx.ReplaceAll([&](ast::IdentifierExpression* ident) -> ast::Expression* {
    if (auto* vu = in->Sem().Get<sem::VariableUser>(ident)) {
      auto* var = vu->Variable()->Declaration();

      if (current_ptr_let) {
        // Currently inside the call to Clone(var->constructor()).
        // Look to see if we need to swap this IdentifierExpression with a saved
        // variable.
        auto it = current_ptr_let->saved_vars.find(var);
        if (it != current_ptr_let->saved_vars.end()) {
          return ctx.dst->Expr(it->second);
        }
      }

      auto it = ptr_lets.find(var);
      if (it != ptr_lets.end()) {
        utils::ScopedAssignment<PtrLet*> sa(current_ptr_let, &it->second);
        return ctx.Clone(var->constructor());
      }
    }
    return nullptr;
  });

  ctx.Clone();

  return Output(Program(std::move(out)));
}

}  // namespace transform
}  // namespace tint
