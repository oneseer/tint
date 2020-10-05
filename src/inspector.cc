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

#include "src/ast/function.h"

namespace tint {
namespace inspector {

EntryPoint::EntryPoint(std::string name,
                       ast::PipelineStage stage,
                       std::tuple<uint32_t, uint32_t, uint32_t> workgroup_size)
    : name(name), stage(stage), workgroup_size(workgroup_size) {}

EntryPoint::EntryPoint(EntryPoint& other) {
  name = other.name;
  stage = other.stage;
  workgroup_size = other.workgroup_size;
}

EntryPoint::EntryPoint(EntryPoint&& other) {
  name = other.name;
  stage = other.stage;
  workgroup_size = other.workgroup_size;
}

EntryPoint::~EntryPoint() = default;

Inspector::Inspector(const ast::Module& module) : module_(module) {}

Inspector::~Inspector() = default;

std::vector<EntryPoint> Inspector::GetEntryPoints() {
  std::vector<EntryPoint> result;
  for (const auto& func : module_.functions()) {
    if (func->IsEntryPoint()) {
      result.push_back(EntryPoint(func->name(), func->pipeline_stage(),
                                  func->workgroup_size()));
    }
  }

  return result;
}

}  // namespace inspector
}  // namespace tint
