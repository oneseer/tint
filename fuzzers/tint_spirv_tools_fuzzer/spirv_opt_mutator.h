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

#ifndef FUZZERS_TINT_SPIRV_TOOLS_FUZZER_SPIRV_OPT_MUTATOR_H_
#define FUZZERS_TINT_SPIRV_TOOLS_FUZZER_SPIRV_OPT_MUTATOR_H_

#include <vector>
#include <sstream>

#include "fuzzers/tint_spirv_tools_fuzzer/mutator.h"
#include "spirv-tools/libspirv.h"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {

class SpirvOptMutator : public Mutator {
 public:
  SpirvOptMutator(spv_target_env target_env, std::vector<uint32_t> binary,
                  bool validate_after_each_opt);

  Result Mutate() override;
  std::vector<uint32_t> GetBinary() const override;
  void LogErrors(const std::string& path, uint32_t count) const override;
  std::string GetErrors() const override;

 private:
  bool already_executed_;
  const spv_target_env target_env_;
  const std::vector<uint32_t> binary_;
  std::vector<uint32_t> optimized_binary_;
  const bool validate_after_each_opt_;
  std::stringstream errors_;
};

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_SPIRV_TOOLS_FUZZER_SPIRV_OPT_MUTATOR_H_
