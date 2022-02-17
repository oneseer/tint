// Copyright 2022 The Tint Authors.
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

#include "src/text/utf8.h"

#include "gtest/gtest.h"

namespace tint::text {
namespace {

TEST(UTF8, ICU_Normalize) {
  auto icu = UTF8::CreateICU();
  for (std::string string : {
           "",
           "hello world",
           "123",
       }) {
    std::string normalized;
    EXPECT_TRUE(icu->Normalize(string, normalized))
        << "string: '" << string << "'";
    EXPECT_EQ(string, normalized);
  }
}

TEST(UTF8, ICU_Measure) {
  auto icu = UTF8::CreateICU();
  struct TestCase {
    std::string string;
    size_t expected;
  };
  for (auto test : {
           TestCase{"", 0},
           TestCase{"hello world", 11},
           TestCase{"123", 3},
       }) {
    size_t count = 0;
    EXPECT_TRUE(icu->Measure(test.string, count))
        << "string: '" << test.string << "'";
    EXPECT_EQ(test.expected, count);
  }
}

}  // namespace
}  // namespace tint::text
