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

#include <string>

#include "gtest/gtest.h"

#include "fuzzers/tint_regex_fuzzer/wgsl_mutator.h"

namespace tint {
namespace fuzzers {
namespace regex_fuzzer {
namespace {

TEST(SwapRegionsTest, SwapIntervalsNonConsecutive) {

  std::string R1 = "|region1|", R2 = "; region2;", R3 = "---------region3---------";
  std:: string all_regions = R1 + R2 + R3;
  
  // this call should swap R1 with R3.
  SwapIntervals(0, R1.length()-1, R1.length()+R2.length(), all_regions.length()-1, &all_regions);

  ASSERT_EQ(all_regions, R3+R2+R1);
}

TEST(SwapRegionsTest, SwapIntervalsConsecutive) {

  std::string R1 = "|region1|", R2 = "; region2;", R3 = "++++region3++++",R4 = "---------region4---------";
  std:: string all_regions = R1 + R2 + R3 + R4;
  
  // this call should swap R2 with R3.
  SwapIntervals(R1.length(), R1.length() + R2.length()-1, R1.length()+R2.length(), 
                R1.length() + R2.length() + R3.length()-1, &all_regions);

  ASSERT_EQ(all_regions, R1+R3+R2+R4);
}

}  // namespace
}  // namespace regex_fuzzer
}  // namespace fuzzers
}  // namespace tint
