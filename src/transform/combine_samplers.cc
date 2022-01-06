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
#include <vector>

#include "src/sem/function.h"
#include "src/sem/statement.h"

#include "src/utils/map.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::CombineSamplers);

namespace {

bool IsGlobal(const tint::sem::VariablePair& pair) {
  return pair.first->Is<tint::sem::GlobalVariable>() &&
         pair.second->Is<tint::sem::GlobalVariable>();
}

}  // namespace

namespace tint {
namespace transform {

/// The PIMPL state for the SimplyPointers transform
struct CombineSamplers::State {
  /// The clone context
  CloneContext& ctx;

  typedef std::unordered_map<sem::VariablePair, const ast::Variable*>
      CombinedTextureSamplerMap;
  CombinedTextureSamplerMap global_combined_texture_samplers_;
  std::unordered_map<const sem::Function*, CombinedTextureSamplerMap>
      function_combined_texture_samplers_;
  const ast::Variable* dummy_sampler_ = nullptr;

  /// Constructor
  explicit State(CloneContext& context) : ctx(context) {}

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
              auto decorations = ctx.dst->GroupAndBinding(group, binding++);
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
        return ctx.dst->create<ast::Function>(
            ctx.Clone(src->symbol), vars, ctx.Clone(src->return_type),
            ctx.Clone(src->body), ctx.Clone(src->decorations),
            ctx.Clone(src->return_type_decorations));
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
          if (!dummy_sampler_) {
            ast::DecorationList decorations{
                ctx.dst->create<ast::GroupDecoration>(0),
                ctx.dst->create<ast::BindingDecoration>(0)};
            const ast::Type* type =
                ctx.dst->create<ast::Sampler>(ast::SamplerKind::kSampler);
            dummy_sampler_ = ctx.dst->Global(
                ctx.dst->Symbols().New("dummy_sampler"), type, decorations);
          }
          const ast::Variable* var;
          sem::VariablePair new_pair(texture_var, sampler_var);
          if (IsGlobal(new_pair)) {
            var = global_combined_texture_samplers_[new_pair];
          } else {
            var = function_combined_texture_samplers_[call->Stmt()->Function()]
                                                     [new_pair];
          }
          auto* arg = ctx.dst->create<ast::IdentifierExpression>(var->symbol);
          args.push_back(arg);
          arg = ctx.dst->create<ast::IdentifierExpression>(
              dummy_sampler_->symbol);
          args.push_back(arg);
          for (auto* arg : expr->args) {
            if (!ctx.src->TypeOf(arg)->UnwrapRef()->Is<sem::Texture>() &&
                !ctx.src->TypeOf(arg)->UnwrapRef()->Is<sem::Sampler>()) {
              args.push_back(ctx.Clone(arg));
            }
          }
          if (expr->target.name) {
            return ctx.dst->create<ast::CallExpression>(
                ctx.Clone(expr->target.name), args);
          } else {
            return ctx.dst->create<ast::CallExpression>(
                ctx.Clone(expr->target.type), args);
          }
        } else if (auto* callee = call->Target()->As<sem::Function>()) {
          for (auto pair : callee->TextureSamplerPairs()) {
            if (IsGlobal(pair)) {
              continue;
            }
            const sem::Variable* texture_var = pair.first;
            const sem::Variable* sampler_var = pair.second;
            if (auto* param = texture_var->As<const sem::Parameter>()) {
              const sem::Expression* texture =
                  call->Arguments()[param->Index()];
              texture_var = texture->As<sem::VariableUser>()->Variable();
            }
            if (auto* param = sampler_var->As<const sem::Parameter>()) {
              const sem::Expression* sampler =
                  call->Arguments()[param->Index()];
              sampler_var = sampler->As<sem::VariableUser>()->Variable();
            }
            const ast::Variable* var;
            sem::VariablePair new_pair(texture_var, sampler_var);
            if (IsGlobal(new_pair)) {
              var = global_combined_texture_samplers_[new_pair];
            } else {
              var =
                  function_combined_texture_samplers_[call->Stmt()->Function()]
                                                     [new_pair];
            }
            auto* arg = ctx.dst->create<ast::IdentifierExpression>(var->symbol);
            args.push_back(arg);
          }
          for (auto* arg : expr->args) {
            if (!ctx.src->TypeOf(arg)->UnwrapRef()->Is<sem::Texture>() &&
                !ctx.src->TypeOf(arg)->UnwrapRef()->Is<sem::Sampler>()) {
              args.push_back(ctx.Clone(arg));
            }
          }
          if (expr->target.name) {
            return ctx.dst->create<ast::CallExpression>(
                ctx.Clone(expr->target.name), args);
          } else {
            return ctx.dst->create<ast::CallExpression>(
                ctx.Clone(expr->target.type), args);
          }
        }
      }
      return nullptr;
    });

    ctx.Clone();
  }
};

CombineSamplers::CombineSamplers() = default;

CombineSamplers::~CombineSamplers() = default;

void CombineSamplers::Run(CloneContext& ctx, const DataMap&, DataMap&) {
  State(ctx).Run();
}

}  // namespace transform
}  // namespace tint
