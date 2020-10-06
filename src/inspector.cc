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

#include "src/inspector.h"

#include <algorithm>

#include "src/ast/function.h"

namespace tint {
namespace inspector {

namespace {

/// Removes all duplicate entries from a vector. Has the side effect of sorting.
/// @param v the vector to be de-duplicated
void EraseDuplicates(std::vector<std::string>& v) {
  std::sort(v.begin(), v.end());
  v.erase(std::unique(v.begin(), v.end()), v.end());
}

/// Gets an entry point entry by its name, and creates a new entry if needed.
/// @returns a entry point entry of the given name
/// @param v vector to get the entry point from
/// @param name name of the entry point to get
EntryPoint& FindEntryPointByName(std::vector<EntryPoint>& v,
                                 const std::string& name) {
  for (auto& entry_point : v) {
    if (entry_point.name == name) {
      return entry_point;
    }
  }

  v.push_back(EntryPoint());
  v.back().name = name;
  return v.back();
}

}  // namespace

EntryPoint::EntryPoint() = default;
EntryPoint::EntryPoint(EntryPoint&) = default;
EntryPoint::EntryPoint(EntryPoint&&) = default;
EntryPoint::~EntryPoint() = default;

Inspector::Inspector(const ast::Module& module) : module_(module) {}

Inspector::~Inspector() = default;

std::vector<EntryPoint> Inspector::GetEntryPoints() {
  std::vector<EntryPoint> result;

  for (const auto& func : module_.functions()) {
    if (func->IsEntryPoint()) {
      auto& entry_point = FindEntryPointByName(result, func->name());

      entry_point.name = func->name();
      entry_point.stage = func->pipeline_stage();
      std::tie(entry_point.workgroup_size_x, entry_point.workgroup_size_y,
               entry_point.workgroup_size_z) = func->workgroup_size();

      for (auto* var : func->referenced_inout_variables()) {
        if (var->storage_class() == ast::StorageClass::kInput) {
          entry_point.input_variables.push_back(var->name());
        } else {
          entry_point.output_variables.push_back(var->name());
        }
      }
    } else {
      for (const auto& ancestor : func->ancestor_entry_points()) {
        auto& entry_point = FindEntryPointByName(result, ancestor);
        for (auto* var : func->referenced_inout_variables()) {
          if (var->storage_class() == ast::StorageClass::kInput) {
            entry_point.input_variables.push_back(var->name());
          } else {
            entry_point.output_variables.push_back(var->name());
          }
        }
      }
    }
  }

  for (auto& entry_point : result) {
    EraseDuplicates(entry_point.input_variables);
    EraseDuplicates(entry_point.output_variables);
  }

  return result;
}

}  // namespace inspector
}  // namespace tint
