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

#include "src/transform/simplify_storage_access.h"

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using SimplifyStorageAccessTest = TransformTest;

TEST_F(SimplifyStorageAccessTest, BasicLoad) {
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

[[internal(intrinsic_load_i32)]]
fn tint_symbol_16(buf : SB, offset : u32) -> i32

[[internal(intrinsic_load_u32)]]
fn tint_symbol_18(buf : SB, offset : u32) -> u32

[[internal(intrinsic_load_f32)]]
fn tint_symbol_19(buf : SB, offset : u32) -> f32

[[internal(intrinsic_load_vec2_i32)]]
fn tint_symbol_20(buf : SB, offset : u32) -> vec2<i32>

[[internal(intrinsic_load_vec2_u32)]]
fn tint_symbol_21(buf : SB, offset : u32) -> vec2<u32>

[[internal(intrinsic_load_vec2_f32)]]
fn tint_symbol_22(buf : SB, offset : u32) -> vec2<f32>

[[internal(intrinsic_load_vec3_i32)]]
fn tint_symbol_23(buf : SB, offset : u32) -> vec3<i32>

[[internal(intrinsic_load_vec3_u32)]]
fn tint_symbol_24(buf : SB, offset : u32) -> vec3<u32>

[[internal(intrinsic_load_vec3_f32)]]
fn tint_symbol_25(buf : SB, offset : u32) -> vec3<f32>

[[internal(intrinsic_load_vec4_i32)]]
fn tint_symbol_26(buf : SB, offset : u32) -> vec4<i32>

[[internal(intrinsic_load_vec4_u32)]]
fn tint_symbol_27(buf : SB, offset : u32) -> vec4<u32>

[[internal(intrinsic_load_vec4_f32)]]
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

  auto got = Run<SimplifyStorageAccess>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(SimplifyStorageAccessTest, BasicStore) {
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

[[internal(intrinsic_store_i32)]]
fn tint_symbol_17(buf : SB, offset : u32, value : i32) -> void

[[internal(intrinsic_store_u32)]]
fn tint_symbol_19(buf : SB, offset : u32, value : u32) -> void

[[internal(intrinsic_store_f32)]]
fn tint_symbol_20(buf : SB, offset : u32, value : f32) -> void

[[internal(intrinsic_store_vec2_u32)]]
fn tint_symbol_21(buf : SB, offset : u32, value : vec2<i32>) -> void

[[internal(intrinsic_store_vec2_f32)]]
fn tint_symbol_22(buf : SB, offset : u32, value : vec2<u32>) -> void

[[internal(intrinsic_store_vec2_i32)]]
fn tint_symbol_23(buf : SB, offset : u32, value : vec2<f32>) -> void

[[internal(intrinsic_store_vec3_u32)]]
fn tint_symbol_24(buf : SB, offset : u32, value : vec3<i32>) -> void

[[internal(intrinsic_store_vec3_f32)]]
fn tint_symbol_25(buf : SB, offset : u32, value : vec3<u32>) -> void

[[internal(intrinsic_store_vec3_i32)]]
fn tint_symbol_26(buf : SB, offset : u32, value : vec3<f32>) -> void

[[internal(intrinsic_store_vec4_u32)]]
fn tint_symbol_27(buf : SB, offset : u32, value : vec4<i32>) -> void

[[internal(intrinsic_store_vec4_f32)]]
fn tint_symbol_28(buf : SB, offset : u32, value : vec4<u32>) -> void

[[internal(intrinsic_store_vec4_i32)]]
fn tint_symbol_29(buf : SB, offset : u32, value : vec4<f32>) -> void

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

  auto got = Run<SimplifyStorageAccess>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(SimplifyStorageAccessTest, LoadStructure) {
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

[[internal(intrinsic_load_i32)]]
fn tint_symbol_16(buf : SB, offset : u32) -> i32

[[internal(intrinsic_load_u32)]]
fn tint_symbol_17(buf : SB, offset : u32) -> u32

[[internal(intrinsic_load_f32)]]
fn tint_symbol_18(buf : SB, offset : u32) -> f32

[[internal(intrinsic_load_vec2_i32)]]
fn tint_symbol_19(buf : SB, offset : u32) -> vec2<i32>

[[internal(intrinsic_load_vec2_u32)]]
fn tint_symbol_20(buf : SB, offset : u32) -> vec2<u32>

[[internal(intrinsic_load_vec2_f32)]]
fn tint_symbol_21(buf : SB, offset : u32) -> vec2<f32>

[[internal(intrinsic_load_vec3_i32)]]
fn tint_symbol_22(buf : SB, offset : u32) -> vec3<i32>

[[internal(intrinsic_load_vec3_u32)]]
fn tint_symbol_23(buf : SB, offset : u32) -> vec3<u32>

[[internal(intrinsic_load_vec3_f32)]]
fn tint_symbol_24(buf : SB, offset : u32) -> vec3<f32>

[[internal(intrinsic_load_vec4_i32)]]
fn tint_symbol_25(buf : SB, offset : u32) -> vec4<i32>

[[internal(intrinsic_load_vec4_u32)]]
fn tint_symbol_26(buf : SB, offset : u32) -> vec4<u32>

[[internal(intrinsic_load_vec4_f32)]]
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

  auto got = Run<SimplifyStorageAccess>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(SimplifyStorageAccessTest, StoreStructure) {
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

[[internal(intrinsic_store_i32)]]
fn tint_symbol_17(buf : SB, offset : u32, value : i32) -> void

[[internal(intrinsic_store_u32)]]
fn tint_symbol_18(buf : SB, offset : u32, value : u32) -> void

[[internal(intrinsic_store_f32)]]
fn tint_symbol_19(buf : SB, offset : u32, value : f32) -> void

[[internal(intrinsic_store_vec2_u32)]]
fn tint_symbol_20(buf : SB, offset : u32, value : vec2<i32>) -> void

[[internal(intrinsic_store_vec2_f32)]]
fn tint_symbol_21(buf : SB, offset : u32, value : vec2<u32>) -> void

[[internal(intrinsic_store_vec2_i32)]]
fn tint_symbol_22(buf : SB, offset : u32, value : vec2<f32>) -> void

[[internal(intrinsic_store_vec3_u32)]]
fn tint_symbol_23(buf : SB, offset : u32, value : vec3<i32>) -> void

[[internal(intrinsic_store_vec3_f32)]]
fn tint_symbol_24(buf : SB, offset : u32, value : vec3<u32>) -> void

[[internal(intrinsic_store_vec3_i32)]]
fn tint_symbol_25(buf : SB, offset : u32, value : vec3<f32>) -> void

[[internal(intrinsic_store_vec4_u32)]]
fn tint_symbol_26(buf : SB, offset : u32, value : vec4<i32>) -> void

[[internal(intrinsic_store_vec4_f32)]]
fn tint_symbol_27(buf : SB, offset : u32, value : vec4<u32>) -> void

[[internal(intrinsic_store_vec4_i32)]]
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

  auto got = Run<SimplifyStorageAccess>(src);

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
