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

#include "src/reader/spirv/binding_slot.h"
#include "gmock/gmock.h"
#include "src/reader/spirv/parser_impl_test_helper.h"

namespace tint {
namespace reader {
namespace spirv {
namespace {

using ::testing::Eq;

TEST_F(SpvParserTest, BindingSlot_DefaultConstruction) {
  BindingSlot bs;
  EXPECT_EQ(bs.set, 0u);
  EXPECT_EQ(bs.binding, 0u);
}

TEST_F(SpvParserTest, BindingSlot_ExplicitConstruction) {
  BindingSlot bs(12, 13);
  EXPECT_EQ(bs.set, 12u);
  EXPECT_EQ(bs.binding, 13u);
}

TEST_F(SpvParserTest, BindingSlot_Equality) {
  BindingSlot bs0;
  BindingSlot bs1(12, 13);
  BindingSlot bs2(12, 13);
  EXPECT_FALSE(bs0 == bs2);
  EXPECT_TRUE(bs1 == bs2);
}

TEST_F(SpvParserTest, BindingSlot_Inequality) {
  BindingSlot bs0;
  BindingSlot bs1(12, 13);
  BindingSlot bs2(12, 13);
  EXPECT_TRUE(bs0 != bs2);
  EXPECT_FALSE(bs1 != bs2);
}

TEST_F(SpvParserTest, BindingSlot_LessThan_FirstComponent) {
  BindingSlot bs0(10, 10);
  BindingSlot bs1(20, 10);
  BindingSlot bs2(30, 10);

  EXPECT_FALSE(bs0 < bs0);
  EXPECT_TRUE(bs0 < bs1);
  EXPECT_TRUE(bs0 < bs2);

  EXPECT_FALSE(bs1 < bs0);
  EXPECT_FALSE(bs1 < bs1);
  EXPECT_TRUE(bs1 < bs2);

  EXPECT_FALSE(bs2 < bs0);
  EXPECT_FALSE(bs2 < bs1);
  EXPECT_FALSE(bs2 < bs2);
}

TEST_F(SpvParserTest, BindingSlot_LessThan_SecondComponent) {
  BindingSlot bs0(12, 10);
  BindingSlot bs1(12, 12);
  BindingSlot bs2(12, 14);

  EXPECT_FALSE(bs0 < bs0);
  EXPECT_TRUE(bs0 < bs1);
  EXPECT_TRUE(bs0 < bs2);

  EXPECT_FALSE(bs1 < bs0);
  EXPECT_FALSE(bs1 < bs1);
  EXPECT_TRUE(bs1 < bs2);

  EXPECT_FALSE(bs2 < bs0);
  EXPECT_FALSE(bs2 < bs1);
  EXPECT_FALSE(bs2 < bs2);
}

TEST_F(SpvParserTest, BindingSlot_LessThan_FirstComponentPriority) {
  BindingSlot bs0(10, 20);
  BindingSlot bs1(20, 10);

  EXPECT_TRUE(bs0 < bs1);
  EXPECT_FALSE(bs1 < bs0);
}

TEST_F(SpvParserTest, BindingSlot_Output) {
  std::ostringstream ss;
  ss << BindingSlot(10, 20);
  EXPECT_THAT(ss.str(), Eq("BindingSlot(10,20)"));
}

}  // namespace
}  // namespace spirv
}  // namespace reader
}  // namespace tint
