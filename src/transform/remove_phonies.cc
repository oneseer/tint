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

#include "src/transform/remove_phonies.h"

#include <memory>
#include <unordered_map>
#include <utility>

#include "src/ast/traverse_expressions.h"
#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/function.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"
#include "src/utils/scoped_assignment.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::RemovePhonies);

namespace tint {
namespace transform {

RemovePhonies::RemovePhonies() = default;

RemovePhonies::~RemovePhonies() = default;

void RemovePhonies::Run(CloneContext& ctx, const DataMap&, DataMap&) {
  for (auto* node : ctx.src->ASTNodes().Objects()) {
    if (auto* stmt = node->As<ast::AssignmentStatement>()) {
      if (stmt->lhs->Is<ast::PhonyExpression>()) {
        auto* sem = ctx.src->Sem().Get(stmt);
        auto* block = tint::As<sem::BlockStatement>(sem->Parent());
        if (!block) {
          TINT_ICE(Transform, ctx.dst->Diagnostics())
              << "cannot remove phony assignment in non-block";
          return;
        }

        if (!ast::TraverseExpressions(
                stmt->rhs, ctx.dst->Diagnostics(),
                [&](const ast::CallExpression* call) {
                  auto* call_stmt = ctx.dst->CallStmt(ctx.Clone(call));
                  ctx.InsertBefore(block->Declaration()->statements, stmt,
                                   call_stmt);
                  return ast::TraverseAction::Skip;
                })) {
          return;
        }

        ctx.Remove(block->Declaration()->statements, stmt);
      }
    }
  }

  ctx.Clone();
}

}  // namespace transform
}  // namespace tint
