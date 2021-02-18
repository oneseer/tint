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

#include "fuzzers/tint_spirv_tools_fuzzer/util.h"
#include "spirv-tools/optimizer.hpp"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {

SpirvOptMutator::SpirvOptMutator(spv_target_env target_env,
                                 std::vector<uint32_t> binary,
                                 bool validate_after_each_opt)
    : already_executed_(false),
      target_env_(target_env),
      binary_(std::move(binary)),
      optimized_binary_(),
      validate_after_each_opt_(validate_after_each_opt) {}

SpirvOptMutator::Result SpirvOptMutator::Mutate() {
  assert(!already_executed_ && "Can run optimizer only once");
  already_executed_ = true;

  spvtools::Optimizer optimizer(target_env_);
  optimizer.SetMessageConsumer(util::GetBufferMessageConsumer(&errors_));
  optimizer.SetValidateAfterAll(validate_after_each_opt_);

  bool result =
      optimizer.Run(binary_.data(), binary_.size(), &optimized_binary_);

  // Return kLimitReached since we don't apply optimizations incrementally with
  // spirv-opt.
  return {result ? Status::kLimitReached : Status::kInvalid, true};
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
  std::ofstream(prefix + ".opt.log") << message << std::endl;

  // Write the invalid SPIR-V binary.
  util::WriteBinary(prefix + ".opt.invalid.spv", optimized_binary_);

  // Write the original SPIR-V binary.
  util::WriteBinary(prefix + ".opt.original.spv", binary_);
}

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint
