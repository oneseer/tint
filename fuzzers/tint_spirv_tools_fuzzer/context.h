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

#ifndef FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CONTEXT_H_
#define FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CONTEXT_H_

#include <vector>
#include <memory>

#include "fuzzers/tint_spirv_tools_fuzzer/mutator.h"
#include "fuzzers/tint_spirv_tools_fuzzer/mutator_cache.h"

#include "source/fuzz/fuzzer_util.h"
#include "source/fuzz/fuzzer.h"

namespace tint {
namespace fuzzers {

class Context {
 public:
  MutatorCache* GetMutatorCache() { return mutator_cache_.get(); }

  uint32_t GetTransformationBatchSize() const {
    return transformation_batch_size_;
  }

  uint32_t GetReductionsBatchSize() const {
    return reductions_batch_size_;
  }

  const std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier>& GetDonors()
  const {
    return donors_;
  }

  spvtools::fuzz::RepeatedPassStrategy GetRepeatedPassStrategy() const {
    return repeated_pass_strategy_;
  }

  bool IsEnableAllPasses() const { return enable_all_passes_; }

  bool IsEnableAllReductions() const { return enable_all_reductions_; }

  bool IsValidateAfterEachPass() const { return validate_after_each_pass_; }

  bool IsValidateAfterEachReduction() const {
    return validate_after_each_reduction_;
  }

  void Initialize(
      size_t fuzzer_cache_size,
      uint32_t transformation_batch_size, uint32_t reductions_batch_size,
      std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors,
      spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy,
      bool enable_all_passes, bool enable_all_reductions,
      bool validate_after_each_pass, bool validate_after_each_reduction);

  static Context* Get();

  void LogSpvError(const std::string& message,
                   const uint8_t* data,
                   size_t size);

  void LogWgslError(const std::string& message,
                    const uint8_t* data,
                    size_t size,
                    const std::string& wgsl);

  void LogMutatorError(const Mutator& mutator);

 private:
  Context();

  static void LogError(uint32_t index,
                       const std::string& type,
                       const std::string& message,
                       const std::string& path,
                       const uint8_t* data,
                       size_t size,
                       const std::string* wgsl);

  static constexpr const char* kMutatorErrorDir = "errors/mutator/";

  static constexpr const char* kSpvErrorDir = "errors/spv/";
  static constexpr const char* kSpvErrorType = "SPV -> WGSL";

  static constexpr const char* kWgslErrorDir = "errors/wgsl/";
  static constexpr const char* kWgslErrorType = "WGSL -> WGSL";

  // These fields are used during the logging to count the number of bugs found
  // in the components of the fuzzer.

  // Equal to the number of bugs found in the mutator.
  uint32_t mutator_count_;

  // Equal to the number of bugs found during the SPV-WGSL conversion.
  uint32_t spv_count_;

  // Equal to the number of bugs found during the WGSL-WGSL conversion.
  uint32_t wgsl_count_;

  // Caches fuzzers to enable incremental fuzzing.
  std::unique_ptr<MutatorCache> mutator_cache_;

  // Number of transformations to apply in a single call to Fuzzer::Run.
  uint32_t transformation_batch_size_;

  // Number of reductions to apply in a single call to
  // SpirvReduceMutator::Mutate.
  uint32_t reductions_batch_size_;

  // Donor shaders used during fuzzing.
  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors_;

  // Recommendation strategy used during fuzzing.
  spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy_;

  // If true - don't try to apply fuzzer passes at random.
  bool enable_all_passes_;

  // If true - don't try to apply reductions at random.
  bool enable_all_reductions_;

  // Whether the IR context should be validated after each fuzzer pass.
  bool validate_after_each_pass_;

  // Whether the IR context should be validated after each spirv-reduce
  // reduction.
  bool validate_after_each_reduction_;
};

}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_SPIRV_TOOLS_FUZZER_CONTEXT_H_
