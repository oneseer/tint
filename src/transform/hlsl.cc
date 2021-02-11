// Copyright 2020 The Tint Authors.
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

#include "src/transform/hlsl.h"

#include <utility>

#include "src/program_builder.h"
#include "src/semantic/expression.h"
#include "src/type/array_type.h"

namespace tint {
namespace transform {

Hlsl::Hlsl() = default;
Hlsl::~Hlsl() = default;

Transform::Output Hlsl::Run(const Program* in) {
  ProgramBuilder out;
  CloneContext(&out, in)
      .ReplaceAll([this](CloneContext* ctx,
                         ast::TypeConstructorExpression* expr) -> ast::Node* {
        if (auto* sem_expr = ctx->src->Sem().Get(expr)) {
          if (sem_expr->Type()->Is<type::Array>()) {
            /// Hoist array initializers to a module-scoped private constant.
            return PromoteArrayInitializerToConstGlobal(ctx, expr, sem_expr);
          }
        }
        return nullptr;  // Just clone expr
      })
      .Clone();

  return Output{Program(std::move(out))};
}

ast::Expression* Hlsl::PromoteArrayInitializerToConstGlobal(
    CloneContext* ctx,
    ast::TypeConstructorExpression* ast_expr,
    const semantic::Expression* sem_expr) {
  auto symbol = ctx->dst->Symbols().New();
  ctx->dst->GlobalConst(symbol, ctx->Clone(sem_expr->Type()),
                        ast::StorageClass::kPrivate,
                        ctx->CloneWithoutTransform(ast_expr));
  return ctx->dst->Expr(symbol);
}

}  // namespace transform
}  // namespace tint
