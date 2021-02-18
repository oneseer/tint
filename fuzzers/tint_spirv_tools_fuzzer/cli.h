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

#ifndef FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CLI_H_
#define FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CLI_H_

#include "fuzzers/tint_common_fuzzer.h"

#include "source/fuzz/fuzzer.h"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {

const auto kDefaultTargetEnv = SPV_ENV_VULKAN_1_1;

enum class MutatorType {
  kNone = 0,
  kFuzz = 1 << 0,
  kReduce = 1 << 1,
  kOpt = 1 << 2,
  kAll = kFuzz | kReduce | kOpt
};

inline MutatorType operator|(MutatorType a, MutatorType b) {
  return static_cast<MutatorType>(static_cast<int>(a) | static_cast<int>(b));
}

inline MutatorType operator&(MutatorType a, MutatorType b) {
  return static_cast<MutatorType>(static_cast<int>(a) & static_cast<int>(b));
}

struct FuzzerCliParams {
  spv_target_env target_env = kDefaultTargetEnv;
  uint32_t mutator_cache_size = 20;
  uint32_t transformation_batch_size = 3;
  uint32_t reduction_batch_size = 3;
  uint32_t opt_batch_size = 6;
  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors = {};
  spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy =
      spvtools::fuzz::RepeatedPassStrategy::kSimple;
  bool enable_all_fuzzer_passes = false;
  bool enable_all_reduce_passes = false;
  bool validate_after_each_opt_pass = true;
  bool validate_after_each_fuzzer_pass = true;
  bool validate_after_each_reduce_pass = true;
  MutatorType mutator_type = MutatorType::kAll;
  OutputFormat target_type = OutputFormat::kWGSL;
  std::string error_dir;
};

struct MutatorDebuggerCliParams {
  spv_target_env target_env = kDefaultTargetEnv;
  uint32_t transformation_batch_size = 3;
  uint32_t reduction_batch_size = 3;
  uint32_t opt_batch_size = 6;
  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors = {};
  spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy =
      spvtools::fuzz::RepeatedPassStrategy::kSimple;
  bool enable_all_fuzzer_passes = false;
  bool enable_all_reduce_passes = false;
  bool validate_after_each_opt_pass = true;
  bool validate_after_each_fuzzer_pass = true;
  bool validate_after_each_reduce_pass = true;
  MutatorType mutator_type = MutatorType::kNone;
  uint32_t seed = 0;
  std::vector<uint32_t> original_binary;
};

FuzzerCliParams ParseFuzzerCliParams(int argc, const char* const* argv);

MutatorDebuggerCliParams ParseMutatorDebuggerCliParams(int argc,
                                                       const char* const* argv);

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CLI_H_
