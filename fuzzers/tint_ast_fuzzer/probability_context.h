// Copyright 2021 Vasyl Teliman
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

#ifndef FUZZERS_TINT_AST_FUZZER_PROBABILITY_CONTEXT_H_
#define FUZZERS_TINT_AST_FUZZER_PROBABILITY_CONTEXT_H_

#include "fuzzers/tint_ast_fuzzer/random_number_generator.h"

#include <vector>

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

class ProbabilityContext {
 public:
  explicit ProbabilityContext(RandomNumberGenerator* rng);

  RandomNumberGenerator* GetRng();

  template <typename T>
  size_t GetRandomIndex(const std::vector<T>& arr) {
    return static_cast<size_t>(rng_->RandomUint64(arr.size()));
  }

  uint32_t GetChanceOfReplacingIdentifiers() const {
    return chance_of_replacing_identifiers_;
  }

 private:
  uint32_t RandomFromRange(std::pair<uint32_t, uint32_t> range);

  RandomNumberGenerator* rng_;

  uint32_t chance_of_replacing_identifiers_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_PROBABILITY_CONTEXT_H_
