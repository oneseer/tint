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

#include "src/transform/combine_samplers.h"

#include <memory>
#include <utility>

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using CombineSamplersTest = TransformTest;

TEST_F(CombineSamplersTest, EmptyModule) {
  auto* src = "";
  auto* expect = "";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, SimplePair) {
  auto* src = R"(
@group(0) @binding(0) var t : texture_2d<f32>;

@group(0) @binding(1) var s : sampler;

fn main() -> vec4<f32> {
  return textureSample(t, s, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var t_s : texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn main() -> vec4<f32> {
  return textureSample(t_s, placeholder_sampler, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, SimplePairInAFunction) {
  auto* src = R"(
@group(0) @binding(0) var t : texture_2d<f32>;

@group(0) @binding(1) var s : sampler;

fn sample(t : texture_2d<f32>, s : sampler, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t, s, coords);
}

fn main() -> vec4<f32> {
  return sample(t, s, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn sample(t_s : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t_s, placeholder_sampler, coords);
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var t_s_1 : texture_2d<f32>;

fn main() -> vec4<f32> {
  return sample(t_s_1, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, SimplePairRename) {
  auto* src = R"(
@group(0) @binding(1) var t : texture_2d<f32>;

@group(2) @binding(3) var s : sampler;

fn main() -> vec4<f32> {
  return textureSample(t, s, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var fuzzy : texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn main() -> vec4<f32> {
  return textureSample(fuzzy, placeholder_sampler, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  CombineSamplers::BindingMap map;
  sem::SamplerTexturePair pair;
  pair.texture_binding_point.group = 0;
  pair.texture_binding_point.binding = 1;
  pair.sampler_binding_point.group = 2;
  pair.sampler_binding_point.binding = 3;
  map[pair] = "fuzzy";
  data.Add<CombineSamplers::BindingInfo>(map);
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, SimplePairRenameMiss) {
  auto* src = R"(
@group(0) @binding(1) var t : texture_2d<f32>;

@group(2) @binding(3) var s : sampler;

fn main() -> vec4<f32> {
  return textureSample(t, s, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var t_s : texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn main() -> vec4<f32> {
  return textureSample(t_s, placeholder_sampler, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  CombineSamplers::BindingMap map;
  sem::SamplerTexturePair pair;
  pair.texture_binding_point.group = 3;
  pair.texture_binding_point.binding = 2;
  pair.sampler_binding_point.group = 1;
  pair.sampler_binding_point.binding = 0;
  map[pair] = "fuzzy";
  data.Add<CombineSamplers::BindingInfo>(map);
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, AliasedTypes) {
  auto* src = R"(

type Tex2d = texture_2d<f32>;

@group(0) @binding(0) var t : Tex2d;

@group(0) @binding(1) var s : sampler;

fn sample(t : Tex2d, s : sampler, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t, s, coords);
}

fn main() -> vec4<f32> {
  return sample(t, s, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
type Tex2d = texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn sample(t_s : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t_s, placeholder_sampler, coords);
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var t_s_1 : texture_2d<f32>;

fn main() -> vec4<f32> {
  return sample(t_s_1, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, SimplePairInTwoFunctions) {
  auto* src = R"(
@group(0) @binding(0) var t : texture_2d<f32>;

@group(0) @binding(1) var s : sampler;

fn g(t : texture_2d<f32>, s : sampler, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t, s, coords);
}

fn f(t : texture_2d<f32>, s : sampler, coords : vec2<f32>) -> vec4<f32> {
  return g(t, s, coords);
}

fn main() -> vec4<f32> {
  return f(t, s, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn g(t_s : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t_s, placeholder_sampler, coords);
}

fn f(t_s_1 : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return g(t_s_1, coords);
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var t_s_2 : texture_2d<f32>;

fn main() -> vec4<f32> {
  return f(t_s_2, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, TwoFunctionsTwoTexturesDiamond) {
  auto* src = R"(
@group(0) @binding(0) var gt1 : texture_2d<f32>;

@group(0) @binding(1) var gt2 : texture_2d<f32>;

@group(0) @binding(2) var gs : sampler;

fn sample(t : texture_2d<f32>, s : sampler, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t, s, coords);
}

fn f(t1 : texture_2d<f32>, t2 : texture_2d<f32>, s : sampler, coords : vec2<f32>) -> vec4<f32> {
  return sample(t1, s, coords) + sample(t2, s, coords);
}

fn main() -> vec4<f32> {
  return f(gt1, gt2, gs, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn sample(t_s : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t_s, placeholder_sampler, coords);
}

fn f(t1_s : texture_2d<f32>, t2_s : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return (sample(t1_s, coords) + sample(t2_s, coords));
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt1_gs : texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt2_gs : texture_2d<f32>;

fn main() -> vec4<f32> {
  return f(gt1_gs, gt2_gs, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, TwoFunctionsTwoSamplersDiamond) {
  auto* src = R"(
@group(0) @binding(0) var gt : texture_2d<f32>;

@group(0) @binding(1) var gs1 : sampler;

@group(0) @binding(2) var gs2 : sampler;

fn sample(t : texture_2d<f32>, s : sampler, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t, s, coords);
}

fn f(t : texture_2d<f32>, s1 : sampler, s2 : sampler, coords : vec2<f32>) -> vec4<f32> {
  return sample(t, s1, coords) + sample(t, s2, coords);
}

fn main() -> vec4<f32> {
  return f(gt, gs1, gs2, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn sample(t_s : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t_s, placeholder_sampler, coords);
}

fn f(t_s1 : texture_2d<f32>, t_s2 : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return (sample(t_s1, coords) + sample(t_s2, coords));
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt_gs1 : texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt_gs2 : texture_2d<f32>;

fn main() -> vec4<f32> {
  return f(gt_gs1, gt_gs2, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, GlobalTextureLocalSampler) {
  auto* src = R"(
@group(0) @binding(0) var gt : texture_2d<f32>;

@group(0) @binding(1) var gs1 : sampler;

@group(0) @binding(2) var gs2 : sampler;

fn f(s1 : sampler, s2 : sampler, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(gt, s1, coords) + textureSample(gt, s2, coords);
}

fn main() -> vec4<f32> {
  return f(gs1, gs2, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn f(gt_s1 : texture_2d<f32>, gt_s2 : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return (textureSample(gt_s1, placeholder_sampler, coords) + textureSample(gt_s2, placeholder_sampler, coords));
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt_gs1 : texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt_gs2 : texture_2d<f32>;

fn main() -> vec4<f32> {
  return f(gt_gs1, gt_gs2, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, LocalTextureGlobalSampler) {
  auto* src = R"(
@group(0) @binding(0) var gt1 : texture_2d<f32>;

@group(0) @binding(1) var gt2 : texture_2d<f32>;

@group(0) @binding(2) var gs : sampler;

fn f(t1 : texture_2d<f32>, t2 : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return textureSample(t1, gs, coords) + textureSample(t2, gs, coords);
}

fn main() -> vec4<f32> {
  return f(gt1, gt2, vec2<f32>(1.0, 2.0));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn f(t1_gs : texture_2d<f32>, t2_gs : texture_2d<f32>, coords : vec2<f32>) -> vec4<f32> {
  return (textureSample(t1_gs, placeholder_sampler, coords) + textureSample(t2_gs, placeholder_sampler, coords));
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt1_gs : texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt2_gs : texture_2d<f32>;

fn main() -> vec4<f32> {
  return f(gt1_gs, gt2_gs, vec2<f32>(1.0, 2.0));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, TextureLoadNoSampler) {
  auto* src = R"(
@group(0) @binding(0) var gt : texture_2d<f32>;

fn f(t : texture_2d<f32>, coords : vec2<i32>) -> vec4<f32> {
  return textureLoad(t, coords, 0);
}

fn main() -> vec4<f32> {
  return f(gt, vec2<i32>(1, 2));
}
)";
  auto* expect = R"(
fn f(t_1 : texture_2d<f32>, coords : vec2<i32>) -> vec4<f32> {
  return textureLoad(t_1, coords, 0);
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt_1 : texture_2d<f32>;

fn main() -> vec4<f32> {
  return f(gt_1, vec2<i32>(1, 2));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, TextureSampleCompare) {
  auto* src = R"(
@group(0) @binding(0) var gt : texture_depth_2d;

@group(0) @binding(1) var gs : sampler_comparison;

fn main() -> vec4<f32> {
  return vec4<f32>(textureSampleCompare(gt, gs, vec2<f32>(1.0, 2.0), 0.5));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt_gs : texture_depth_2d;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_comparison_sampler : sampler_comparison;

fn main() -> vec4<f32> {
  return vec4<f32>(textureSampleCompare(gt_gs, placeholder_comparison_sampler, vec2<f32>(1.0, 2.0), 0.5));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, TextureSampleCompareInAFunction) {
  auto* src = R"(
@group(0) @binding(0) var gt : texture_depth_2d;

@group(0) @binding(1) var gs : sampler_comparison;

fn f(t : texture_depth_2d, s : sampler_comparison, coords : vec2<f32>) -> f32 {
  return textureSampleCompare(t, s, coords, 5.0f);
}

fn main() -> vec4<f32> {
  return vec4<f32>(f(gt, gs, vec2<f32>(1.0, 2.0)));
}
)";
  auto* expect = R"(
@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_comparison_sampler : sampler_comparison;

fn f(t_s : texture_depth_2d, coords : vec2<f32>) -> f32 {
  return textureSampleCompare(t_s, placeholder_comparison_sampler, coords, 5.0);
}

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt_gs : texture_depth_2d;

fn main() -> vec4<f32> {
  return vec4<f32>(f(gt_gs, vec2<f32>(1.0, 2.0)));
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CombineSamplersTest, BindingPointCollision) {
  auto* src = R"(
@group(1) @binding(0) var gt : texture_2d<f32>;

@group(1) @binding(1) var gs : sampler;

@group(0) @binding(0) var<uniform> gcoords : vec2<f32>;

fn main() -> vec4<f32> {
  return textureSample(gt, gs, gcoords);
}
)";
  auto* expect = R"(
@group(0) @binding(0) var<uniform> gcoords : vec2<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var gt_gs : texture_2d<f32>;

@group(0) @binding(0) @internal(disable_validation__binding_point_collision) var placeholder_sampler : sampler;

fn main() -> vec4<f32> {
  return textureSample(gt_gs, placeholder_sampler, gcoords);
}
)";

  DataMap data;
  data.Add<CombineSamplers::BindingInfo>(CombineSamplers::BindingMap());
  auto got = Run<CombineSamplers>(src, data);

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
