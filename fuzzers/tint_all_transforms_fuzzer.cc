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

#include "fuzzers/tint_common_fuzzer.h"

namespace tint {
namespace fuzzers {

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  transform::Manager transform_manager;
  transform::DataMap transform_inputs;

  if (!ExtractFirstIndexOffsetInputs(&data, &size, &transform_inputs)) {
    return 0;
  }

  if (!ExtractBindingRemapperInputs(&data, &size, &transform_inputs)) {
    return 0;
  }

  transform_manager.Add<transform::BoundArrayAccessors>();
  transform_manager.Add<transform::EmitVertexPointSize>();
  transform_manager.Add<transform::FirstIndexOffset>();
  transform_manager.Add<transform::BindingRemapper>();
  transform_manager.Add<transform::CalculateArrayLength>();
  transform_manager.Add<transform::CanonicalizeEntryPointIO>();
  transform_manager.Add<transform::DecomposeStorageAccess>();

#if TINT_BUILD_HLSL_WRITER
  transform_manager.Add<transform::Hlsl>();
#endif  // TINT_BUILD_HLSL_WRITER

  fuzzers::CommonFuzzer fuzzer(InputFormat::kWGSL, OutputFormat::kSpv);
  fuzzer.SetTransformManager(&transform_manager, std::move(transform_inputs));

  return fuzzer.Run(data, size);
}

}  // namespace fuzzers
}  // namespace tint
