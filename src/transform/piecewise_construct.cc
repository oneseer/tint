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

#include "src/transform/piecewise_construct.h"

#include "src/program_builder.h"
#include "src/semantic/expression.h"
#include "src/semantic/statement.h"

namespace tint {
namespace transform {

PiecewiseConstruct::PiecewiseConstruct() = default;
PiecewiseConstruct::~PiecewiseConstruct() = default;

Transform::Output PiecewiseConstruct::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);

  auto& sem = in->Sem();

  for (auto* node : in->ASTNodes().Objects()) {
    if (auto* constructor = node->As<ast::TypeConstructorExpression>()) {
      auto* constructor_sem = sem.Get(constructor);
      if (auto* str =
              constructor_sem->Type()->UnwrapAll()->As<type::Struct>()) {
        auto* stmt = constructor_sem->Stmt();
        auto* block = stmt->Block();
        auto name = ctx.dst->Symbols().New();
        auto* var = ctx.dst->Var(name, ctx.Clone(constructor_sem->Type()),
                                 ast::StorageClass::kFunction);
        auto* var_decl = ctx.dst->create<ast::VariableDeclStatement>(var);
        ctx.InsertBefore(block->statements(), stmt->Declaration(), var_decl);

        size_t member_index = 0;
        for (auto* val : constructor->values()) {
          auto* member = str->impl()->members()[member_index++];
          auto* assign = ctx.dst->Assign(
              ctx.dst->MemberAccessor(name, ctx.Clone(member->symbol())),
              ctx.Clone(val));
          ctx.InsertBefore(block->statements(), stmt->Declaration(), assign);
        }

        ctx.Replace(constructor, ctx.dst->Expr(name));
      }
    }
  }

  ctx.Clone();

  return Output(Program(std::move(out)));
}

}  // namespace transform
}  // namespace tint
