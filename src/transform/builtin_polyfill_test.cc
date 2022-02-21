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

#include "src/transform/builtin_polyfill.h"

#include <utility>

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using BuiltinPolyfillTest = TransformTest;

TEST_F(BuiltinPolyfillTest, ShouldRunEmptyModule) {
  auto* src = R"()";

  EXPECT_FALSE(ShouldRun<BuiltinPolyfill>(src));
}

TEST_F(BuiltinPolyfillTest, EmptyModule) {
  auto* src = R"()";

  auto* expect = src;

  auto got = Run<BuiltinPolyfill>(src);

  EXPECT_EQ(expect, str(got));
}

////////////////////////////////////////////////////////////////////////////////
// countLeadingZeros
////////////////////////////////////////////////////////////////////////////////
DataMap polyfillCountLeadingZeros() {
  BuiltinPolyfill::Builtins builtins;
  builtins.count_leading_zeros = true;
  DataMap data;
  data.Add<BuiltinPolyfill::Config>(builtins);
  return data;
}

TEST_F(BuiltinPolyfillTest, ShouldRunCountLeadingZeros) {
  auto* src = R"(
fn f() {
  countLeadingZeros(0xf);
}
)";

  EXPECT_FALSE(ShouldRun<BuiltinPolyfill>(src));
  EXPECT_TRUE(ShouldRun<BuiltinPolyfill>(src, polyfillCountLeadingZeros()));
}

TEST_F(BuiltinPolyfillTest, CountLeadingZeros_i32) {
  auto* src = R"(
fn f() {
  let r : i32 = countLeadingZeros(15);
}
)";

  auto* expect = R"(
fn tint_count_leading_zeros(v : i32) -> i32 {
  var x = u32(v);
  var r = select(0u, 16u, (x > 65535u));
  x = (x >> r);
  var q = select(0u, 8u, (x > 255u));
  x = (x >> q);
  r = (r | q);
  q = select(0u, 4u, (x > 15u));
  x = (x >> q);
  r = (r | q);
  q = select(0u, 2u, (x > 3u));
  x = (x >> q);
  r = (r | q);
  r = (x >> 1u);
  return i32(r);
}

fn f() {
  let r : i32 = tint_count_leading_zeros(15);
}
)";

  auto got = Run<BuiltinPolyfill>(src, polyfillCountLeadingZeros());

  EXPECT_EQ(expect, str(got));
}

TEST_F(BuiltinPolyfillTest, CountLeadingZeros_u32) {
  auto* src = R"(
fn f() {
  let r : u32 = countLeadingZeros(15u);
}
)";

  auto* expect = R"(
fn tint_count_leading_zeros(v : u32) -> u32 {
  var x = u32(v);
  var r = select(0u, 16u, (x > 65535u));
  x = (x >> r);
  var q = select(0u, 8u, (x > 255u));
  x = (x >> q);
  r = (r | q);
  q = select(0u, 4u, (x > 15u));
  x = (x >> q);
  r = (r | q);
  q = select(0u, 2u, (x > 3u));
  x = (x >> q);
  r = (r | q);
  r = (x >> 1u);
  return u32(r);
}

fn f() {
  let r : u32 = tint_count_leading_zeros(15u);
}
)";

  auto got = Run<BuiltinPolyfill>(src, polyfillCountLeadingZeros());

  EXPECT_EQ(expect, str(got));
}

TEST_F(BuiltinPolyfillTest, CountLeadingZeros_vec3_i32) {
  auto* src = R"(
fn f() {
  let r : vec3<i32> = countLeadingZeros(vec3<i32>(15));
}
)";

  auto* expect = R"(
fn tint_count_leading_zeros(v : vec3<i32>) -> vec3<i32> {
  var x = vec3<u32>(v);
  var r = select(vec3<u32>(0u), vec3<u32>(16u), (x > vec3<u32>(65535u)));
  x = (x >> r);
  var q = select(vec3<u32>(0u), vec3<u32>(8u), (x > vec3<u32>(255u)));
  x = (x >> q);
  r = (r | q);
  q = select(vec3<u32>(0u), vec3<u32>(4u), (x > vec3<u32>(15u)));
  x = (x >> q);
  r = (r | q);
  q = select(vec3<u32>(0u), vec3<u32>(2u), (x > vec3<u32>(3u)));
  x = (x >> q);
  r = (r | q);
  r = (x >> vec3<u32>(1u));
  return vec3<i32>(r);
}

fn f() {
  let r : vec3<i32> = tint_count_leading_zeros(vec3<i32>(15));
}
)";

  auto got = Run<BuiltinPolyfill>(src, polyfillCountLeadingZeros());

  EXPECT_EQ(expect, str(got));
}

TEST_F(BuiltinPolyfillTest, CountLeadingZeros_vec3_u32) {
  auto* src = R"(
fn f() {
  let r : vec3<u32> = countLeadingZeros(vec3<u32>(15u));
}
)";

  auto* expect = R"(
fn tint_count_leading_zeros(v : vec3<u32>) -> vec3<u32> {
  var x = vec3<u32>(v);
  var r = select(vec3<u32>(0u), vec3<u32>(16u), (x > vec3<u32>(65535u)));
  x = (x >> r);
  var q = select(vec3<u32>(0u), vec3<u32>(8u), (x > vec3<u32>(255u)));
  x = (x >> q);
  r = (r | q);
  q = select(vec3<u32>(0u), vec3<u32>(4u), (x > vec3<u32>(15u)));
  x = (x >> q);
  r = (r | q);
  q = select(vec3<u32>(0u), vec3<u32>(2u), (x > vec3<u32>(3u)));
  x = (x >> q);
  r = (r | q);
  r = (x >> vec3<u32>(1u));
  return vec3<u32>(r);
}

fn f() {
  let r : vec3<u32> = tint_count_leading_zeros(vec3<u32>(15u));
}
)";

  auto got = Run<BuiltinPolyfill>(src, polyfillCountLeadingZeros());

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
