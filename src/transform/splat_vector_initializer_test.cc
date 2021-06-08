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

#include "src/transform/splat_vector_initializer.h"

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using SplatVectorInitializerTest = TransformTest;

TEST_F(SplatVectorInitializerTest, Basic) {
  auto* src = R"(
[[stage(compute)]]
fn main() {
  var a : vec2<f32> = vec2<f32>(1.0);
  var b : vec3<i32> = vec3<i32>(1);
  var c : vec4<u32> = vec4<u32>(1u);
}
)";

  auto* expect = R"(
[[stage(compute)]]
fn main() {
  let tint_symbol : f32 = 1.0;
  var a : vec2<f32> = vec2<f32>(tint_symbol, tint_symbol);
  let tint_symbol_2 : i32 = 1;
  var b : vec3<i32> = vec3<i32>(tint_symbol_2, tint_symbol_2, tint_symbol_2);
  let tint_symbol_4 : u32 = 1u;
  var c : vec4<u32> = vec4<u32>(tint_symbol_4, tint_symbol_4, tint_symbol_4, tint_symbol_4);
}
)";

  auto got = Run<SplatVectorInitializer>(src);
  EXPECT_EQ(expect, str(got));
}

TEST_F(SplatVectorInitializerTest, FromExpression) {
  auto* src = R"(
fn foo() -> f32 {
  return 1.0;
}

[[stage(compute)]]
fn main() {
  var a : vec2<f32> = vec2<f32>(1.0);
  var b : vec3<f32> = vec3<f32>(a.x + a.y);
  var c : vec4<f32> = vec4<f32>(a.x + foo());
}
)";

  auto* expect = R"(
fn foo() -> f32 {
  return 1.0;
}

[[stage(compute)]]
fn main() {
  let tint_symbol : f32 = 1.0;
  var a : vec2<f32> = vec2<f32>(tint_symbol, tint_symbol);
  let tint_symbol_2 : f32 = (a.x + a.y);
  var b : vec3<f32> = vec3<f32>(tint_symbol_2, tint_symbol_2, tint_symbol_2);
  let tint_symbol_4 : f32 = (a.x + foo());
  var c : vec4<f32> = vec4<f32>(tint_symbol_4, tint_symbol_4, tint_symbol_4, tint_symbol_4);
}
)";

  auto got = Run<SplatVectorInitializer>(src);
  EXPECT_EQ(expect, str(got));
}

TEST_F(SplatVectorInitializerTest, WithScopes) {
  auto* src = R"(
[[stage(compute)]]
fn main() {
  var a : vec2<f32> = vec2<f32>(1.0);
  if (true) {
    var b : vec3<i32> = vec3<i32>(1);
    if (true) {
      var c : vec4<u32> = vec4<u32>(1u);
    }
  }
}
)";

  auto* expect = R"(
[[stage(compute)]]
fn main() {
  let tint_symbol : f32 = 1.0;
  var a : vec2<f32> = vec2<f32>(tint_symbol, tint_symbol);
  if (true) {
    let tint_symbol_2 : i32 = 1;
    var b : vec3<i32> = vec3<i32>(tint_symbol_2, tint_symbol_2, tint_symbol_2);
    if (true) {
      let tint_symbol_4 : u32 = 1u;
      var c : vec4<u32> = vec4<u32>(tint_symbol_4, tint_symbol_4, tint_symbol_4, tint_symbol_4);
    }
  }
}
)";

  auto got = Run<SplatVectorInitializer>(src);
  EXPECT_EQ(expect, str(got));
}

TEST_F(SplatVectorInitializerTest, NoTransform) {
  auto* src = R"(
[[stage(compute)]]
fn main() {
  var a : vec2<f32> = vec2<f32>(1.0, 2.0);
  var b : vec3<i32> = vec3<i32>(1, 2, 3);
  var c : vec4<u32> = vec4<u32>(1u, 2u, 3u, 4u);
}
)";

  auto* expect = src;

  auto got = Run<SplatVectorInitializer>(src);
  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
