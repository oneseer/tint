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

#include "src/ast/intrinsic_texture_helper_test.h"
#include "src/writer/msl/test_helper.h"

namespace tint {
namespace writer {
namespace msl {
namespace {

std::string expected_texture_overload(ast::intrinsic::test::Case::ID overload) {
  using ID = ast::intrinsic::test::Case::ID;
  switch (overload) {
    case ID::kDimensions1d:
    case ID::kDimensionsStorageRO1d:
    case ID::kDimensionsStorageWO1d:
      return R"(int(texture.get_width()))";
    case ID::kDimensions2d:
    case ID::kDimensions2dArray:
    case ID::kDimensionsMultisampled2d:
    case ID::kDimensionsDepth2d:
    case ID::kDimensionsDepth2dArray:
    case ID::kDimensionsStorageRO2d:
    case ID::kDimensionsStorageRO2dArray:
    case ID::kDimensionsStorageWO2d:
    case ID::kDimensionsStorageWO2dArray:
      return R"(int2(texture.get_width(), texture.get_height()))";
    case ID::kDimensions3d:
    case ID::kDimensionsStorageRO3d:
    case ID::kDimensionsStorageWO3d:
      return R"(int3(texture.get_width(), texture.get_height(), texture.get_depth()))";
    case ID::kDimensionsCube:
    case ID::kDimensionsCubeArray:
    case ID::kDimensionsDepthCube:
    case ID::kDimensionsDepthCubeArray:
      return R"(int3(texture.get_width(), texture.get_height(), texture.get_height()))";
    case ID::kDimensions2dLevel:
    case ID::kDimensions2dArrayLevel:
    case ID::kDimensionsDepth2dLevel:
    case ID::kDimensionsDepth2dArrayLevel:
      return R"(int2(texture.get_width(1), texture.get_height(1)))";
    case ID::kDimensions3dLevel:
      return R"(int3(texture.get_width(1), texture.get_height(1), texture.get_depth(1)))";
    case ID::kDimensionsCubeLevel:
    case ID::kDimensionsCubeArrayLevel:
    case ID::kDimensionsDepthCubeLevel:
    case ID::kDimensionsDepthCubeArrayLevel:
      return R"(int3(texture.get_width(1), texture.get_height(1), texture.get_height(1)))";
    case ID::kNumLayers2dArray:
    case ID::kNumLayersCubeArray:
    case ID::kNumLayersDepth2dArray:
    case ID::kNumLayersDepthCubeArray:
    case ID::kNumLayersStorageWO2dArray:
      return R"(int(texture.get_array_size()))";
    case ID::kNumLevels2d:
    case ID::kNumLevels2dArray:
    case ID::kNumLevels3d:
    case ID::kNumLevelsCube:
    case ID::kNumLevelsCubeArray:
    case ID::kNumLevelsDepth2d:
    case ID::kNumLevelsDepth2dArray:
    case ID::kNumLevelsDepthCube:
    case ID::kNumLevelsDepthCubeArray:
      return R"(int(texture.get_num_mip_levels()))";
    case ID::kNumSamplesMultisampled2d:
      return R"(int(texture.get_num_samples()))";
    case ID::kSample1dF32:
      return R"(texture.sample(sampler, 1.0f))";
    case ID::kSample2dF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f)))";
    case ID::kSample2dOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), int2(3, 4)))";
    case ID::kSample2dArrayF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3))";
    case ID::kSample2dArrayOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, int2(4, 5)))";
    case ID::kSample3dF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f)))";
    case ID::kSample3dOffsetF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), int3(4, 5, 6)))";
    case ID::kSampleCubeF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f)))";
    case ID::kSampleCubeArrayF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), 4))";
    case ID::kSampleDepth2dF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f)))";
    case ID::kSampleDepth2dOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), int2(3, 4)))";
    case ID::kSampleDepth2dArrayF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3))";
    case ID::kSampleDepth2dArrayOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, int2(4, 5)))";
    case ID::kSampleDepthCubeF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f)))";
    case ID::kSampleDepthCubeArrayF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), 4))";
    case ID::kSampleBias2dF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), bias(3.0f)))";
    case ID::kSampleBias2dOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), bias(3.0f), int2(4, 5)))";
    case ID::kSampleBias2dArrayF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 4, bias(3.0f)))";
    case ID::kSampleBias2dArrayOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, bias(4.0f), int2(5, 6)))";
    case ID::kSampleBias3dF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), bias(4.0f)))";
    case ID::kSampleBias3dOffsetF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), bias(4.0f), int3(5, 6, 7)))";
    case ID::kSampleBiasCubeF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), bias(4.0f)))";
    case ID::kSampleBiasCubeArrayF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), 3, bias(4.0f)))";
    case ID::kSampleLevel2dF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), level(3.0f)))";
    case ID::kSampleLevel2dOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), level(3.0f), int2(4, 5)))";
    case ID::kSampleLevel2dArrayF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, level(4.0f)))";
    case ID::kSampleLevel2dArrayOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, level(4.0f), int2(5, 6)))";
    case ID::kSampleLevel3dF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), level(4.0f)))";
    case ID::kSampleLevel3dOffsetF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), level(4.0f), int3(5, 6, 7)))";
    case ID::kSampleLevelCubeF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), level(4.0f)))";
    case ID::kSampleLevelCubeArrayF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), 4, level(5.0f)))";
    case ID::kSampleLevelDepth2dF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), level(3)))";
    case ID::kSampleLevelDepth2dOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), level(3), int2(4, 5)))";
    case ID::kSampleLevelDepth2dArrayF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, level(4)))";
    case ID::kSampleLevelDepth2dArrayOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, level(4), int2(5, 6)))";
    case ID::kSampleLevelDepthCubeF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), level(4)))";
    case ID::kSampleLevelDepthCubeArrayF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), 4, level(5)))";
    case ID::kSampleGrad2dF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), gradient2d(float2(3.0f, 4.0f), float2(5.0f, 6.0f))))";
    case ID::kSampleGrad2dOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), gradient2d(float2(3.0f, 4.0f), float2(5.0f, 6.0f)), int2(7, 8)))";
    case ID::kSampleGrad2dArrayF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, gradient2d(float2(4.0f, 5.0f), float2(6.0f, 7.0f))))";
    case ID::kSampleGrad2dArrayOffsetF32:
      return R"(texture.sample(sampler, float2(1.0f, 2.0f), 3, gradient2d(float2(4.0f, 5.0f), float2(6.0f, 7.0f)), int2(8, 9)))";
    case ID::kSampleGrad3dF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), gradient3d(float3(4.0f, 5.0f, 6.0f), float3(7.0f, 8.0f, 9.0f))))";
    case ID::kSampleGrad3dOffsetF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), gradient3d(float3(4.0f, 5.0f, 6.0f), float3(7.0f, 8.0f, 9.0f)), int3(10, 11, 12)))";
    case ID::kSampleGradCubeF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), gradientcube(float3(4.0f, 5.0f, 6.0f), float3(7.0f, 8.0f, 9.0f))))";
    case ID::kSampleGradCubeArrayF32:
      return R"(texture.sample(sampler, float3(1.0f, 2.0f, 3.0f), 4, gradientcube(float3(5.0f, 6.0f, 7.0f), float3(8.0f, 9.0f, 10.0f))))";
    case ID::kSampleCompareDepth2dF32:
      return R"(texture.sample_compare(sampler, float2(1.0f, 2.0f), 3.0f))";
    case ID::kSampleCompareDepth2dOffsetF32:
      return R"(texture.sample_compare(sampler, float2(1.0f, 2.0f), 3.0f, int2(4, 5)))";
    case ID::kSampleCompareDepth2dArrayF32:
      return R"(texture.sample_compare(sampler, float2(1.0f, 2.0f), 4, 3.0f))";
    case ID::kSampleCompareDepth2dArrayOffsetF32:
      return R"(texture.sample_compare(sampler, float2(1.0f, 2.0f), 4, 3.0f, int2(5, 6)))";
    case ID::kSampleCompareDepthCubeF32:
      return R"(texture.sample_compare(sampler, float3(1.0f, 2.0f, 3.0f), 4.0f))";
    case ID::kSampleCompareDepthCubeArrayF32:
      return R"(texture.sample_compare(sampler, float3(1.0f, 2.0f, 3.0f), 4, 5.0f))";
    case ID::kLoad1dLevelF32:
      return R"(texture.read(1, 3))";
    case ID::kLoad1dLevelU32:
      return R"(texture.read(1, 3))";
    case ID::kLoad1dLevelI32:
      return R"(texture.read(1, 3))";
    case ID::kLoad2dLevelF32:
      return R"(texture.read(int2(1, 2), 3))";
    case ID::kLoad2dLevelU32:
      return R"(texture.read(int2(1, 2), 3))";
    case ID::kLoad2dLevelI32:
      return R"(texture.read(int2(1, 2), 3))";
    case ID::kLoad2dArrayLevelF32:
      return R"(texture.read(int2(1, 2), 3, 4))";
    case ID::kLoad2dArrayLevelU32:
      return R"(texture.read(int2(1, 2), 3, 4))";
    case ID::kLoad2dArrayLevelI32:
      return R"(texture.read(int2(1, 2), 3, 4))";
    case ID::kLoad3dLevelF32:
      return R"(texture.read(int3(1, 2, 3), 4))";
    case ID::kLoad3dLevelU32:
      return R"(texture.read(int3(1, 2, 3), 4))";
    case ID::kLoad3dLevelI32:
      return R"(texture.read(int3(1, 2, 3), 4))";
    case ID::kLoadMultisampled2dF32:
      return R"(texture.read(int2(1, 2), 3))";
    case ID::kLoadMultisampled2dU32:
      return R"(texture.read(int2(1, 2), 3))";
    case ID::kLoadMultisampled2dI32:
      return R"(texture.read(int2(1, 2), 3))";
    case ID::kLoadDepth2dLevelF32:
      return R"(texture.read(int2(1, 2), 3))";
    case ID::kLoadDepth2dArrayLevelF32:
      return R"(texture.read(int2(1, 2), 3, 4))";
    case ID::kLoadStorageRO1dRgba32float:
      return R"(texture.read(1))";
    case ID::kLoadStorageRO2dRgba8unorm:
    case ID::kLoadStorageRO2dRgba8snorm:
    case ID::kLoadStorageRO2dRgba8uint:
    case ID::kLoadStorageRO2dRgba8sint:
    case ID::kLoadStorageRO2dRgba16uint:
    case ID::kLoadStorageRO2dRgba16sint:
    case ID::kLoadStorageRO2dRgba16float:
    case ID::kLoadStorageRO2dR32uint:
    case ID::kLoadStorageRO2dR32sint:
    case ID::kLoadStorageRO2dR32float:
    case ID::kLoadStorageRO2dRg32uint:
    case ID::kLoadStorageRO2dRg32sint:
    case ID::kLoadStorageRO2dRg32float:
    case ID::kLoadStorageRO2dRgba32uint:
    case ID::kLoadStorageRO2dRgba32sint:
    case ID::kLoadStorageRO2dRgba32float:
      return R"(texture.read(int2(1, 2)))";
    case ID::kLoadStorageRO2dArrayRgba32float:
      return R"(texture.read(int2(1, 2), 3))";
    case ID::kLoadStorageRO3dRgba32float:
      return R"(texture.read(int3(1, 2, 3)))";
    case ID::kStoreWO1dRgba32float:
      return R"(texture.write(float4(2.0f, 3.0f, 4.0f, 5.0f), 1))";
    case ID::kStoreWO2dRgba32float:
      return R"(texture.write(float4(3.0f, 4.0f, 5.0f, 6.0f), int2(1, 2)))";
    case ID::kStoreWO2dArrayRgba32float:
      return R"(texture.write(float4(4.0f, 5.0f, 6.0f, 7.0f), int2(1, 2), 3))";
    case ID::kStoreWO3dRgba32float:
      return R"(texture.write(float4(4.0f, 5.0f, 6.0f, 7.0f), int3(1, 2, 3)))";
  }
  return "<unmatched texture overload>";
}  // NOLINT - Ignore the length of this function

class MslGeneratorIntrinsicTextureTest
    : public TestParamHelper<std::unique_ptr<ast::intrinsic::test::Case>> {};

TEST_P(MslGeneratorIntrinsicTextureTest, Call) {
  auto& param = GetParam();

  auto* call = param->build(this).call;

  GeneratorImpl& gen = Build();

  ASSERT_TRUE(gen.EmitExpression(call)) << gen.error();

  auto expected = expected_texture_overload(param->id);
  EXPECT_EQ(expected, gen.result());
}

INSTANTIATE_TEST_SUITE_P(
    MslGeneratorIntrinsicTextureTest,
    MslGeneratorIntrinsicTextureTest,
    testing::ValuesIn(ast::intrinsic::test::Case::ValidCases()));

}  // namespace
}  // namespace msl
}  // namespace writer
}  // namespace tint
