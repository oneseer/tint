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

#include "src/transform/splat_vector_initializer.h"

#include <utility>

#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/expression.h"

namespace tint {
namespace transform {

SplatVectorInitializer::SplatVectorInitializer() = default;

SplatVectorInitializer::~SplatVectorInitializer() = default;

Output SplatVectorInitializer::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);

  // Scan the AST nodes for single-value vector initializers, and replace with a
  // multi-value initializer created from a constant value of the former
  // initializer.
  for (auto* src_node : ctx.src->ASTNodes().Objects()) {
    if (auto* src_init = src_node->As<ast::TypeConstructorExpression>()) {
      auto* src_sem_expr = ctx.src->Sem().Get(src_init);
      if (!src_sem_expr) {
        TINT_ICE(ctx.dst->Diagnostics())
            << "ast::TypeConstructorExpression has no semantic expression node";
        continue;
      }
      auto* src_sem_stmt = src_sem_expr->Stmt();
      if (!src_sem_stmt) {
        // Expression is outside of a statement. This usually means the
        // expression is part of a global (module-scope) constant declaration.
        // These must be constexpr, and so cannot contain the type of
        // expressions that must be sanitized.
        continue;
      }
      if (!src_init->type()) {
        continue;
      }

      auto* src_vec = src_init->type()->As<ast::Vector>();
      if (!src_vec) {
        continue;
      }

      if (src_init->values().size() != 1) {
        continue;
      }

      // Hoist out the single vector initializer into its own constant and
      // insert before usage
      tint::Symbol dst_new_constant_ident_name;
      {
        auto* src_init_expr = src_init->values()[0];
        auto* src_stmt = src_sem_stmt->Declaration();

        auto dst_symbol = ctx.dst->Sym();
        auto* dst_ty = ctx.Clone(src_vec->type());
        auto* dst_init = ctx.Clone(src_init_expr);
        auto* dst_var = ctx.dst->Const(dst_symbol, dst_ty, dst_init);
        auto* dst_var_decl = ctx.dst->Decl(dst_var);
        ctx.InsertBefore(src_sem_stmt->Block()->Declaration()->statements(),
                         src_stmt, dst_var_decl);

        dst_new_constant_ident_name = dst_symbol;
      }

      // Replace type constructor with one that is initialized N times with the
      // new constant identifier
      {
        auto dst_symbol = ctx.dst->Sym();
        auto* dst_ty = ctx.Clone(src_init->type());

        // Create the new list of values, sized appropriately
        ast::ExpressionList dst_vals;
        dst_vals.resize(src_vec->size());
        for (auto*& v : dst_vals) {
          v = ctx.dst->Expr(dst_new_constant_ident_name);
        }

        auto* dst_init = ctx.dst->Construct(dst_ty, dst_vals);

        ctx.Replace(src_init, dst_init);
      }
    }
  }

  ctx.Clone();

  return Output(Program(std::move(out)));
}

}  // namespace transform
}  // namespace tint
