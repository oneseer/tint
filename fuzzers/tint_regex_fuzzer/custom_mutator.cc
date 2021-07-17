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

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <random>
#include <vector>
#include "fuzzers/tint_common_fuzzer.h"
#include "fuzzers/tint_regex_fuzzer/wgsl_mutator.h"

namespace tint {
namespace fuzzers {
namespace regex_fuzzer {

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* Data, size_t Size) {
  tint::fuzzers::CommonFuzzer fuzzer(tint::fuzzers::InputFormat::kWGSL,
                                     tint::fuzzers::OutputFormat::kSpv);
  fuzzer.Run(Data, Size);
  return 0;
}

extern "C" size_t LLVMFuzzerCustomMutator(uint8_t* Data,
                                          size_t Size,
                                          size_t MaxSize,
                                          unsigned int Seed) {
  if (Size > MaxSize) {
    return 0;
  }

  const std::vector<std::string> delimiters{";;"};
  std::mt19937 generator(Seed);
  std::uniform_int_distribution<int> distribution(
      0, static_cast<int>(delimiters.size() - 1));
  size_t ind = static_cast<size_t>(distribution(generator));

  size_t res = FuzzEnclosedRegions(Data, Size, delimiters[ind], generator);
  return res;
}

}  // namespace regex_fuzzer
}  // namespace fuzzers
}  // namespace tint
