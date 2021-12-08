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

#include "src/transform/combine_samplers.h"

#include <utility>

#include "src/program_builder.h"
#include "src/sem/array.h"
#include "src/sem/call.h"
#include "src/sem/expression.h"
#include "src/sem/function.h"
#include "src/sem/type_constructor.h"
#include "src/utils/get_or_create.h"
#include "src/utils/transform.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::CombineSamplers);

namespace tint {
namespace transform {

CombineSamplers::CombineSamplers() = default;

CombineSamplers::~CombineSamplers() = default;

void CombineSamplers::Run(CloneContext& ctx, const DataMap&, DataMap&) {
  auto& sem = ctx.src->Sem();

  ctx.ReplaceAll([&](const ast::Function* src) -> const ast::Function* {
    if (auto* f = sem.Get(src)) {
      auto pairs = f->TextureSamplerPairs();
      if (pairs.empty()) {
        return nullptr;
      }
      std::vector<const ast::Variable*> vars;
      for (auto pair : f->TextureSamplerPairs()) {
        const sem::Variable* texture_var = pair.first;
        const sem::Variable* sampler_var = pair.second;
        std::string texture_name =
            ctx.src->Symbols().NameFor(texture_var->Declaration()->symbol);
        std::string sampler_name =
            ctx.src->Symbols().NameFor(sampler_var->Declaration()->symbol);
        const ast::Type* type = CreateASTTypeFor(ctx, texture_var->Type());
        // FIXME: make a unique identifier here
        vars.push_back(ctx.dst->Var(texture_name + sampler_name, type));
      }
      for (auto* var : src->params) {
        if (!var->type->Is<ast::Texture>() && !var->type->Is<ast::Sampler>()) {
          vars.push_back(ctx.Clone(var));
        }
      }
      return ctx.dst->create<ast::Function>(
          ctx.Clone(src->symbol),
          ast::VariableList(vars),
          ctx.Clone(src->return_type),
          ctx.Clone(src->body),
          ctx.Clone(src->decorations),
          ctx.Clone(src->return_type_decorations));
    }
    return nullptr;
  });

  ctx.ReplaceAll([&](const ast::CallExpression* expr)
                     -> const ast::Expression* {
    if (auto* call = sem.Get(expr)) {
      if (auto* intrinsic = call->Target()->As<sem::Intrinsic>()) {
        const auto& signature = intrinsic->Signature();
        int sampler_index = signature.IndexOf(sem::ParameterUsage::kSampler);
        int texture_index = signature.IndexOf(sem::ParameterUsage::kTexture);
        if (sampler_index != -1 && texture_index != -1) {
        }
      } else if (auto* g = call->Target()->As<sem::Function>()) {
        std::vector<sem::TextureSamplerPair> texture_sampler_pairs =
            g->TextureSamplerPairs();
        for (auto pair : texture_sampler_pairs) {
          const sem::Variable* texture_var = pair.first;
          const sem::Variable* sampler_var = pair.second;
          if (auto* param = texture_var->As<const sem::Parameter>()) {
            const sem::Expression* texture = call->Arguments()[param->Index()];
            texture_var = texture->As<sem::VariableUser>()->Variable();
          }
          if (auto* param = sampler_var->As<const sem::Parameter>()) {
            const sem::Expression* sampler = call->Arguments()[param->Index()];
            sampler_var = sampler->As<sem::VariableUser>()->Variable();
          }
        }
      }
    }
    return nullptr;
  });

  ctx.Clone();
}

std::vector<CombineSamplers::CombinedSampler>*
CombineSamplers::CombineTexturesAndSamplers(CloneContext& ctx,
                                            const sem::Function* f) const {
  auto* combined_samplers = new std::vector<CombinedSampler>();
#if 0
  auto& sem = ctx.src->Sem();

  // FIXME: put this in a cache, don't just allocate it.

  for (auto* node : f->Declaration()->body->statements) {
    auto* c = node->As<ast::CallExpression>();
    if (!c) {
      continue;
    }

    auto* call = sem.Get(c);
    if (!call) {
      continue;
    }

    if (auto* intrinsic = call->Target()->As<sem::Intrinsic>()) {
      const auto& signature = intrinsic->Signature();
      int sampler_index = signature.IndexOf(sem::ParameterUsage::kSampler);
      int texture_index = signature.IndexOf(sem::ParameterUsage::kTexture);
      if (sampler_index == -1 || texture_index == -1) {
        continue;
      }
    } else if (auto* g = call->Target()->As<sem::Function>()) {
      std::vector<CombinedSampler>* target_combined_samplers = CombineTexturesAndSamplers(ctx, g);
      if (!target_combined_samplers) {
        continue;
      }
      for (size_t i = 0; i < target_combined_samplers->size(); ++i) {
      }
//      const auto& signature = call->Target()->Signature();
//      for (auto& param : signature.parameters) {
//        if (param.type.isSampler()) {
//        } else if (param.type.isTexture()) {
//        }
//      }
    }
  }
#endif
  return combined_samplers;
}

}  // namespace transform
}  // namespace tint
