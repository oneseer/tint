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

#include "src/transform/manager.h"

/// If set to 1 then the transform::Manager will dump the WGSL of the program
/// before and after each transform. Helpful for debugging bad output.
#define PRINT_PROGRAM_FOR_EACH_TRANSFORM 0

#if PRINT_PROGRAM_FOR_EACH_TRANSFORM
#if TINT_BUILD_WGSL_WRITER
#include "src/writer/wgsl/generator.h"
#else
#error \
    "PRINT_PROGRAM_FOR_EACH_TRANSFORM can only be used with TINT_BUILD_WGSL_WRITER enabled" // NOLINT
#endif
#endif

TINT_INSTANTIATE_TYPEINFO(tint::transform::Manager);

namespace tint {
namespace transform {

Manager::Manager() = default;
Manager::~Manager() = default;

Output Manager::Run(const Program* program, const DataMap& data) {
  Output out;
  if (!transforms_.empty()) {
    for (auto& transform : transforms_) {
#if PRINT_PROGRAM_FOR_EACH_TRANSFORM
      {
        writer::wgsl::Generator generator(program);
        TINT_ASSERT(Transform, generator.Generate());
        std::cout << "---------------------------------------------------------"
                  << std::endl;
        std::cout << "-- Input to " << transform->TypeInfo().name << ":"
                  << std::endl;
        std::cout << "---------------------------------------------------------"
                  << std::endl;
        std::cout << generator.result() << std::endl;
        std::cout << "---------------------------------------------------------"
                  << std::endl
                  << std::endl;
      }
#endif

      auto res = transform->Run(program, data);
      out.program = std::move(res.program);
      out.data.Add(std::move(res.data));
      if (!out.program.IsValid()) {
        return out;
      }
      program = &out.program;

#if PRINT_PROGRAM_FOR_EACH_TRANSFORM
      if (transform == transforms_.back()) {
        writer::wgsl::Generator generator(program);
        TINT_ASSERT(Transform, generator.Generate());
        std::cout << "---------------------------------------------------------"
                  << std::endl;
        std::cout << "-- Result of " << transform->TypeInfo().name << ":"
                  << std::endl;
        std::cout << "---------------------------------------------------------"
                  << std::endl;
        std::cout << generator.result() << std::endl;
        std::cout << "---------------------------------------------------------"
                  << std::endl
                  << std::endl;
      }
#endif
    }
  } else {
    out.program = program->Clone();
  }

  return out;
}

}  // namespace transform
}  // namespace tint
