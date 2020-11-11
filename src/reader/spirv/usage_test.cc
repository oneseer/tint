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

#include <sstream>

#include "gmock/gmock.h"
#include "src/reader/spirv/parser_impl_test_helper.h"
#include "src/reader/spirv/usage.h"

namespace tint {
namespace reader {
namespace spirv {
namespace {

using ::testing::Eq;

TEST_F(SpvParserTest, TextureUsage_Creation) {
  TextureUsage u;
  EXPECT_TRUE(u.IsTexture());
  EXPECT_FALSE(u.IsSampler());
  EXPECT_TRUE(u.IsValid());
  EXPECT_FALSE(u.IsComplete());
  EXPECT_EQ(&u, u.AsTexture());
  EXPECT_EQ(nullptr, u.AsSampler());

  const TextureUsage cu;
  EXPECT_EQ(&cu, cu.AsTexture());
  EXPECT_EQ(nullptr, cu.AsSampler());

  EXPECT_NE(cu.AsTexture(), u.AsTexture());
}

TEST_F(SpvParserTest, TextureUsage_Output) {
  std::ostringstream ss;
  TextureUsage u;
  ss << u;
  EXPECT_THAT(ss.str(), Eq("TextureUsage( )"));
}

TEST_F(SpvParserTest, SamplerUsage_Creation) {
  SamplerUsage u;
  EXPECT_FALSE(u.IsTexture());
  EXPECT_TRUE(u.IsSampler());
  EXPECT_TRUE(u.IsValid());
  EXPECT_TRUE(u.IsComplete());
  EXPECT_EQ(&u, u.AsSampler());
  EXPECT_EQ(nullptr, u.AsTexture());

  const SamplerUsage cu;
  EXPECT_EQ(&cu, cu.AsSampler());
  EXPECT_EQ(nullptr, cu.AsTexture());

  EXPECT_NE(cu.AsSampler(), u.AsSampler());
}

TEST_F(SpvParserTest, SamplerUsage_Output) {
  std::ostringstream ss;
  SamplerUsage u;
  ss << u;
  EXPECT_THAT(ss.str(), Eq("SamplerUsage( )"));
}

}  // namespace
}  // namespace spirv
}  // namespace reader
}  // namespace tint
