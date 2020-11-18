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

#include "src/ast/case_statement.h"

#include "gtest/gtest.h"
#include "src/reader/wgsl/parser.h"

namespace tint {
namespace ast {
namespace {

TEST(CloneTest, Clone) {
  Context ctx;
  Source::File file("test.wgsl", R"(
const c0 : i32 = 10;
const c1 : bool = true;
var<uniform> g0 : u32 = 20u;
var<out>     g1 : f32 = 123.0;
)");
  reader::wgsl::Parser parser(&ctx, &file);

  ASSERT_TRUE(parser.Parse()) << parser.error();

  auto src = parser.module();
  auto dst = src.Clone();

  EXPECT_EQ(src.to_str(), dst.to_str());
}

}  // namespace
}  // namespace ast
}  // namespace tint
