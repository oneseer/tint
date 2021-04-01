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

#include "src/transform/hlsl.h"

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using HlslTest = TransformTest;

TEST_F(HlslTest, PatchRuntimeArrayLengths_Basic) {
  auto* src = R"(
[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  var len : u32 = arrayLength(sb.arr);
}
)";

  auto* expect = R"(
[[internal(hlsl_intrinsic_get_dimensions)]]
fn tint_symbol_1() -> void

[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  var tint_symbol_2 : u32 = 0u;
  tint_symbol_1(sb, tint_symbol_2);
  var tint_symbol_4 : u32 = ((tint_symbol_2 - 4u) / 4u);
  var len : u32 = tint_symbol_4;
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, PatchRuntimeArrayLengths_WithStride) {
  auto* src = R"(
[[block]]
struct SB {
  x : i32;
  y : f32;
  arr : [[stride(64)]] array<i32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  var len : u32 = arrayLength(sb.arr);
}
)";

  auto* expect = R"(
[[internal(hlsl_intrinsic_get_dimensions)]]
fn tint_symbol_1() -> void

[[block]]
struct SB {
  x : i32;
  y : f32;
  arr : [[stride(64)]] array<i32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  var tint_symbol_2 : u32 = 0u;
  tint_symbol_1(sb, tint_symbol_2);
  var tint_symbol_4 : u32 = ((tint_symbol_2 - 8u) / 64u);
  var len : u32 = tint_symbol_4;
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, PatchRuntimeArrayLengths_Nested) {
  auto* src = R"(
[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  if (true) {
    var len : u32 = arrayLength(sb.arr);
  } else {
    if (true) {
      var len : u32 = arrayLength(sb.arr);
    }
  }
}
)";

  auto* expect = R"(
[[internal(hlsl_intrinsic_get_dimensions)]]
fn tint_symbol_1() -> void

[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  if (true) {
    var tint_symbol_2 : u32 = 0u;
    tint_symbol_1(sb, tint_symbol_2);
    var tint_symbol_4 : u32 = ((tint_symbol_2 - 4u) / 4u);
    var len : u32 = tint_symbol_4;
  } else {
    if (true) {
      var tint_symbol_5 : u32 = 0u;
      tint_symbol_1(sb, tint_symbol_5);
      var tint_symbol_6 : u32 = ((tint_symbol_5 - 4u) / 4u);
      var len : u32 = tint_symbol_6;
    }
  }
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, PatchRuntimeArrayLengths_MultipleStorageBuffers) {
  auto* src = R"(
[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

var<storage> sb1 : SB1;

var<storage> sb2 : SB2;

[[stage(vertex)]]
fn main() -> void {
  var len1 : u32 = arrayLength(sb1.arr1);
  var len2 : u32 = arrayLength(sb2.arr2);
  var x : u32 = (len1 + len2);
}
)";

  auto* expect = R"(
[[internal(hlsl_intrinsic_get_dimensions)]]
fn tint_symbol_1() -> void

[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

var<storage> sb1 : SB1;

var<storage> sb2 : SB2;

[[stage(vertex)]]
fn main() -> void {
  var tint_symbol_2 : u32 = 0u;
  tint_symbol_1(sb1, tint_symbol_2);
  var tint_symbol_4 : u32 = ((tint_symbol_2 - 4u) / 4u);
  var tint_symbol_5 : u32 = 0u;
  tint_symbol_1(sb2, tint_symbol_5);
  var tint_symbol_7 : u32 = ((tint_symbol_5 - 16u) / 16u);
  var len1 : u32 = tint_symbol_4;
  var len2 : u32 = tint_symbol_7;
  var x : u32 = (len1 + len2);
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, SimplifyStorageAccess_BasicLoad) {
  auto* src = R"(
[[block]]
struct SB {
  a : i32;
  b : u32;
  c : f32;
  d : vec2<i32>;
  e : vec2<u32>;
  f : vec2<f32>;
  g : vec3<i32>;
  h : vec3<u32>;
  i : vec3<f32>;
  j : vec4<i32>;
  k : vec4<u32>;
  l : vec4<f32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  var a : i32 = sb.a;
  var b : u32 = sb.b;
  var c : f32 = sb.c;
  var d : vec2<i32> = sb.d;
  var e : vec2<u32> = sb.e;
  var f : vec2<f32> = sb.f;
  var g : vec3<i32> = sb.g;
  var h : vec3<u32> = sb.h;
  var i : vec3<f32> = sb.i;
  var j : vec4<i32> = sb.j;
  var k : vec4<u32> = sb.k;
  var l : vec4<f32> = sb.l;
}
)";

  auto* expect = R"(
[[block]]
struct SB {
  a : i32;
  b : u32;
  c : f32;
  d : vec2<i32>;
  e : vec2<u32>;
  f : vec2<f32>;
  g : vec3<i32>;
  h : vec3<u32>;
  i : vec3<f32>;
  j : vec4<i32>;
  k : vec4<u32>;
  l : vec4<f32>;
};

[[internal(hlsl_intrinsic_load_i32)]]
fn tint_symbol_16(buf : SB, offset : u32) -> i32

[[internal(hlsl_intrinsic_load_u32)]]
fn tint_symbol_18(buf : SB, offset : u32) -> u32

[[internal(hlsl_intrinsic_load_f32)]]
fn tint_symbol_19(buf : SB, offset : u32) -> f32

[[internal(hlsl_intrinsic_load_vec2_u32)]]
fn tint_symbol_20(buf : SB, offset : u32) -> vec2<i32>

[[internal(hlsl_intrinsic_load_vec2_f32)]]
fn tint_symbol_21(buf : SB, offset : u32) -> vec2<u32>

[[internal(hlsl_intrinsic_load_vec2_i32)]]
fn tint_symbol_22(buf : SB, offset : u32) -> vec2<f32>

[[internal(hlsl_intrinsic_load_vec3_u32)]]
fn tint_symbol_23(buf : SB, offset : u32) -> vec3<i32>

[[internal(hlsl_intrinsic_load_vec3_f32)]]
fn tint_symbol_24(buf : SB, offset : u32) -> vec3<u32>

[[internal(hlsl_intrinsic_load_vec3_i32)]]
fn tint_symbol_25(buf : SB, offset : u32) -> vec3<f32>

[[internal(hlsl_intrinsic_load_vec4_u32)]]
fn tint_symbol_26(buf : SB, offset : u32) -> vec4<i32>

[[internal(hlsl_intrinsic_load_vec4_f32)]]
fn tint_symbol_27(buf : SB, offset : u32) -> vec4<u32>

[[internal(hlsl_intrinsic_load_vec4_i32)]]
fn tint_symbol_28(buf : SB, offset : u32) -> vec4<f32>

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  var a : i32 = tint_symbol_16(sb, 0u);
  var b : u32 = tint_symbol_18(sb, 4u);
  var c : f32 = tint_symbol_19(sb, 8u);
  var d : vec2<i32> = tint_symbol_20(sb, 16u);
  var e : vec2<u32> = tint_symbol_21(sb, 24u);
  var f : vec2<f32> = tint_symbol_22(sb, 32u);
  var g : vec3<i32> = tint_symbol_23(sb, 48u);
  var h : vec3<u32> = tint_symbol_24(sb, 64u);
  var i : vec3<f32> = tint_symbol_25(sb, 80u);
  var j : vec4<i32> = tint_symbol_26(sb, 96u);
  var k : vec4<u32> = tint_symbol_27(sb, 112u);
  var l : vec4<f32> = tint_symbol_28(sb, 128u);
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, SimplifyStorageAccess_BasicStore) {
  auto* src = R"(
[[block]]
struct SB {
  a : i32;
  b : u32;
  c : f32;
  d : vec2<i32>;
  e : vec2<u32>;
  f : vec2<f32>;
  g : vec3<i32>;
  h : vec3<u32>;
  i : vec3<f32>;
  j : vec4<i32>;
  k : vec4<u32>;
  l : vec4<f32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  sb.a = i32();
  sb.b = u32();
  sb.c = f32();
  sb.d = vec2<i32>();
  sb.e = vec2<u32>();
  sb.f = vec2<f32>();
  sb.g = vec3<i32>();
  sb.h = vec3<u32>();
  sb.i = vec3<f32>();
  sb.j = vec4<i32>();
  sb.k = vec4<u32>();
  sb.l = vec4<f32>();
}
)";

  auto* expect = R"(
[[block]]
struct SB {
  a : i32;
  b : u32;
  c : f32;
  d : vec2<i32>;
  e : vec2<u32>;
  f : vec2<f32>;
  g : vec3<i32>;
  h : vec3<u32>;
  i : vec3<f32>;
  j : vec4<i32>;
  k : vec4<u32>;
  l : vec4<f32>;
};

[[internal(hlsl_intrinsic_store_i32)]]
fn tint_symbol_17(buf : SB, offset : u32, value : i32) -> i32

[[internal(hlsl_intrinsic_store_u32)]]
fn tint_symbol_19(buf : SB, offset : u32, value : u32) -> u32

[[internal(hlsl_intrinsic_store_f32)]]
fn tint_symbol_20(buf : SB, offset : u32, value : f32) -> f32

[[internal(hlsl_intrinsic_store_vec2_u32)]]
fn tint_symbol_21(buf : SB, offset : u32, value : vec2<i32>) -> vec2<i32>

[[internal(hlsl_intrinsic_store_vec2_f32)]]
fn tint_symbol_22(buf : SB, offset : u32, value : vec2<u32>) -> vec2<u32>

[[internal(hlsl_intrinsic_store_vec2_i32)]]
fn tint_symbol_23(buf : SB, offset : u32, value : vec2<f32>) -> vec2<f32>

[[internal(hlsl_intrinsic_store_vec3_u32)]]
fn tint_symbol_24(buf : SB, offset : u32, value : vec3<i32>) -> vec3<i32>

[[internal(hlsl_intrinsic_store_vec3_f32)]]
fn tint_symbol_25(buf : SB, offset : u32, value : vec3<u32>) -> vec3<u32>

[[internal(hlsl_intrinsic_store_vec3_i32)]]
fn tint_symbol_26(buf : SB, offset : u32, value : vec3<f32>) -> vec3<f32>

[[internal(hlsl_intrinsic_store_vec4_u32)]]
fn tint_symbol_27(buf : SB, offset : u32, value : vec4<i32>) -> vec4<i32>

[[internal(hlsl_intrinsic_store_vec4_f32)]]
fn tint_symbol_28(buf : SB, offset : u32, value : vec4<u32>) -> vec4<u32>

[[internal(hlsl_intrinsic_store_vec4_i32)]]
fn tint_symbol_29(buf : SB, offset : u32, value : vec4<f32>) -> vec4<f32>

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  tint_symbol_17(sb, 0u, i32());
  tint_symbol_19(sb, 4u, u32());
  tint_symbol_20(sb, 8u, f32());
  tint_symbol_21(sb, 16u, vec2<i32>());
  tint_symbol_22(sb, 24u, vec2<u32>());
  tint_symbol_23(sb, 32u, vec2<f32>());
  tint_symbol_24(sb, 48u, vec3<i32>());
  tint_symbol_25(sb, 64u, vec3<u32>());
  tint_symbol_26(sb, 80u, vec3<f32>());
  tint_symbol_27(sb, 96u, vec4<i32>());
  tint_symbol_28(sb, 112u, vec4<u32>());
  tint_symbol_29(sb, 128u, vec4<f32>());
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, SimplifyStorageAccess_LoadStructure) {
  auto* src = R"(
[[block]]
struct SB {
  a : i32;
  b : u32;
  c : f32;
  d : vec2<i32>;
  e : vec2<u32>;
  f : vec2<f32>;
  g : vec3<i32>;
  h : vec3<u32>;
  i : vec3<f32>;
  j : vec4<i32>;
  k : vec4<u32>;
  l : vec4<f32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  var x : SB = sb;
}
)";

  auto* expect = R"(
[[block]]
struct SB {
  a : i32;
  b : u32;
  c : f32;
  d : vec2<i32>;
  e : vec2<u32>;
  f : vec2<f32>;
  g : vec3<i32>;
  h : vec3<u32>;
  i : vec3<f32>;
  j : vec4<i32>;
  k : vec4<u32>;
  l : vec4<f32>;
};

[[internal(hlsl_intrinsic_load_i32)]]
fn tint_symbol_16(buf : SB, offset : u32) -> i32

[[internal(hlsl_intrinsic_load_u32)]]
fn tint_symbol_17(buf : SB, offset : u32) -> u32

[[internal(hlsl_intrinsic_load_f32)]]
fn tint_symbol_18(buf : SB, offset : u32) -> f32

[[internal(hlsl_intrinsic_load_vec2_u32)]]
fn tint_symbol_19(buf : SB, offset : u32) -> vec2<i32>

[[internal(hlsl_intrinsic_load_vec2_f32)]]
fn tint_symbol_20(buf : SB, offset : u32) -> vec2<u32>

[[internal(hlsl_intrinsic_load_vec2_i32)]]
fn tint_symbol_21(buf : SB, offset : u32) -> vec2<f32>

[[internal(hlsl_intrinsic_load_vec3_u32)]]
fn tint_symbol_22(buf : SB, offset : u32) -> vec3<i32>

[[internal(hlsl_intrinsic_load_vec3_f32)]]
fn tint_symbol_23(buf : SB, offset : u32) -> vec3<u32>

[[internal(hlsl_intrinsic_load_vec3_i32)]]
fn tint_symbol_24(buf : SB, offset : u32) -> vec3<f32>

[[internal(hlsl_intrinsic_load_vec4_u32)]]
fn tint_symbol_25(buf : SB, offset : u32) -> vec4<i32>

[[internal(hlsl_intrinsic_load_vec4_f32)]]
fn tint_symbol_26(buf : SB, offset : u32) -> vec4<u32>

[[internal(hlsl_intrinsic_load_vec4_i32)]]
fn tint_symbol_27(buf : SB, offset : u32) -> vec4<f32>

fn tint_symbol_28(buf : SB, offset : u32) -> SB {
  return SB(tint_symbol_16(buf, (offset + 0u)), tint_symbol_17(buf, (offset + 4u)), tint_symbol_18(buf, (offset + 8u)), tint_symbol_19(buf, (offset + 16u)), tint_symbol_20(buf, (offset + 24u)), tint_symbol_21(buf, (offset + 32u)), tint_symbol_22(buf, (offset + 48u)), tint_symbol_23(buf, (offset + 64u)), tint_symbol_24(buf, (offset + 80u)), tint_symbol_25(buf, (offset + 96u)), tint_symbol_26(buf, (offset + 112u)), tint_symbol_27(buf, (offset + 128u)));
}

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  var x : SB = tint_symbol_28(sb, 0u);
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, SimplifyStorageAccess_StoreStructure) {
  auto* src = R"(
[[block]]
struct SB {
  a : i32;
  b : u32;
  c : f32;
  d : vec2<i32>;
  e : vec2<u32>;
  f : vec2<f32>;
  g : vec3<i32>;
  h : vec3<u32>;
  i : vec3<f32>;
  j : vec4<i32>;
  k : vec4<u32>;
  l : vec4<f32>;
};

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  sb = SB();
}
)";

  auto* expect = R"(
[[block]]
struct SB {
  a : i32;
  b : u32;
  c : f32;
  d : vec2<i32>;
  e : vec2<u32>;
  f : vec2<f32>;
  g : vec3<i32>;
  h : vec3<u32>;
  i : vec3<f32>;
  j : vec4<i32>;
  k : vec4<u32>;
  l : vec4<f32>;
};

[[internal(hlsl_intrinsic_store_i32)]]
fn tint_symbol_17(buf : SB, offset : u32, value : i32) -> void

[[internal(hlsl_intrinsic_store_u32)]]
fn tint_symbol_18(buf : SB, offset : u32, value : u32) -> void

[[internal(hlsl_intrinsic_store_f32)]]
fn tint_symbol_19(buf : SB, offset : u32, value : f32) -> void

[[internal(hlsl_intrinsic_store_vec2_u32)]]
fn tint_symbol_20(buf : SB, offset : u32, value : vec2<i32>) -> void

[[internal(hlsl_intrinsic_store_vec2_f32)]]
fn tint_symbol_21(buf : SB, offset : u32, value : vec2<u32>) -> void

[[internal(hlsl_intrinsic_store_vec2_i32)]]
fn tint_symbol_22(buf : SB, offset : u32, value : vec2<f32>) -> void

[[internal(hlsl_intrinsic_store_vec3_u32)]]
fn tint_symbol_23(buf : SB, offset : u32, value : vec3<i32>) -> void

[[internal(hlsl_intrinsic_store_vec3_f32)]]
fn tint_symbol_24(buf : SB, offset : u32, value : vec3<u32>) -> void

[[internal(hlsl_intrinsic_store_vec3_i32)]]
fn tint_symbol_25(buf : SB, offset : u32, value : vec3<f32>) -> void

[[internal(hlsl_intrinsic_store_vec4_u32)]]
fn tint_symbol_26(buf : SB, offset : u32, value : vec4<i32>) -> void

[[internal(hlsl_intrinsic_store_vec4_f32)]]
fn tint_symbol_27(buf : SB, offset : u32, value : vec4<u32>) -> void

[[internal(hlsl_intrinsic_store_vec4_i32)]]
fn tint_symbol_28(buf : SB, offset : u32, value : vec4<f32>) -> void

fn tint_symbol_29(buf : SB, offset : u32, value : SB) -> void {
  tint_symbol_17(buf, (offset + 0u), value.a);
  tint_symbol_18(buf, (offset + 4u), value.b);
  tint_symbol_19(buf, (offset + 8u), value.c);
  tint_symbol_20(buf, (offset + 16u), value.d);
  tint_symbol_21(buf, (offset + 24u), value.e);
  tint_symbol_22(buf, (offset + 32u), value.f);
  tint_symbol_23(buf, (offset + 48u), value.g);
  tint_symbol_24(buf, (offset + 64u), value.h);
  tint_symbol_25(buf, (offset + 80u), value.i);
  tint_symbol_26(buf, (offset + 96u), value.j);
  tint_symbol_27(buf, (offset + 112u), value.k);
  tint_symbol_28(buf, (offset + 128u), value.l);
}

var<storage> sb : SB;

[[stage(vertex)]]
fn main() -> void {
  tint_symbol_29(sb, 0u, SB());
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, PromoteArrayInitializerToConstVar_Basic) {
  auto* src = R"(
[[stage(vertex)]]
fn main() -> void {
  var f0 : f32 = 1.0;
  var f1 : f32 = 2.0;
  var f2 : f32 = 3.0;
  var f3 : f32 = 4.0;
  var i : f32 = array<f32, 4>(f0, f1, f2, f3)[2];
}
)";

  auto* expect = R"(
[[stage(vertex)]]
fn main() -> void {
  var f0 : f32 = 1.0;
  var f1 : f32 = 2.0;
  var f2 : f32 = 3.0;
  var f3 : f32 = 4.0;
  const tint_symbol_1 : array<f32, 4> = array<f32, 4>(f0, f1, f2, f3);
  var i : f32 = tint_symbol_1[2];
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, PromoteArrayInitializerToConstVar_ArrayInArray) {
  auto* src = R"(
[[stage(vertex)]]
fn main() -> void {
  var i : f32 = array<array<f32, 2>, 2>(array<f32, 2>(1.0, 2.0), array<f32, 2>(3.0, 4.0))[0][1];
}
)";

  auto* expect = R"(
[[stage(vertex)]]
fn main() -> void {
  const tint_symbol_1 : array<f32, 2> = array<f32, 2>(1.0, 2.0);
  const tint_symbol_2 : array<f32, 2> = array<f32, 2>(3.0, 4.0);
  const tint_symbol_3 : array<array<f32, 2>, 2> = array<array<f32, 2>, 2>(tint_symbol_1, tint_symbol_2);
  var i : f32 = tint_symbol_3[0][1];
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, PromoteArrayInitializerToConstVar_NoChangeOnArrayVarDecl) {
  auto* src = R"(
[[stage(vertex)]]
fn main() -> void {
  var local_arr : array<f32, 4> = array<f32, 4>(0.0, 1.0, 2.0, 3.0);
}

const module_arr : array<f32, 4> = array<f32, 4>(0.0, 1.0, 2.0, 3.0);
)";

  auto* expect = src;

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(HlslTest, PromoteArrayInitializerToConstVar_Bug406) {
  // See crbug.com/tint/406
  auto* src = R"(
[[block]]
struct Uniforms {
  transform : mat2x2<f32>;
};

[[group(0), binding(0)]] var<uniform> ubo : Uniforms;

[[builtin(vertex_index)]] var<in> vertex_index : u32;

[[builtin(position)]] var<out> position : vec4<f32>;

[[stage(vertex)]]
fn main() -> void {
  const transform : mat2x2<f32> = ubo.transform;
  var coord : vec2<f32> = array<vec2<f32>, 3>(
      vec2<f32>(-1.0,  1.0),
      vec2<f32>( 1.0,  1.0),
      vec2<f32>(-1.0, -1.0)
  )[vertex_index];
  position = vec4<f32>(transform * coord, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct Uniforms {
  transform : mat2x2<f32>;
};

[[group(0), binding(0)]] var<uniform> ubo : Uniforms;

[[builtin(vertex_index)]] var<in> vertex_index : u32;

[[builtin(position)]] var<out> position : vec4<f32>;

[[stage(vertex)]]
fn main() -> void {
  const transform : mat2x2<f32> = ubo.transform;
  const tint_symbol_1 : array<vec2<f32>, 3> = array<vec2<f32>, 3>(vec2<f32>(-1.0, 1.0), vec2<f32>(1.0, 1.0), vec2<f32>(-1.0, -1.0));
  var coord : vec2<f32> = tint_symbol_1[vertex_index];
  position = vec4<f32>((transform * coord), 0.0, 1.0);
}
)";

  auto got = Run<Hlsl>(src);

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
