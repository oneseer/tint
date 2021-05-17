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

#include <unordered_set>
#include <utility>

#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/function.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"

namespace tint {
namespace transform {

InlinePointerLets::InlinePointerLets() = default;

InlinePointerLets::~InlinePointerLets() = default;

Output InlinePointerLets::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);

  // Step 1: Find all the pointer typed `let`s.
  // Note that these must be function-scoped, as module-scoped `let`s are not
  // permitted.
  std::unordered_set<const ast::Variable*> ptr_lets;
  for (auto* node : in->ASTNodes().Objects()) {
    if (auto* let = node->As<ast::VariableDeclStatement>()) {
      if (let->variable()->is_const()) {
        if (auto* var = in->Sem().Get(let->variable())) {
          if (var->Type()->Is<sem::Pointer>()) {
            ptr_lets.emplace(let->variable());
            if (auto* block = in->Sem().Get(let)->Block()) {
              ctx.Remove(block->Declaration()->statements(), let);
            }
          }
        }
      }
    }
  }
  // Step 2: Replace all identifiers that resolve to the pointer-typed `let`
  // declarations with their RHS value.
  ctx.ReplaceAll([&](ast::IdentifierExpression* ident) -> ast::Expression* {
    if (auto* vu = in->Sem().Get<sem::VariableUser>(ident)) {
      auto* var = vu->Variable()->Declaration();
      if (ptr_lets.count(var)) {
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
