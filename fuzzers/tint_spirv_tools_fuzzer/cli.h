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

// This is not strictly necessary because the class is only used for debugger
// params.
#ifdef TARGET_DEBUGGER
template <typename T>
class RequiredParam {
 public:
  RequiredParam() : value_(), is_set_(false) {}

  operator bool() const { return is_set_; }

  const T& operator*() const {
    assert(is_set_ && "The value is not set");
    return value_;
  }

  const T* operator->() const {
    assert(is_set_ && "The value is not set");
    return &value_;
  }

  const T* Get() const { return is_set_ ? &value_ : nullptr; }

  RequiredParam& operator=(T value) {
    is_set_ = true;
    value_ = std::move(value);
    return *this;
  }

 private:
  T value_;
  bool is_set_;
};
#endif

/// This struct contains all the CLI parameters required by the fuzzer. Each
/// field corresponds to a single parameter and the name of the field is equal
/// to the name of the parameter (minus the `--` prefix). Thus, for example, to
/// specify a value for `mutator_cache_size` you need to pass the following in
/// the CLI: `--mutator_cache_size=<some value>`. Struct fields with specified
/// values represent optional parameters (e.g. `mutator_cache_size`). There are
/// also required parameters that don't have a default value
/// (e.g. `original_binary_path`). Currently, the existence of such parameters
/// in the CLI is not enforced and the `RequiredParam` is used instead.
struct CliParams {
#ifdef TARGET_FUZZER
  /// Maximum size of the mutator cache.
  uint32_t mutator_cache_size = 20;
#endif

  /// SPIR-V target environment.
  spv_target_env target_env = kDefaultTargetEnv;

  /// Number of transformations to apply in a single call to
  /// `SpirvFuzzMutator::Mutate`.
  uint32_t transformation_batch_size = 3;

  /// Number of reductions to apply in a single call to
  /// `SpirvReduceMutator::Mutate`.
  uint32_t reduction_batch_size = 3;

  /// The number of optimization passes that will be applied during a single
  /// call to the `Mutate` method.
  uint32_t opt_batch_size = 6;

  /// Donor shaders used in `SpirvFuzzMutator`.
  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors = {};

  /// Recommendation strategy used during fuzzing.
  spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy =
      spvtools::fuzz::RepeatedPassStrategy::kSimple;

  /// If true - don't try to apply fuzzer passes at random.
  bool enable_all_fuzzer_passes = false;

  /// If true - don't try to apply reductions at random.
  bool enable_all_reduce_passes = false;

  /// Whether we need to validate before each optimization pass.
  bool validate_after_each_opt_pass = true;

  /// Whether the IR context should be validated after each fuzzer pass.
  bool validate_after_each_fuzzer_pass = true;

  /// Whether the IR context should be validated after each spirv-reduce
  /// reduction.
  bool validate_after_each_reduce_pass = true;

  /// Type of the mutator to use. Must be one of `opt`, `reduce`, `fuzz` or a
  /// combination of those values separated by commas (e.g. `fuzz,opt,reduce`).
  /// If a combination is provided, then a single mutator will be randomly
  /// selected for each mutated binary.
  MutatorType mutator_type = MutatorType::kAll;

  /// The type of the Tint backend to test. Must be one of `wgsl`, `spv`, `hlsl`
  /// or `msl`. The fuzzer will convert the mutated SPIR-V binary into the WGSL
  /// first and then will use WGSL to convert to the specified target.
  OutputFormat target_type = OutputFormat::kWGSL;

  /// This directory will be used to output invalid binaries and error messages.
  /// By default, no directory is specified. Thus, all error messages will be
  /// printed to the console and all invalid binaries will be ignored. This
  /// directory must include the following subdirectories:
  /// - mutator/ - will be used to output errors, produced by the mutators.
  /// - spv/ - will be used to output errors, produced during the conversion
  ///   from the SPIR-V to WGSL.
  /// - wgsl/ - will be used to output errors, produced during the conversion
  ///   from the WGSL to `target_type`.
  std::string error_dir;

#ifdef TARGET_DEBUGGER
  /// Seed for the random number generator. This is only used by the debugger.
  /// Use -seed for fuzzer instead.
  RequiredParam<uint32_t> seed;

  /// Path the original SPIR-V binary.
  RequiredParam<std::string> original_binary_path;
#endif
};

CliParams ParseCliParams(int argc, const char* const* argv);

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CLI_H_
