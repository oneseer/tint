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

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "src/sem/function.h"
#include "src/sem/statement.h"

#include "src/utils/map.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::CombineSamplers);
TINT_INSTANTIATE_TYPEINFO(tint::transform::CombineSamplers::BindingInfo);

namespace {

bool IsGlobal(const tint::sem::VariablePair& pair) {
  return pair.first->Is<tint::sem::GlobalVariable>() &&
         (!pair.second || pair.second->Is<tint::sem::GlobalVariable>());
}

}  // namespace

namespace tint {
namespace transform {

CombineSamplers::BindingInfo::BindingInfo(const BindingMap& map)
    : binding_map(map) {}
CombineSamplers::BindingInfo::BindingInfo(const BindingInfo& other) = default;
CombineSamplers::BindingInfo::~BindingInfo() = default;

/// The PIMPL state for the CombineSamplers transform
struct CombineSamplers::State {
  /// The clone context
  CloneContext& ctx;

  /// The binding info
  const BindingInfo* binding_info;

  /// Map from a texture/sampler pair to the corresponding combined sampler
  /// variable
  using CombinedTextureSamplerMap =
      std::unordered_map<sem::VariablePair, const ast::Variable*>;

  /// Use sem::BindingPoint without scope.
  using BindingPoint = sem::BindingPoint;

  /// A map of all global texture/sampler variable pairs to the global
  /// combined sampler variable that will replace it.
  CombinedTextureSamplerMap global_combined_texture_samplers_;

  /// A map of all texture/sampler variable pairs that contain a function
  /// parameter to the combined sampler function paramter that will replace it.
  std::unordered_map<const sem::Function*, CombinedTextureSamplerMap>
      function_combined_texture_samplers_;

  /// A placeholder sampler used when a function contains texture-only
  /// references. This will be combined with the separate texture
  /// global to make a combined sampler.
  const ast::Variable* placeholder_sampler_ = nullptr;

  /// A placeholder comparison sampler used when a function makes calls to
  /// intrinsics requiring a comparison sampler. This will be combined
  /// with the separate texture global to make a combined sampler.
  const ast::Variable* placeholder_comparison_sampler_ = nullptr;

  /// Constructor
  /// @param context the clone context
  /// @param info the binding map information
  explicit State(CloneContext& context, const BindingInfo* info)
      : ctx(context), binding_info(info) {}

  /// Performs the transformation
  void Run() {
    auto& sem = ctx.src->Sem();

    int group = 0;
    int binding = 1;

    ctx.ReplaceAll([&](const ast::Function* src) -> const ast::Function* {
      if (auto* func = sem.Get(src)) {
        auto pairs = func->TextureSamplerPairs();
        if (pairs.empty()) {
          return nullptr;
        }
        ast::VariableList vars;
        for (auto pair : func->TextureSamplerPairs()) {
          const sem::Variable* texture_var = pair.first;
          const sem::Variable* sampler_var = pair.second;
          std::string combined_name =
              ctx.src->Symbols().NameFor(texture_var->Declaration()->symbol);
          if (sampler_var) {
            combined_name += "_" + ctx.src->Symbols().NameFor(
                                       sampler_var->Declaration()->symbol);
          }
          if (IsGlobal(pair)) {
            utils::GetOrCreate(global_combined_texture_samplers_, pair, [&] {
              const ast::Type* type =
                  CreateASTTypeFor(ctx, texture_var->Type());
              if (binding_info) {
                BindingPoint texture_bp =
                    texture_var->As<sem::GlobalVariable>()->BindingPoint();
                BindingPoint sampler_bp =
                    sampler_var->As<sem::GlobalVariable>()->BindingPoint();
                SamplerTexturePair bp_pair;
                bp_pair.sampler_binding_point = sampler_bp;
                bp_pair.texture_binding_point = texture_bp;
                auto it = binding_info->binding_map.find(bp_pair);
                if (it != binding_info->binding_map.end()) {
                  group = it->second.group;
                  binding = it->second.binding;
                }
              }
              auto decorations = ctx.dst->GroupAndBinding(group, binding++);
              if (!binding_info) {
                auto* decoration = ctx.dst->Disable(
                    ast::DisabledValidation::kBindingPointCollision);
                decorations.push_back(decoration);
                binding++;
              }
              ctx.Remove(ctx.src->AST().GlobalDeclarations(),
                         texture_var->Declaration());
              if (sampler_var) {
                ctx.Remove(ctx.src->AST().GlobalDeclarations(),
                           sampler_var->Declaration());
              }
              return ctx.dst->Global(ctx.dst->Symbols().New(combined_name),
                                     type, decorations);
            });
          } else {
            const ast::Type* type = CreateASTTypeFor(ctx, texture_var->Type());
            const ast::Variable* var =
                ctx.dst->Param(ctx.dst->Symbols().New(combined_name), type);
            vars.push_back(var);
            function_combined_texture_samplers_[func][pair] = var;
          }
        }
        for (auto* var : src->params) {
          if (!sem.Get(var->type)->IsAnyOf<sem::Texture, sem::Sampler>()) {
            vars.push_back(ctx.Clone(var));
          }
        }
        auto name = ctx.Clone(src->symbol);
        auto* return_type = ctx.Clone(src->return_type);
        auto* body = ctx.Clone(src->body);
        auto decorations = ctx.Clone(src->decorations);
        auto return_type_decorations = ctx.Clone(src->return_type_decorations);
        return ctx.dst->create<ast::Function>(
            name, vars, return_type, body, std::move(decorations),
            std::move(return_type_decorations));
      }
      return nullptr;
    });

    ctx.ReplaceAll([&](const ast::CallExpression* expr)
                       -> const ast::Expression* {
      if (auto* call = sem.Get(expr)) {
        ast::ExpressionList args;
        if (auto* intrinsic = call->Target()->As<sem::Intrinsic>()) {
          const auto& signature = intrinsic->Signature();
          int sampler_index = signature.IndexOf(sem::ParameterUsage::kSampler);
          int texture_index = signature.IndexOf(sem::ParameterUsage::kTexture);
          if (texture_index == -1) {
            return nullptr;
          }
          const sem::Expression* texture = call->Arguments()[texture_index];
          const sem::Expression* sampler =
              sampler_index != -1 ? call->Arguments()[sampler_index] : nullptr;
          auto* texture_var = texture->As<sem::VariableUser>()->Variable();
          auto* sampler_var =
              sampler ? sampler->As<sem::VariableUser>()->Variable() : nullptr;
          sem::VariablePair new_pair(texture_var, sampler_var);
          for (auto* arg : expr->args) {
            auto* type = ctx.src->TypeOf(arg)->UnwrapRef();
            if (type->Is<sem::Texture>()) {
              const ast::Variable* var =
                  IsGlobal(new_pair)
                      ? global_combined_texture_samplers_[new_pair]
                      : function_combined_texture_samplers_
                            [call->Stmt()->Function()][new_pair];
              args.push_back(ctx.dst->Expr(var->symbol));
            } else if (auto* sampler_type = type->As<sem::Sampler>()) {
              if (sampler_type->IsComparison()) {
                if (!placeholder_comparison_sampler_) {
                  ast::DecorationList decorations{
                      ctx.dst->GroupAndBinding(0, 0)};
                  const ast::Type* dst_type =
                      ctx.dst->ty.sampler(ast::SamplerKind::kComparisonSampler);
                  placeholder_sampler_ = ctx.dst->Global(
                      ctx.dst->Symbols().New("placeholder_comparison_sampler"),
                      dst_type, decorations);
                }
                args.push_back(ctx.dst->Expr(placeholder_sampler_->symbol));
              } else {
                if (!placeholder_sampler_) {
                  ast::DecorationList decorations{
                      ctx.dst->GroupAndBinding(0, 0)};
                  const ast::Type* dst_type =
                      ctx.dst->ty.sampler(ast::SamplerKind::kSampler);
                  placeholder_sampler_ = ctx.dst->Global(
                      ctx.dst->Symbols().New("placeholder_sampler"), dst_type,
                      decorations);
                }
                args.push_back(ctx.dst->Expr(placeholder_sampler_->symbol));
              }
            } else {
              args.push_back(ctx.Clone(arg));
            }
          }
          return ctx.dst->Call(ctx.Clone(expr->target.name), args);
        }
        if (auto* callee = call->Target()->As<sem::Function>()) {
          for (auto pair : callee->TextureSamplerPairs()) {
            if (IsGlobal(pair)) {
              continue;
            }
            const sem::Variable* texture_var = pair.first;
            const sem::Variable* sampler_var = pair.second;
            if (auto* param = texture_var->As<sem::Parameter>()) {
              const sem::Expression* texture =
                  call->Arguments()[param->Index()];
              texture_var = texture->As<sem::VariableUser>()->Variable();
            }
            if (auto* param = sampler_var->As<sem::Parameter>()) {
              const sem::Expression* sampler =
                  call->Arguments()[param->Index()];
              sampler_var = sampler->As<sem::VariableUser>()->Variable();
            }
            sem::VariablePair new_pair(texture_var, sampler_var);
            const ast::Variable* var =
                IsGlobal(new_pair) ? global_combined_texture_samplers_[new_pair]
                                   : function_combined_texture_samplers_
                                         [call->Stmt()->Function()][new_pair];
            auto* arg = ctx.dst->Expr(var->symbol);
            args.push_back(arg);
          }
          for (auto* arg : expr->args) {
            if (!ctx.src->TypeOf(arg)
                     ->UnwrapRef()
                     ->IsAnyOf<sem::Texture, sem::Sampler>()) {
              args.push_back(ctx.Clone(arg));
            }
          }
          return ctx.dst->Call(ctx.Clone(expr->target.name), args);
        }
      }
      return nullptr;
    });

    if (!binding_info) {
      for (auto* var : ctx.src->AST().GlobalVariables()) {
        if (auto binding_point = var->BindingPoint()) {
          auto* decoration =
              ctx.dst->Disable(ast::DisabledValidation::kBindingPointCollision);
          ctx.InsertBefore(var->decorations, *var->decorations.begin(),
                           decoration);
        }
      }
    }

    ctx.Clone();
  }
};

CombineSamplers::CombineSamplers() = default;

CombineSamplers::~CombineSamplers() = default;

void CombineSamplers::Run(CloneContext& ctx, const DataMap& inputs, DataMap&) {
  auto* binding_info = inputs.Get<BindingInfo>();
  State(ctx, binding_info).Run();
}

}  // namespace transform
}  // namespace tint
