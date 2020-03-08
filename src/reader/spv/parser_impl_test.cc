// Copyright 2020 The Tint Authors.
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

#include "src/reader/spv/parser_impl.h"

#include <stdint.h>

#include <vector>

#include "gmock/gmock.h"
#include "src/reader/spv/spirv_tools_helpers_test.h"

namespace tint {
namespace reader {
namespace spv {

namespace {

using ::testing::HasSubstr;

using SpvParserImplTest = testing::Test;

TEST_F(SpvParserImplTest, Uint8VecEmpty) {
  std::vector<uint8_t> data;
  ParserImpl p{data};
  EXPECT_FALSE(p.Parse());
  // TODO(dneto): What message?
}

TEST_F(SpvParserImplTest, Uint32VecEmpty) {
  std::vector<uint32_t> data;
  ParserImpl p{data};
  EXPECT_FALSE(p.Parse());
  // TODO(dneto): What message?
}

TEST_F(SpvParserImplTest, Uint8VecNotMultipleOf4) {
  // SPIR-V is a sequence of 32-bit words.  This must fail.
  // Let's use the 4 bytes of the SPIR-V magic word, followed
  // by one valid subsequent byte.
  std::vector<uint8_t> data{0x03, 0x02, 0x23, 0x07, 0x0};
  ParserImpl p{data};
  EXPECT_FALSE(p.Parse());
  // TODO(dneto): What message?
}

TEST_F(SpvParserImplTest, InvalidModuleFails) {
  auto invalid_spv = test::Assemble("%ty = OpTypeInt 3 0");
  ParserImpl p{invalid_spv};
  EXPECT_FALSE(p.Parse());
  EXPECT_THAT(
      p.error(),
      HasSubstr("TypeInt cannot appear before the memory model instruction"));
  EXPECT_THAT(p.error(), HasSubstr("OpTypeInt 3 0"));
}

// TODO(dneto): uint8 vec, valid SPIR-V except not multiple of 4 bytes
// TODO(dneto): uint8 vec, valid SPIR-V
// TODO(dneto): uint8 vec, invalid SPIR-V

// TODO(dneto): uint32 vec, valid SPIR-V

}  // namespace

}  // namespace spv
}  // namespace reader
}  // namespace tint
