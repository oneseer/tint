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

#include "fuzzers/tint_spirv_tools_fuzzer/spirv_opt_mutator.h"

#include <fstream>
#include <iostream>
#include <unordered_set>

#include "fuzzers/tint_spirv_tools_fuzzer/util.h"
#include "spirv-tools/optimizer.hpp"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {

SpirvOptMutator::SpirvOptMutator(spv_target_env target_env,
                                 uint32_t seed,
                                 std::vector<uint32_t> binary,
                                 bool validate_after_each_opt,
                                 bool enable_all_passes)
    : num_executions_(0),
      is_valid_(true),
      target_env_(target_env),
      original_binary_(std::move(binary)),
      seed_(seed),
      opt_passes_({
          "--combine-access-chains",
          "--loop-unroll",
          "--merge-blocks",
          "--cfg-cleanup",
          "--eliminate-dead-functions",
          "--merge-return",
          "--wrap-opkill",
          "--eliminate-dead-code-aggressive",
          "--if-conversion",
          "--eliminate-local-single-store",
          "--eliminate-local-single-block",
          "--eliminate-dead-branches",
          "--scalar-replacement=0",
          "--eliminate-dead-inserts",
          "--eliminate-dead-members",
          "--simplify-instructions",
          "--private-to-local",
          "--ssa-rewrite",
          "--ccp",
          "--reduce-load-size",
          "--vector-dce",
          "--scalar-replacement=100",
          "--inline-entry-points-exhaustive",
          "--redundancy-elimination",
          "--convert-local-access-chains",
          "--copy-propagate-arrays",
          "--fix-storage-class"
      }),
      optimized_binary_(),
      validate_after_each_opt_(validate_after_each_opt),
      enable_all_passes_(enable_all_passes),
      rng_(seed) {
  assert(spvtools::SpirvTools(target_env).Validate(original_binary_) &&
         "Initial binary is invalid");
  assert(!opt_passes_.empty() && "Must be at least one pass");
}

SpirvOptMutator::Result SpirvOptMutator::Mutate() {
  assert(is_valid_ && "The optimizer is not longer valid");

  const uint32_t kMaxNumExecutions = 20;
  const uint32_t kMaxNumStuck = 10;
  const uint32_t kMaxNumPasses = 7;

  if (num_executions_ == kMaxNumExecutions) {
    return {Status::kLimitReached, false};
  }

  num_executions_++;

  auto select_random_passes = [this] {
    std::vector<std::string> passes;
    while (passes.size() < kMaxNumPasses) {
      auto idx = std::uniform_int_distribution<size_t>(
          0, opt_passes_.size() - 1)(rng_);
      passes.push_back(opt_passes_.at(idx));
    }
    return passes;
  };

  for (uint32_t num_stuck = 0;
       optimized_binary_.empty() && num_stuck < kMaxNumStuck; num_stuck++) {
    const auto& passes =
        enable_all_passes_ ? opt_passes_ : select_random_passes();
    spvtools::Optimizer optimizer(target_env_);
    optimizer.SetMessageConsumer(util::GetBufferMessageConsumer(&errors_));
    optimizer.SetValidateAfterAll(validate_after_each_opt_);
    optimizer.RegisterPassesFromFlags(passes);

    auto binary = num_executions_ == 1 ? original_binary_ : optimized_binary_;
    optimized_binary_.clear();

    if (!optimizer.Run(binary.data(), binary.size(), &optimized_binary_)) {
      is_valid_ = false;
      return {Status::kInvalid, true};
    }

    if (enable_all_passes_) {
      break;
    }
  }

  return {optimized_binary_.empty() ? Status::kStuck : Status::kComplete,
          !optimized_binary_.empty()};
}

std::vector<uint32_t> SpirvOptMutator::GetBinary() const {
  return optimized_binary_;
}

std::string SpirvOptMutator::GetErrors() const {
  return errors_.str();
}

void SpirvOptMutator::LogErrors(const std::string& path, uint32_t count) const {
  auto message = GetErrors();
  std::cout << count << " | SpirvOptMutator: " << message << std::endl;

  auto prefix = path + std::to_string(count);

  // Write errors to file.
  std::ofstream(prefix + ".opt.log") << "seed: " << seed_ << std::endl
                                     << message << std::endl;

  // Write the invalid SPIR-V binary.
  util::WriteBinary(prefix + ".opt.invalid.spv", optimized_binary_);

  // Write the original SPIR-V binary.
  util::WriteBinary(prefix + ".opt.original.spv", original_binary_);
}

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint
