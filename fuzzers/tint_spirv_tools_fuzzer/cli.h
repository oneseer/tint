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

#ifndef FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CLI_H_
#define FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CLI_H_

#include "source/fuzz/fuzzer.h"

namespace tint {
namespace fuzzers {

enum class MutatorType {
  kAll,
  kFuzz,
  kReduce
};

struct CliParams {
  /// Maximum size of the mutator cache.
  uint32_t mutator_cache_size = 20;

  /// SPIR-V target environment.
  spv_target_env target_env = SPV_ENV_VULKAN_1_1;

  /// Number of transformations to apply in a single call to
  /// `SpirvFuzzMutator::Mutate`.
  uint32_t transformation_batch_size = 3;

  /// Number of reductions to apply in a single call to
  /// `SpirvReduceMutator::Mutate`.
  uint32_t reductions_batch_size = 3;

  /// Donor shaders used in `SpirvFuzzMutator`.
  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors = {};

  /// Recommendation strategy used during fuzzing.
  spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy =
      spvtools::fuzz::RepeatedPassStrategy::kSimple;

  /// If true - don't try to apply fuzzer passes at random.
  bool enable_all_passes = false;

  /// If true - don't try to apply reductions at random.
  bool enable_all_reductions = false;

  /// Whether the IR context should be validated after each fuzzer pass.
  bool validate_after_each_pass = true;

  /// Whether the IR context should be validated after each spirv-reduce
  /// reduction.
  bool validate_after_each_reduction = true;

  /// Type of the mutator to use.
  MutatorType mutator_type = MutatorType::kAll;
};

CliParams ParseCliParams(int argc, const char* const* argv);

}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CLI_H_
