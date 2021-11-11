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

#include "src/utils/vectors_equal.h"

#include "gtest/gtest.h"

namespace tint {
namespace utils {
namespace {

TEST(VectorsEqualTest, Empty) {
  std::vector<int> empty{};
  EXPECT_TRUE(VectorsEqual(empty, empty));
}

TEST(VectorsEqualTest, Single) {
  std::vector<int> empty{};
  std::vector<int> single{10};
  EXPECT_FALSE(VectorsEqual(empty, single));
  EXPECT_FALSE(VectorsEqual(single, empty));
}

TEST(VectorsEqualTest, SameSingle) {
  std::vector<int> single{10};
  EXPECT_TRUE(VectorsEqual(single, single));
}

TEST(VectorsEqualTest, DifferentSingle) {
  std::vector<int> single_a{10};
  std::vector<int> single_b{20};
  EXPECT_FALSE(VectorsEqual(single_a, single_b));
  EXPECT_FALSE(VectorsEqual(single_b, single_a));
}

TEST(VectorsEqualTest, SingleVsMany) {
  std::vector<int> single{10};
  std::vector<int> many{10, 20, 30};
  EXPECT_FALSE(VectorsEqual(single, many));
  EXPECT_FALSE(VectorsEqual(many, single));
}

TEST(VectorsEqualTest, SameMany) {
  std::vector<int> many{10, 20, 30};
  EXPECT_TRUE(VectorsEqual(many, many));
}

TEST(VectorsEqualTest, DifferentMany) {
  std::vector<int> many_a{10, 20, 30};
  std::vector<int> many_b{20, 30, 10};
  EXPECT_FALSE(VectorsEqual(many_a, many_b));
  EXPECT_FALSE(VectorsEqual(many_b, many_a));
}

TEST(VectorsEqualTest, DifferentManyLength) {
  std::vector<int> many_a{10, 20, 30};
  std::vector<int> many_b{10, 20};
  EXPECT_FALSE(VectorsEqual(many_a, many_b));
  EXPECT_FALSE(VectorsEqual(many_b, many_a));
}

}  // namespace
}  // namespace utils
}  // namespace tint
