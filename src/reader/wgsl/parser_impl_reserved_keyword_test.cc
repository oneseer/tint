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

#include "src/reader/wgsl/parser_impl_test_helper.h"

namespace tint {
namespace reader {
namespace wgsl {
namespace {

using ParserImplReservedKeywordTest = ParserImplTestWithParam<std::string>;
TEST_P(ParserImplReservedKeywordTest, Function) {
  auto name = GetParam();
  Source::FileContent content("fn " + name + "() {}");
  auto p = parser("fn " + name + "() {}");
  EXPECT_FALSE(p->Parse());
  EXPECT_TRUE(p->has_error());
  EXPECT_EQ(p->error(), "1:4: '" + name + "' is a reserved keyword");
}
INSTANTIATE_TEST_SUITE_P(ParserImplReservedKeywordTest,
                         ParserImplReservedKeywordTest,
                         testing::Values("asm",
                                         "bf16",
                                         "const",
                                         "do",
                                         "enum",
                                         "f16",
                                         "f64",
                                         "handle",
                                         "i8",
                                         "i16",
                                         "i64",
                                         "mat",
                                         "premerge",
                                         "regardless",
                                         "typedef",
                                         "u8",
                                         "u16",
                                         "u64",
                                         "unless",
                                         "using",
                                         "vec",
                                         "void",
                                         "while"));

}  // namespace
}  // namespace wgsl
}  // namespace reader
}  // namespace tint
