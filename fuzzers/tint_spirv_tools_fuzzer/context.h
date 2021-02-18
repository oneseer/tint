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

#ifndef FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CONTEXT_H_
#define FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CONTEXT_H_

#include <memory>
#include <vector>

#include "fuzzers/tint_spirv_tools_fuzzer/cli.h"
#include "fuzzers/tint_spirv_tools_fuzzer/mutator_cache.h"

#include "source/fuzz/fuzzer.h"
#include "source/fuzz/fuzzer_util.h"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {

/// A singleton object of this class stores the CLI arguments and the cache of
/// the mutators.
class Context {
 public:
  /// @return the cache of mutators for this fuzzing session.
  MutatorCache* GetMutatorCache() { return mutator_cache_.get(); }

  /// @return the maximum number of transformations that can be applied during
  /// a single mutation (note that it's not a hard limit - see the comments on
  /// the `SpirvFuzzMutator` for more info).
  uint32_t GetTransformationBatchSize() const {
    return cli_params_.transformation_batch_size;
  }

  /// @return the maximum number of reductions that can be applied during a
  /// single mutation.
  uint32_t GetReductionsBatchSize() const {
    return cli_params_.reduction_batch_size;
  }

  /// @return the number of optimization passes to apply at once.
  uint32_t GetOptBatchSize() const { return cli_params_.opt_batch_size; }

  /// @return the vector of donor suppliers for the `SpirvFuzzMutator`.
  const std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier>& GetDonors()
      const {
    return cli_params_.donors;
  }

  /// @return the repeated pass strategy for the `SpirvFuzzMutator`. See the
  /// docs for the spirv-fuzz tool for more info.
  spvtools::fuzz::RepeatedPassStrategy GetRepeatedPassStrategy() const {
    return cli_params_.repeated_pass_strategy;
  }

  /// @return the type of the mutator that will be executed. Check the
  /// `MutatorType` docs for more info.
  MutatorType GetMutatorType() const { return cli_params_.mutator_type; }

  /// @return the type of the backend to fuzz.
  OutputFormat GetTargetType() const { return cli_params_.target_type; }

  /// @return the target environment for the SPIR-V binaries.
  spv_target_env GetTargetEnv() const { return cli_params_.target_env; }

  /// @return `true` if we want to enable all fuzzer passes (i.e. all fuzzer
  /// passes will be considered when applying a transformation and not just a
  /// probabilistically selected subset of them).
  bool IsEnableAllFuzzerPasses() const {
    return cli_params_.enable_all_fuzzer_passes;
  }

  /// @return `true` if we want to use all reduction passes (i.e. not just a
  /// probabilistically selected subset of them).
  bool IsEnableAllReducePasses() const {
    return cli_params_.enable_all_reduce_passes;
  }

  /// @return `true` if we want to validate SPIR-V binary after each fuzzer
  /// pass.
  bool IsValidateAfterEachFuzzerPass() const {
    return cli_params_.validate_after_each_fuzzer_pass;
  }

  /// @return `true` if we want to validate SPIR-V binary after each reduction
  /// pass.
  bool IsValidateAfterEachReducePass() const {
    return cli_params_.validate_after_each_reduce_pass;
  }

  /// @return `true` if we want to validate SPIR-V binary after each
  /// optimization pass.
  bool IsValidateAfterEachOptPass() const {
    return cli_params_.validate_after_each_opt_pass;
  }

  /// @return the path to the directory where the invalid shaders and errors
  /// will be output to.
  const std::string& GetErrorDir() const { return cli_params_.error_dir; }

  void Initialize(CliParams cli_params);

  static Context* Get();

 private:
  Context();

  std::unique_ptr<MutatorCache> mutator_cache_;
  CliParams cli_params_;
};

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CONTEXT_H_
