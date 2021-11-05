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

#include "src/transform/multiplanar_external_texture_transform.h"
#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using MultiplanarExternalTextureTransformTest = TransformTest;

// Running the transform without passing in data for the new bindings should
// result in an error.
TEST_F(MultiplanarExternalTextureTransformTest, ErrorNoPassedData) {
  auto* src = R"(
[[group(0), binding(0)]] var s : sampler;
[[group(0), binding(1)]] var ext_tex : texture_external;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return textureSampleLevel(ext_tex, s, coord.xy);
}
)";
  auto* expect =
      R"(error: missing new binding point data for tint::transform::MultiplanarExternalTextureTransform)";

  auto got = Run<MultiplanarExternalTextureTransform>(src);
  EXPECT_EQ(expect, str(got));
}

// Running the transform with incorrect binding data should result in an error.
TEST_F(MultiplanarExternalTextureTransformTest, ErrorIncorrectBindingPont) {
  auto* src = R"(
[[group(0), binding(0)]] var s : sampler;
[[group(0), binding(1)]] var ext_tex : texture_external;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return textureSampleLevel(ext_tex, s, coord.xy);
}
)";

  auto* expect =
      R"(error: missing new binding points for texture_external at binding {0,1})";

  DataMap data;
  // This bindings map specifies 0,0 as the location of the texture_external,
  // which is incorrect.
  data.Add<MultiplanarExternalTextureTransform::NewBindingPoints>(
      MultiplanarExternalTextureTransform::BindingsMap{
          {{0, 0}, {{0, 1}, {0, 2}}}});
  auto got = Run<MultiplanarExternalTextureTransform>(src, data);
  EXPECT_EQ(expect, str(got));
}

// Tests that the transform works with a textureDimensions call.
TEST_F(MultiplanarExternalTextureTransformTest, Dimensions) {
  auto* src = R"(
[[group(0), binding(0)]] var ext_tex : texture_external;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  var dim : vec2<i32>;
  dim = textureDimensions(ext_tex);
  return vec4<f32>(0.0, 0.0, 0.0, 0.0);
}
)";

  auto* expect = R"(
[[block]]
struct ExternalTextureParams {
  numPlanes : u32;
  vr : f32;
  ug : f32;
  vg : f32;
  ub : f32;
};

[[group(0), binding(1)]] var ext_tex_plane_1 : texture_2d<f32>;

[[group(0), binding(2)]] var<uniform> ext_tex_params : ExternalTextureParams;

[[group(0), binding(0)]] var ext_tex : texture_2d<f32>;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  var dim : vec2<i32>;
  dim = textureDimensions(ext_tex);
  return vec4<f32>(0.0, 0.0, 0.0, 0.0);
}
)";

  DataMap data;
  data.Add<MultiplanarExternalTextureTransform::NewBindingPoints>(
      MultiplanarExternalTextureTransform::BindingsMap{
          {{0, 0}, {{0, 1}, {0, 2}}}});
  auto got = Run<MultiplanarExternalTextureTransform>(src, data);
  EXPECT_EQ(expect, str(got));
}

// Test that the transform works with a textureSampleLevel call.
TEST_F(MultiplanarExternalTextureTransformTest, BasicTextureSampleLevel) {
  auto* src = R"(
[[group(0), binding(0)]] var s : sampler;
[[group(0), binding(1)]] var ext_tex : texture_external;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return textureSampleLevel(ext_tex, s, coord.xy);
}
)";

  auto* expect = R"(
[[block]]
struct ExternalTextureParams {
  numPlanes : u32;
  vr : f32;
  ug : f32;
  vg : f32;
  ub : f32;
};

fn textureSampleExternal(plane0 : texture_2d<f32>, plane1 : texture_2d<f32>, smp : sampler, coord_1 : vec2<f32>, params : ExternalTextureParams) -> vec4<f32> {
  if ((params.numPlanes == 1u)) {
    return textureSampleLevel(plane0, smp, coord_1, 0.0);
  }
  let y = (textureSampleLevel(plane0, smp, coord_1, 0.0).r - 0.0625);
  let uv = (textureSampleLevel(plane1, smp, coord_1, 0.0).rg - 0.5);
  let u = uv.x;
  let v = uv.y;
  let r_1 = ((1.164000034 * y) + (params.vr * v));
  let g = (((1.164000034 * y) - (params.ug * u)) - (params.vg * v));
  let b = ((1.164000034 * y) + (params.ub * u));
  return vec4<f32>(r_1, g, b, 1.0);
}

[[group(0), binding(2)]] var ext_tex_plane_1 : texture_2d<f32>;

[[group(0), binding(3)]] var<uniform> ext_tex_params : ExternalTextureParams;

[[group(0), binding(0)]] var s : sampler;

[[group(0), binding(1)]] var ext_tex : texture_2d<f32>;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return textureSampleExternal(ext_tex, ext_tex_plane_1, s, coord.xy, ext_tex_params);
}
)";

  DataMap data;
  data.Add<MultiplanarExternalTextureTransform::NewBindingPoints>(
      MultiplanarExternalTextureTransform::BindingsMap{
          {{0, 1}, {{0, 2}, {0, 3}}}});
  auto got = Run<MultiplanarExternalTextureTransform>(src, data);
  EXPECT_EQ(expect, str(got));
}

// Tests that the transform works with a textureLoad call.
TEST_F(MultiplanarExternalTextureTransformTest, BasicTextureLoad) {
  auto* src = R"(
[[group(0), binding(0)]] var ext_tex : texture_external;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return textureLoad(ext_tex, vec2<i32>(1, 1));
}
)";

  auto* expect = R"(
[[block]]
struct ExternalTextureParams {
  numPlanes : u32;
  vr : f32;
  ug : f32;
  vg : f32;
  ub : f32;
};

fn textureLoadExternal(plane0 : texture_2d<f32>, plane1 : texture_2d<f32>, coord_1 : vec2<i32>, params : ExternalTextureParams) -> vec4<f32> {
  if ((params.numPlanes == 1u)) {
    return textureLoad(plane0, coord_1, 0);
  }
  let y = (textureLoad(plane0, coord_1, 0).r - 0.0625);
  let uv = (textureLoad(plane1, coord_1, 0).rg - 0.5);
  let u = uv.x;
  let v = uv.y;
  let r_1 = ((1.164000034 * y) + (params.vr * v));
  let g = (((1.164000034 * y) - (params.ug * u)) - (params.vg * v));
  let b = ((1.164000034 * y) + (params.ub * u));
  return vec4<f32>(r_1, g, b, 1.0);
}

[[group(0), binding(1)]] var ext_tex_plane_1 : texture_2d<f32>;

[[group(0), binding(2)]] var<uniform> ext_tex_params : ExternalTextureParams;

[[group(0), binding(0)]] var ext_tex : texture_2d<f32>;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return textureLoadExternal(ext_tex, ext_tex_plane_1, vec2<i32>(1, 1), ext_tex_params);
}
)";

  DataMap data;
  data.Add<MultiplanarExternalTextureTransform::NewBindingPoints>(
      MultiplanarExternalTextureTransform::BindingsMap{
          {{0, 0}, {{0, 1}, {0, 2}}}});
  auto got = Run<MultiplanarExternalTextureTransform>(src, data);
  EXPECT_EQ(expect, str(got));
}

// Tests that the transform works with both a textureSampleLevel and textureLoad
// call.
TEST_F(MultiplanarExternalTextureTransformTest, TextureSampleAndTextureLoad) {
  auto* src = R"(
[[group(0), binding(0)]] var s : sampler;
[[group(0), binding(1)]] var ext_tex : texture_external;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return textureSampleLevel(ext_tex, s, coord.xy) + textureLoad(ext_tex, vec2<i32>(1, 1));
}
)";

  auto* expect = R"(
[[block]]
struct ExternalTextureParams {
  numPlanes : u32;
  vr : f32;
  ug : f32;
  vg : f32;
  ub : f32;
};

fn textureLoadExternal(plane0 : texture_2d<f32>, plane1 : texture_2d<f32>, coord_1 : vec2<i32>, params : ExternalTextureParams) -> vec4<f32> {
  if ((params.numPlanes == 1u)) {
    return textureLoad(plane0, coord_1, 0);
  }
  let y = (textureLoad(plane0, coord_1, 0).r - 0.0625);
  let uv = (textureLoad(plane1, coord_1, 0).rg - 0.5);
  let u = uv.x;
  let v = uv.y;
  let r_1 = ((1.164000034 * y) + (params.vr * v));
  let g = (((1.164000034 * y) - (params.ug * u)) - (params.vg * v));
  let b = ((1.164000034 * y) + (params.ub * u));
  return vec4<f32>(r_1, g, b, 1.0);
}

fn textureSampleExternal(plane0_1 : texture_2d<f32>, plane1_1 : texture_2d<f32>, smp : sampler, coord_2 : vec2<f32>, params_1 : ExternalTextureParams) -> vec4<f32> {
  if ((params_1.numPlanes == 1u)) {
    return textureSampleLevel(plane0_1, smp, coord_2, 0.0);
  }
  let y_1 = (textureSampleLevel(plane0_1, smp, coord_2, 0.0).r - 0.0625);
  let uv_1 = (textureSampleLevel(plane1_1, smp, coord_2, 0.0).rg - 0.5);
  let u_1 = uv_1.x;
  let v_1 = uv_1.y;
  let r_2 = ((1.164000034 * y_1) + (params_1.vr * v_1));
  let g_1 = (((1.164000034 * y_1) - (params_1.ug * u_1)) - (params_1.vg * v_1));
  let b_1 = ((1.164000034 * y_1) + (params_1.ub * u_1));
  return vec4<f32>(r_2, g_1, b_1, 1.0);
}

[[group(0), binding(2)]] var ext_tex_plane_1 : texture_2d<f32>;

[[group(0), binding(3)]] var<uniform> ext_tex_params : ExternalTextureParams;

[[group(0), binding(0)]] var s : sampler;

[[group(0), binding(1)]] var ext_tex : texture_2d<f32>;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return (textureSampleExternal(ext_tex, ext_tex_plane_1, s, coord.xy, ext_tex_params) + textureLoadExternal(ext_tex, ext_tex_plane_1, vec2<i32>(1, 1), ext_tex_params));
}
)";

  DataMap data;
  data.Add<MultiplanarExternalTextureTransform::NewBindingPoints>(
      MultiplanarExternalTextureTransform::BindingsMap{
          {{0, 1}, {{0, 2}, {0, 3}}}});
  auto got = Run<MultiplanarExternalTextureTransform>(src, data);
  EXPECT_EQ(expect, str(got));
}

// Tests that the transform works with many instances of texture_external.
TEST_F(MultiplanarExternalTextureTransformTest, ManyTextureSampleLevel) {
  auto* src = R"(
[[group(0), binding(0)]] var s : sampler;
[[group(0), binding(1)]] var ext_tex : texture_external;
[[group(0), binding(2)]] var ext_tex_1 : texture_external;
[[group(0), binding(3)]] var ext_tex_2 : texture_external;
[[group(1), binding(0)]] var ext_tex_3 : texture_external;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return textureSampleLevel(ext_tex, s, coord.xy) + textureSampleLevel(ext_tex_1, s, coord.xy) + textureSampleLevel(ext_tex_2, s, coord.xy) + textureSampleLevel(ext_tex_3, s, coord.xy);
}
)";

  auto* expect = R"(
[[block]]
struct ExternalTextureParams {
  numPlanes : u32;
  vr : f32;
  ug : f32;
  vg : f32;
  ub : f32;
};

fn textureSampleExternal(plane0 : texture_2d<f32>, plane1 : texture_2d<f32>, smp : sampler, coord_1 : vec2<f32>, params : ExternalTextureParams) -> vec4<f32> {
  if ((params.numPlanes == 1u)) {
    return textureSampleLevel(plane0, smp, coord_1, 0.0);
  }
  let y = (textureSampleLevel(plane0, smp, coord_1, 0.0).r - 0.0625);
  let uv = (textureSampleLevel(plane1, smp, coord_1, 0.0).rg - 0.5);
  let u = uv.x;
  let v = uv.y;
  let r_1 = ((1.164000034 * y) + (params.vr * v));
  let g = (((1.164000034 * y) - (params.ug * u)) - (params.vg * v));
  let b = ((1.164000034 * y) + (params.ub * u));
  return vec4<f32>(r_1, g, b, 1.0);
}

[[group(0), binding(4)]] var ext_tex_plane_1 : texture_2d<f32>;

[[group(0), binding(5)]] var<uniform> ext_tex_params : ExternalTextureParams;

[[group(0), binding(6)]] var ext_tex_plane_1_1 : texture_2d<f32>;

[[group(0), binding(7)]] var<uniform> ext_tex_params_1 : ExternalTextureParams;

[[group(0), binding(8)]] var ext_tex_plane_1_2 : texture_2d<f32>;

[[group(0), binding(9)]] var<uniform> ext_tex_params_2 : ExternalTextureParams;

[[group(1), binding(1)]] var ext_tex_plane_1_3 : texture_2d<f32>;

[[group(1), binding(2)]] var<uniform> ext_tex_params_3 : ExternalTextureParams;

[[group(0), binding(0)]] var s : sampler;

[[group(0), binding(1)]] var ext_tex : texture_2d<f32>;

[[group(0), binding(2)]] var ext_tex_1 : texture_2d<f32>;

[[group(0), binding(3)]] var ext_tex_2 : texture_2d<f32>;

[[group(1), binding(0)]] var ext_tex_3 : texture_2d<f32>;

[[stage(fragment)]]
fn main([[builtin(position)]] coord : vec4<f32>) -> [[location(0)]] vec4<f32> {
  return (((textureSampleExternal(ext_tex, ext_tex_plane_1, s, coord.xy, ext_tex_params) + textureSampleExternal(ext_tex_1, ext_tex_plane_1_1, s, coord.xy, ext_tex_params_1)) + textureSampleExternal(ext_tex_2, ext_tex_plane_1_2, s, coord.xy, ext_tex_params_2)) + textureSampleExternal(ext_tex_3, ext_tex_plane_1_3, s, coord.xy, ext_tex_params_3));
}
)";

  DataMap data;
  data.Add<MultiplanarExternalTextureTransform::NewBindingPoints>(
      MultiplanarExternalTextureTransform::BindingsMap{
          {{0, 1}, {{0, 4}, {0, 5}}},
          {{0, 2}, {{0, 6}, {0, 7}}},
          {{0, 3}, {{0, 8}, {0, 9}}},
          {{1, 0}, {{1, 1}, {1, 2}}},

      });
  auto got = Run<MultiplanarExternalTextureTransform>(src, data);
  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
