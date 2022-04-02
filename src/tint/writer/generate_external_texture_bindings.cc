// Copyright 2022 The Tint Authors.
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

#include "src/tint/writer/generate_external_texture_bindings.h"
#include "src/tint/ast/external_texture.h"
#include "src/tint/ast/module.h"
// #include "src/tint/inspector/inspector.h"
#include "src/tint/program.h"
#include "src/tint/sem/variable.h"

namespace tint::writer {

transform::MultiplanarExternalTexture::BindingsMap
GenerateExternalTextureBindings(const Program* program) {
  // TODO(tint:BUG_NUMBER_HERE!!!!): Use Inspector once we can get binding info
  // for all variables, not just those referenced by entry points.

  // Collect next valid binding number per group
  std::unordered_map<uint32_t, uint32_t> group_to_next_binding_number;
  std::vector<sem::BindingPoint> ext_tex_bps;
  for (auto* var : program->AST().GlobalVariables()) {
    if (auto sem_var = program->Sem().Get(var)->As<sem::GlobalVariable>()) {
      auto bp = sem_var->BindingPoint();
      auto& n = group_to_next_binding_number[bp.group];
      n = std::max(n, bp.binding + 1);

      if (var->type->Is<ast::ExternalTexture>()) {
        ext_tex_bps.emplace_back(bp);
      }
    }
  }

  transform::MultiplanarExternalTexture::BindingsMap new_bindings_map;
  for (auto bp : ext_tex_bps) {
    uint32_t g = bp.group;
    uint32_t& next_num = group_to_next_binding_number[g];
    auto new_bps = transform::BindingPoints{{g, next_num++}, {g, next_num++}};
    new_bindings_map[bp] = new_bps;
  }
  return new_bindings_map;

  // This is how I'd do it with the Inspector
  /*
    inspector::Inspector inspector(program);
    transform::MultiplanarExternalTexture::BindingsMap new_bindings_map;
    for (auto entry_point : inspector.GetEntryPoints()) {
      // Collect next valid binding number per group
      std::unordered_map<uint32_t, uint32_t> group_to_next_binding_number;
      auto all_bindings = inspector.GetResourceBindings(entry_point.name);
      for (auto& b : all_bindings) {
        auto& n = group_to_next_binding_number[b.bind_group];
        n = std::max(n, b.binding + 1);
      }

      auto ext_bindings =
          inspector.GetExternalTextureResourceBindings(entry_point.name);

      for (const auto& b : ext_bindings) {
        auto old_bp = transform::BindingPoint{b.bind_group, b.binding};

        uint32_t g = b.bind_group;
        uint32_t& next_num = group_to_next_binding_number[g];
        auto new_bps = transform::BindingPoints{{g, next_num++}, {g,
    next_num++}};

        new_bindings_map[old_bp] = new_bps;
      }
      return new_bindings_map;
  */

  /*

  // Build set of all currently assigned binding groups
  std::unordered_set<uint32_t> used_groups;
  // for (auto* v : program->AST().GlobalVariables()) {
  //   if (auto bp = v->BindingPoint()) {
  //     used_groups.insert(bp.group->value);
  //   }
  // }
  auto all_bindings = inspector.GetResourceBindings(entry_point.name);
  for (auto& b : all_bindings) {
    used_groups.insert(b.bind_group);
  }

  auto get_next_unused_group = [&, next_group =
                                       uint32_t(0)]() mutable -> uint32_t {
    while (used_groups.count(next_group)) {
      ++next_group;
    }
    return next_group;
  };

  using BindingPoint = transform::BindingPoint;
  using BindingPoints = transform::BindingPoints;

  // for (auto entry_point : inspector.GetEntryPoints()) {
  auto ext_bindings =
      inspector.GetExternalTextureResourceBindings(entry_point.name);

  for (const auto& b : ext_bindings) {
    BindingPoint old_bp = {b.bind_group, b.binding};

    uint32_t new_group = get_next_unused_group();
    BindingPoints new_bps = {{new_group, 0}, {new_group, 1}};

    new_bindings_map[old_bp] = new_bps;
  }
  //}
  return new_bindings_map;
  */
}

}  // namespace tint::writer
