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

#include "src/transform/binding_remapper.h"

#include "src/program_builder.h"
#include "src/type/access_control_type.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::BindingRemapper::Remappings);

namespace tint {
namespace transform {

BindingRemapper::Remappings::Remappings(BindingPoints bp, AccessControls ac)
    : binding_points(std::move(bp)), access_controls(std::move(ac)) {}

BindingRemapper::Remappings::Remappings(const Remappings&) = default;
BindingRemapper::Remappings::~Remappings() = default;

BindingRemapper::BindingRemapper() = default;
BindingRemapper::~BindingRemapper() = default;

Transform::Output BindingRemapper::Run(const Program* in,
                                       const DataMap& datamap) {
  ProgramBuilder out;
  auto* remappings = datamap.Get<Remappings>();
  if (!remappings) {
    out.Diagnostics().add_error(
        "BindingRemapper did not find the remapping data");
    return Output(Program(std::move(out)));
  }
  CloneContext ctx(&out, in);
  for (auto* var : in->AST().GlobalVariables()) {
    ast::GroupDecoration* group = nullptr;
    ast::BindingDecoration* binding = nullptr;
    for (auto* deco : var->decorations()) {
      if (auto* g = deco->As<ast::GroupDecoration>()) {
        group = g;
      } else if (auto* b = deco->As<ast::BindingDecoration>()) {
        binding = b;
      }
    }
    if (group && binding) {
      BindingPoint from{group->value(), binding->value()};
      auto bp_it = remappings->binding_points.find(from);
      if (bp_it != remappings->binding_points.end()) {
        BindingPoint to = bp_it->second;
        auto* new_group = out.create<ast::GroupDecoration>(to.group);
        auto* new_binding = out.create<ast::BindingDecoration>(to.binding);
        ctx.Replace(group, new_group);
        ctx.Replace(binding, new_binding);
      }
      auto ac_it = remappings->access_controls.find(from);
      if (ac_it != remappings->access_controls.end()) {
        ast::AccessControl ac = ac_it->second;
        auto* ty = var->type();
        if (auto* old_ac = ty->As<type::AccessControl>()) {
          auto* inner_ty = ctx.Clone(old_ac->type());
          auto* new_ac = ctx.dst->create<type::AccessControl>(ac, inner_ty);
          ctx.Replace(old_ac, new_ac);
        } else {
          auto* inner_ty = ctx.Clone(ty);
          auto* new_ac = ctx.dst->create<type::AccessControl>(ac, inner_ty);
          ctx.Replace(ty, new_ac);
        }
      }
    }
  }
  ctx.Clone();
  return Output(Program(std::move(out)));
}

}  // namespace transform
}  // namespace tint
