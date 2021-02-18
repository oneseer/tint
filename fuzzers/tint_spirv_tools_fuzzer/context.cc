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

#include "fuzzers/tint_spirv_tools_fuzzer/context.h"

#include <fstream>

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {

Context::Context() : mutator_cache_(nullptr), cli_params_() {}

Context* Context::Get() {
  static auto* context = new Context;
  return context;
}

void Context::Initialize(CliParams cli_params) {
  mutator_cache_ =
      std::make_unique<MutatorCache>(cli_params.mutator_cache_size);
  cli_params_ = std::move(cli_params);
}

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint
