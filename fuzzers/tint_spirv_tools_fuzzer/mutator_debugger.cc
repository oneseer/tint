// Copyright 2021 Vasyl Teliman.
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

#include <memory>
#include <string>
#include <vector>

#include "fuzzers/tint_spirv_tools_fuzzer/cli.h"
#include "fuzzers/tint_spirv_tools_fuzzer/mutator.h"
#include "fuzzers/tint_spirv_tools_fuzzer/spirv_fuzz_mutator.h"
#include "fuzzers/tint_spirv_tools_fuzzer/spirv_reduce_mutator.h"
#include "fuzzers/tint_spirv_tools_fuzzer/util.h"

int main(int argc, const char** argv) {
  auto params = tint::fuzzers::spvtools_fuzzer::ParseCliParams(argc, argv);

  auto* original_binary_path = params.original_binary_path.Get();
  if (!original_binary_path) {
    std::cout << "Original binary path must be set" << std::endl;
    return 0;
  }

  std::vector<uint32_t> original_binary;
  if (!tint::fuzzers::spvtools_fuzzer::util::ReadBinary(
          *original_binary_path, &original_binary)) {
    std::cout << "Can't read original binary from '" << *original_binary_path
              << "'" << std::endl;
    return 0;
  }

  auto* seed = params.seed.Get();
  if (!seed) {
    std::cout << "Seed is not specified" << std::endl;
    return 0;
  }

  std::unique_ptr<tint::fuzzers::spvtools_fuzzer::Mutator> mutator;
  switch (params.mutator_type) {
    case tint::fuzzers::spvtools_fuzzer::MutatorType::kFuzz:
      mutator = std::make_unique<tint::fuzzers::spvtools_fuzzer::SpirvFuzzMutator>(
          params.target_env, std::move(original_binary), *seed, params.donors,
          params.enable_all_passes, params.repeated_pass_strategy,
          params.validate_after_each_pass, params.transformation_batch_size);
      break;
    case tint::fuzzers::spvtools_fuzzer::MutatorType::kReduce:
      mutator = std::make_unique<tint::fuzzers::spvtools_fuzzer::SpirvReduceMutator>(
          params.target_env, std::move(original_binary), *seed,
          params.reductions_batch_size, params.enable_all_reductions,
          params.validate_after_each_reduction);
      break;
    default:
      std::cout << "Only 'fuzz' and 'reduce' mutators are supported"
                << std::endl;
      return 0;
  }

  bool stop = false;
  while (!stop) {
    auto result = mutator->Mutate();
    if (result.GetStatus() ==
        tint::fuzzers::spvtools_fuzzer::Mutator::Status::kLimitReached) {
      std::cout << "No error detected" << std::endl;
      break;
    }

    stop = result.GetStatus() ==
           tint::fuzzers::spvtools_fuzzer::Mutator::Status::kInvalid;
  }
}
