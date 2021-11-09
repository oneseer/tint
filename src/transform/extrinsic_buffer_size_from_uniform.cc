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

#include "src/transform/extrinsic_buffer_size_from_uniform.h"

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "src/ast/call_statement.h"
#include "src/ast/disable_validation_decoration.h"
#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/call.h"
#include "src/sem/statement.h"
#include "src/sem/struct.h"
#include "src/sem/variable.h"
#include "src/utils/get_or_create.h"
#include "src/utils/hash.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::ExtrinsicBufferSizeFromUniform);
TINT_INSTANTIATE_TYPEINFO(
    tint::transform::ExtrinsicBufferSizeFromUniform::Config);
TINT_INSTANTIATE_TYPEINFO(
    tint::transform::ExtrinsicBufferSizeFromUniform::BufferSizeFromUniform);

namespace tint {
namespace transform {

ExtrinsicBufferSizeFromUniform::ExtrinsicBufferSizeFromUniform() = default;
ExtrinsicBufferSizeFromUniform::~ExtrinsicBufferSizeFromUniform() = default;

ExtrinsicBufferSizeFromUniform::BufferSizeFromUniform::BufferSizeFromUniform(
    ProgramID pid,
    sem::BindingPoint ubo_binding,
    uint32_t size_index)
    : Base(pid), ubo_binding(ubo_binding), size_index(size_index) {}
ExtrinsicBufferSizeFromUniform::BufferSizeFromUniform::
    ~BufferSizeFromUniform() = default;
std::string
ExtrinsicBufferSizeFromUniform::BufferSizeFromUniform::InternalName() const {
  return "buffer_size_from_uniform";
}

const ExtrinsicBufferSizeFromUniform::BufferSizeFromUniform*
ExtrinsicBufferSizeFromUniform::BufferSizeFromUniform::Clone(
    CloneContext* ctx) const {
  return ctx->dst->ASTNodes()
      .Create<ExtrinsicBufferSizeFromUniform::BufferSizeFromUniform>(
          ctx->dst->ID(), ubo_binding, size_index);
}

void ExtrinsicBufferSizeFromUniform::Run(CloneContext& ctx,
                                         const DataMap& inputs,
                                         DataMap&) {
  auto* cfg = inputs.Get<Config>();
  if (cfg == nullptr) {
    ctx.dst->Diagnostics().add_error(
        diag::System::Transform,
        "missing transform data for " + std::string(TypeInfo().name));
    return;
  }

  for (auto* var : ctx.src->AST().GlobalVariables()) {
    if (auto binding_point = var->BindingPoint()) {
      sem::BindingPoint bp{binding_point.group->value,
                           binding_point.binding->value};
      auto idx_itr = cfg->bindpoint_to_ubo_and_size_index.find(bp);
      if (idx_itr != cfg->bindpoint_to_ubo_and_size_index.end()) {
        auto* sem = ctx.src->Sem().Get(var);
        auto* ty = sem->Type()->UnwrapRef();
        const ast::Type* inner_ty = CreateASTTypeFor(ctx, ty);
        ast::DecorationList decorations = ctx.Clone(var->decorations);

        auto* decoration = ctx.dst->ASTNodes().Create<BufferSizeFromUniform>(
            ctx.dst->ID(), idx_itr->second.ubo_binding,
            idx_itr->second.size_index);
        decorations.push_back(decoration);

        auto* new_var = ctx.dst->create<ast::Variable>(
            ctx.Clone(var->source), ctx.Clone(var->symbol),
            var->declared_storage_class, var->declared_access, inner_ty,
            var->is_const, ctx.Clone(var->constructor), std::move(decorations));

        ctx.Replace(var, new_var);
      }
    }
  }
  ctx.Clone();
}

ExtrinsicBufferSizeFromUniform::Config::Config() = default;
ExtrinsicBufferSizeFromUniform::Config::Config(const Config&) = default;
ExtrinsicBufferSizeFromUniform::Config::~Config() = default;

}  // namespace transform
}  // namespace tint
