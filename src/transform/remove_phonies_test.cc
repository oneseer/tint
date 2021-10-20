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

#include "src/transform/remove_phonies.h"

#include <memory>
#include <utility>
#include <vector>

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using RemovePhoniesTest = TransformTest;

TEST_F(RemovePhoniesTest, EmptyModule) {
  auto* src = "";
  auto* expect = "";

  auto got = Run<RemovePhonies>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(RemovePhoniesTest, Basic) {
  auto* src = R"(
[[group(0), binding(0)]] var t : texture_2d<f32>;

fn f() {
  var v : i32;
  _ = &v;
  _ = 1;
  _ = 1 + 2;
  _ = t;
}
)";

  auto* expect = R"(
[[group(0), binding(0)]] var t : texture_2d<f32>;

fn f() {
  var v : i32;
}
)";

  auto got = Run<RemovePhonies>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(RemovePhoniesTest, SimpleCall) {
  auto* src = R"(
fn add(a : i32, b : i32) -> i32 {
  return (a + b);
}

fn f() {
  _ = add(1, 2);
}
)";

  auto* expect = R"(
fn add(a : i32, b : i32) -> i32 {
  return (a + b);
}

fn f() {
  add(1, 2);
}
)";

  auto got = Run<RemovePhonies>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(RemovePhoniesTest, NestedCalls) {
  auto* src = R"(
fn add(a : i32, b : i32) -> i32 {
  return (a + b);
}

fn f() {
  _ = add(2, add(3, 4));
}
)";

  auto* expect = R"(
fn add(a : i32, b : i32) -> i32 {
  return (a + b);
}

fn f() {
  add(2, add(3, 4));
}
)";

  auto got = Run<RemovePhonies>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(RemovePhoniesTest, ComplexExpr) {
  auto* src = R"(
fn add(a : i32, b : i32) -> i32 {
  return (a + b);
}

fn f() {
  _ = (1 + add(2 + add(3, 4), 5)) * add(6, 7);
}
)";

  auto* expect = R"(
fn add(a : i32, b : i32) -> i32 {
  return (a + b);
}

fn f() {
  add((2 + add(3, 4)), 5);
  add(6, 7);
}
)";

  auto got = Run<RemovePhonies>(src);

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
