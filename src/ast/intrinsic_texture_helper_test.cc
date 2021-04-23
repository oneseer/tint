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

#include "src/ast/call_statement.h"
#include "src/sem/access_control_type.h"
#include "src/sem/depth_texture_type.h"
#include "src/sem/multisampled_texture_type.h"
#include "src/sem/sampled_texture_type.h"

namespace tint {
namespace ast {
namespace intrinsic {
namespace test {

using u32 = ProgramBuilder::u32;
using i32 = ProgramBuilder::i32;
using f32 = ProgramBuilder::f32;

Case::Case(ID ident, tint::sem::IntrinsicType intr, char const* desc)
    : id(ident), description(desc), intrinsic(intr) {}
Case::Case(const Case&) = default;
Case::~Case() = default;

TextureOverloadCase::TextureOverloadCase(
    ID ident,
    sem::IntrinsicType intr,
    const char* desc,
    TextureKind tk,
    ast::SamplerKind sk,
    ast::TextureDimension dims,
    TextureDataType datatype,
    std::function<ExpressionList(ProgramBuilder*)> a)
    : Case(ident, intr, desc),
      texture_kind(tk),
      sampler_kind(sk),
      texture_dimension(dims),
      texture_data_type(datatype),
      args(std::move(a)) {}
TextureOverloadCase::TextureOverloadCase(
    ID ident,
    sem::IntrinsicType intr,
    const char* desc,
    TextureKind tk,
    ast::TextureDimension dims,
    TextureDataType datatype,
    std::function<ExpressionList(ProgramBuilder*)> a)
    : Case(ident, intr, desc),
      texture_kind(tk),
      texture_dimension(dims),
      texture_data_type(datatype),
      args(std::move(a)) {}
TextureOverloadCase::TextureOverloadCase(
    ID ident,
    sem::IntrinsicType intr,
    const char* desc,
    AccessControl::Access access,
    ast::ImageFormat i,
    ast::TextureDimension dims,
    TextureDataType datatype,
    std::function<ExpressionList(ProgramBuilder*)> a)
    : Case(ident, intr, desc),
      texture_kind(TextureKind::kStorage),
      access_control(access),
      image_format(i),
      texture_dimension(dims),
      texture_data_type(datatype),
      args(std::move(a)) {}
TextureOverloadCase::TextureOverloadCase(const TextureOverloadCase&) = default;
TextureOverloadCase::~TextureOverloadCase() = default;

std::ostream& operator<<(std::ostream& out, const TextureKind& kind) {
  switch (kind) {
    case TextureKind::kRegular:
      out << "regular";
      break;
    case TextureKind::kDepth:
      out << "depth";
      break;
    case TextureKind::kMultisampled:
      out << "multisampled";
      break;
    case TextureKind::kStorage:
      out << "storage";
      break;
  }
  return out;
}

std::ostream& operator<<(std::ostream& out, const TextureDataType& ty) {
  switch (ty) {
    case TextureDataType::kF32:
      out << "f32";
      break;
    case TextureDataType::kU32:
      out << "u32";
      break;
    case TextureDataType::kI32:
      out << "i32";
      break;
  }
  return out;
}

std::ostream& operator<<(std::ostream& out, const TextureOverloadCase& data) {
  out << "TextureOverloadCase " << static_cast<int>(data.id) << "\n";
  out << data.description << "\n";
  out << "texture_kind:      " << data.texture_kind << "\n";
  out << "sampler_kind:      ";
  if (data.texture_kind != TextureKind::kStorage) {
    out << data.sampler_kind;
  } else {
    out << "<unused>";
  }
  out << "\n";
  out << "access_control:    " << data.access_control << "\n";
  out << "image_format:      " << data.image_format << "\n";
  out << "texture_dimension: " << data.texture_dimension << "\n";
  out << "texture_data_type: " << data.texture_data_type << "\n";
  return out;
}

TextureOverloadCase::Built TextureOverloadCase::build(ProgramBuilder* b) const {
  Built out;

  typ::Type datatype;
  switch (texture_data_type) {
    case ast::intrinsic::test::TextureDataType::kF32:
      datatype = b->ty.f32();
      break;
    case ast::intrinsic::test::TextureDataType::kU32:
      datatype = b->ty.u32();
      break;
    case ast::intrinsic::test::TextureDataType::kI32:
      datatype = b->ty.i32();
      break;
  }

  switch (texture_kind) {
    case ast::intrinsic::test::TextureKind::kRegular:
      out.texture = b->Global(
          "texture", b->ty.sampled_texture(texture_dimension, datatype),
          ast::StorageClass::kUniformConstant, nullptr,
          {
              b->create<ast::GroupDecoration>(0),
              b->create<ast::BindingDecoration>(0),
          });
      break;

    case ast::intrinsic::test::TextureKind::kDepth:
      out.texture = b->Global("texture", b->ty.depth_texture(texture_dimension),
                              ast::StorageClass::kUniformConstant, nullptr,
                              {
                                  b->create<ast::GroupDecoration>(0),
                                  b->create<ast::BindingDecoration>(0),
                              });
      break;

    case ast::intrinsic::test::TextureKind::kMultisampled:
      out.texture = b->Global(
          "texture", b->ty.multisampled_texture(texture_dimension, datatype),
          ast::StorageClass::kUniformConstant, nullptr,
          {
              b->create<ast::GroupDecoration>(0),
              b->create<ast::BindingDecoration>(0),
          });
      break;

    case ast::intrinsic::test::TextureKind::kStorage: {
      auto st = b->ty.storage_texture(texture_dimension, image_format);
      auto ac = b->ty.access(access_control, st);
      out.texture =
          b->Global("texture", ac, ast::StorageClass::kUniformConstant, nullptr,
                    {
                        b->create<ast::GroupDecoration>(0),
                        b->create<ast::BindingDecoration>(0),
                    });
      break;
    }
  }

  out.sampler = b->Global("sampler", b->ty.sampler(sampler_kind),
                          ast::StorageClass::kUniformConstant, nullptr,
                          {
                              b->create<ast::GroupDecoration>(0),
                              b->create<ast::BindingDecoration>(1),
                          });

  auto* function = sem::str(intrinsic);

  out.call = b->Call(function, args(b));

  b->Func("main", {}, b->ty.void_(), {b->create<ast::CallStatement>(out.call)},
          {b->Stage(ast::PipelineStage::kFragment)});

  return out;
}

Case::List Case::ValidCases() {
  return {
      std::make_unique<TextureOverloadCase>(
          ID::kDimensions1d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_1d<f32>) -> i32",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k1d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensions2d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_2d<f32>) -> vec2<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensions2dLevel, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_2d<f32>,\n"
          "                  level : i32) -> vec2<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensions2dArray, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_2d_array<f32>) -> vec2<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensions2dArrayLevel, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_2d_array<f32>,\n"
          "                  level : i32) -> vec2<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensions3d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_3d<f32>) -> vec3<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensions3dLevel, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_3d<f32>,\n"
          "                  level : i32) -> vec3<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsCube, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_cube<f32>) -> vec3<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsCubeLevel, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_cube<f32>,\n"
          "                  level : i32) -> vec3<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsCubeArray, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_cube_array<f32>) -> vec3<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsCubeArrayLevel, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_cube_array<f32>,\n"
          "                  level : i32) -> vec3<i32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsMultisampled2d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_multisampled_2d<f32>)-> vec2<i32>",
          TextureKind::kMultisampled, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsDepth2d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_depth_2d) -> vec2<i32>",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsDepth2dLevel, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_depth_2d,\n"
          "                  level : i32) -> vec2<i32>",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsDepth2dArray, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_depth_2d_array) -> vec2<i32>",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsDepth2dArrayLevel,
          sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_depth_2d_array,\n"
          "                  level : i32) -> vec2<i32>",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsDepthCube, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_depth_cube) -> vec3<i32>",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsDepthCubeLevel, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_depth_cube,\n"
          "                  level : i32) -> vec3<i32>",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsDepthCubeArray, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_depth_cube_array) -> vec3<i32>",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsDepthCubeArrayLevel,
          sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t     : texture_depth_cube_array,\n"
          "                  level : i32) -> vec3<i32>",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture", 1); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsStorageRO1d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_storage_1d<rgba32float>) -> i32",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k1d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsStorageRO2d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_storage_2d<rgba32float>) -> "
          "vec2<i32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsStorageRO2dArray,
          sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_storage_2d_array<rgba32float>) -> "
          "vec2<i32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsStorageRO3d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_storage_3d<rgba32float>) -> "
          "vec3<i32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsStorageWO1d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_storage_1d<rgba32float>) -> i32",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k1d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsStorageWO2d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_storage_2d<rgba32float>) -> "
          "vec2<i32>",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsStorageWO2dArray,
          sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_storage_2d_array<rgba32float>) -> "
          "vec2<i32>",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kDimensionsStorageWO3d, sem::IntrinsicType::kTextureDimensions,
          "textureDimensions(t : texture_storage_3d<rgba32float>) -> "
          "vec3<i32>",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLayers2dArray, sem::IntrinsicType::kTextureNumLayers,
          "textureNumLayers(t : texture_2d_array<f32>) -> i32",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLayersCubeArray, sem::IntrinsicType::kTextureNumLayers,
          "textureNumLayers(t : texture_cube_array<f32>) -> i32",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLayersDepth2dArray, sem::IntrinsicType::kTextureNumLayers,
          "textureNumLayers(t : texture_depth_2d_array) -> i32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLayersDepthCubeArray, sem::IntrinsicType::kTextureNumLayers,
          "textureNumLayers(t : texture_depth_cube_array) -> i32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLayersStorageWO2dArray, sem::IntrinsicType::kTextureNumLayers,
          "textureNumLayers(t : texture_storage_2d_array<rgba32float>) -> i32",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevels2d, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_2d<f32>) -> i32", TextureKind::kRegular,
          ast::SamplerKind::kSampler, ast::TextureDimension::k2d,
          TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevels2dArray, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_2d_array<f32>) -> i32",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevels3d, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_3d<f32>) -> i32", TextureKind::kRegular,
          ast::SamplerKind::kSampler, ast::TextureDimension::k3d,
          TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevelsCube, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_cube<f32>) -> i32",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevelsCubeArray, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_cube_array<f32>) -> i32",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevelsDepth2d, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_depth_2d) -> i32", TextureKind::kDepth,
          ast::SamplerKind::kSampler, ast::TextureDimension::k2d,
          TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevelsDepth2dArray, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_depth_2d_array) -> i32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevelsDepthCube, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_depth_cube) -> i32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumLevelsDepthCubeArray, sem::IntrinsicType::kTextureNumLevels,
          "textureNumLevels(t : texture_depth_cube_array) -> i32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kNumSamplesMultisampled2d, sem::IntrinsicType::kTextureNumSamples,
          "textureNumSamples(t : texture_multisampled_2d<f32>) -> i32",
          TextureKind::kMultisampled, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) { return b->ExprList("texture"); }),
      std::make_unique<TextureOverloadCase>(
          ID::kSample1dF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_1d<f32>,\n"
          "              s      : sampler,\n"
          "              coords : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k1d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",  // t
                               "sampler",  // s
                               1.0f);      // coords
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSample2dF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_2d<f32>,\n"
          "              s      : sampler,\n"
          "              coords : vec2<f32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                // t
                               "sampler",                // s
                               b->vec2<f32>(1.f, 2.f));  // coords
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSample2dOffsetF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_2d<f32>,\n"
          "              s      : sampler,\n"
          "              coords : vec2<f32>\n"
          "              offset : vec2<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               b->vec2<i32>(3, 4));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSample2dArrayF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t           : texture_2d_array<f32>,\n"
          "              s           : sampler,\n"
          "              coords      : vec2<f32>,\n"
          "              array_index : i32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3);                      // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSample2dArrayOffsetF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t           : texture_2d_array<f32>,\n"
          "              s           : sampler,\n"
          "              coords      : vec2<f32>,\n"
          "              array_index : i32\n"
          "              offset      : vec2<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // array_index
                               b->vec2<i32>(4, 5));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSample3dF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_3d<f32>,\n"
          "              s      : sampler,\n"
          "              coords : vec3<f32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                     // t
                               "sampler",                     // s
                               b->vec3<f32>(1.f, 2.f, 3.f));  // coords
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSample3dOffsetF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_3d<f32>,\n"
          "              s      : sampler,\n"
          "              coords : vec3<f32>\n"
          "              offset : vec3<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               b->vec3<i32>(4, 5, 6));       // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleCubeF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_cube<f32>,\n"
          "              s      : sampler,\n"
          "              coords : vec3<f32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                     // t
                               "sampler",                     // s
                               b->vec3<f32>(1.f, 2.f, 3.f));  // coords
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleCubeArrayF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t           : texture_cube_array<f32>,\n"
          "              s           : sampler,\n"
          "              coords      : vec3<f32>,\n"
          "              array_index : i32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4);                           // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleDepth2dF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_depth_2d,\n"
          "              s      : sampler,\n"
          "              coords : vec2<f32>) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                // t
                               "sampler",                // s
                               b->vec2<f32>(1.f, 2.f));  // coords
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleDepth2dOffsetF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_depth_2d,\n"
          "              s      : sampler,\n"
          "              coords : vec2<f32>\n"
          "              offset : vec2<i32>) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               b->vec2<i32>(3, 4));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleDepth2dArrayF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t           : texture_depth_2d_array,\n"
          "              s           : sampler,\n"
          "              coords      : vec2<f32>,\n"
          "              array_index : i32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3);                      // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleDepth2dArrayOffsetF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t           : texture_depth_2d_array,\n"
          "              s           : sampler,\n"
          "              coords      : vec2<f32>,\n"
          "              array_index : i32\n"
          "              offset      : vec2<i32>) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // array_index
                               b->vec2<i32>(4, 5));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleDepthCubeF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t      : texture_depth_cube,\n"
          "              s      : sampler,\n"
          "              coords : vec3<f32>) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                     // t
                               "sampler",                     // s
                               b->vec3<f32>(1.f, 2.f, 3.f));  // coords
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleDepthCubeArrayF32, sem::IntrinsicType::kTextureSample,
          "textureSample(t           : texture_depth_cube_array,\n"
          "              s           : sampler,\n"
          "              coords      : vec3<f32>,\n"
          "              array_index : i32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4);                           // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleBias2dF32, sem::IntrinsicType::kTextureSampleBias,
          "textureSampleBias(t      : texture_2d<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec2<f32>,\n"
          "                  bias   : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3.f);                    // bias
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleBias2dOffsetF32, sem::IntrinsicType::kTextureSampleBias,
          "textureSampleBias(t      : texture_2d<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec2<f32>,\n"
          "                  bias   : f32,\n"
          "                  offset : vec2<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3.f,                     // bias
                               b->vec2<i32>(4, 5));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleBias2dArrayF32, sem::IntrinsicType::kTextureSampleBias,
          "textureSampleBias(t           : texture_2d_array<f32>,\n"
          "                  s           : sampler,\n"
          "                  coords      : vec2<f32>,\n"
          "                  array_index : i32,\n"
          "                  bias        : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               4,                       // array_index
                               3.f);                    // bias
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleBias2dArrayOffsetF32,
          sem::IntrinsicType::kTextureSampleBias,
          "textureSampleBias(t           : texture_2d_array<f32>,\n"
          "                  s           : sampler,\n"
          "                  coords      : vec2<f32>,\n"
          "                  array_index : i32,\n"
          "                  bias        : f32,\n"
          "                  offset      : vec2<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // array_index
                               4.f,                     // bias
                               b->vec2<i32>(5, 6));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleBias3dF32, sem::IntrinsicType::kTextureSampleBias,
          "textureSampleBias(t      : texture_3d<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec3<f32>,\n"
          "                  bias   : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4.f);                         // bias
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleBias3dOffsetF32, sem::IntrinsicType::kTextureSampleBias,
          "textureSampleBias(t      : texture_3d<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec3<f32>,\n"
          "                  bias   : f32,\n"
          "                  offset : vec3<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4.f,                          // bias
                               b->vec3<i32>(5, 6, 7));       // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleBiasCubeF32, sem::IntrinsicType::kTextureSampleBias,
          "textureSampleBias(t      : texture_cube<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec3<f32>,\n"
          "                  bias   : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4.f);                         // bias
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleBiasCubeArrayF32, sem::IntrinsicType::kTextureSampleBias,
          "textureSampleBias(t           : texture_cube_array<f32>,\n"
          "                  s           : sampler,\n"
          "                  coords      : vec3<f32>,\n"
          "                  array_index : i32,\n"
          "                  bias        : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               3,                            // array_index
                               4.f);                         // bias
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevel2dF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t      : texture_2d<f32>,\n"
          "                   s      : sampler,\n"
          "                   coords : vec2<f32>,\n"
          "                   level  : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3.f);                    // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevel2dOffsetF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t      : texture_2d<f32>,\n"
          "                   s      : sampler,\n"
          "                   coords : vec2<f32>,\n"
          "                   level  : f32,\n"
          "                   offset : vec2<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3.f,                     // level
                               b->vec2<i32>(4, 5));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevel2dArrayF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t           : texture_2d_array<f32>,\n"
          "                   s           : sampler,\n"
          "                   coords      : vec2<f32>,\n"
          "                   array_index : i32,\n"
          "                   level       : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // array_index
                               4.f);                    // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevel2dArrayOffsetF32,
          sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t           : texture_2d_array<f32>,\n"
          "                   s           : sampler,\n"
          "                   coords      : vec2<f32>,\n"
          "                   array_index : i32,\n"
          "                   level       : f32,\n"
          "                   offset      : vec2<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // array_index
                               4.f,                     // level
                               b->vec2<i32>(5, 6));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevel3dF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t      : texture_3d<f32>,\n"
          "                   s      : sampler,\n"
          "                   coords : vec3<f32>,\n"
          "                   level  : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4.f);                         // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevel3dOffsetF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t      : texture_3d<f32>,\n"
          "                   s      : sampler,\n"
          "                   coords : vec3<f32>,\n"
          "                   level  : f32,\n"
          "                   offset : vec3<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4.f,                          // level
                               b->vec3<i32>(5, 6, 7));       // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevelCubeF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t      : texture_cube<f32>,\n"
          "                   s      : sampler,\n"
          "                   coords : vec3<f32>,\n"
          "                   level  : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4.f);                         // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevelCubeArrayF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t           : texture_cube_array<f32>,\n"
          "                   s           : sampler,\n"
          "                   coords      : vec3<f32>,\n"
          "                   array_index : i32,\n"
          "                   level       : f32) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4,                            // array_index
                               5.f);                         // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevelDepth2dF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t      : texture_depth_2d,\n"
          "                   s      : sampler,\n"
          "                   coords : vec2<f32>,\n"
          "                   level  : i32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3);                      // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevelDepth2dOffsetF32,
          sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t      : texture_depth_2d,\n"
          "                   s      : sampler,\n"
          "                   coords : vec2<f32>,\n"
          "                   level  : i32,\n"
          "                   offset : vec2<i32>) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // level
                               b->vec2<i32>(4, 5));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevelDepth2dArrayF32,
          sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t           : texture_depth_2d_array,\n"
          "                   s           : sampler,\n"
          "                   coords      : vec2<f32>,\n"
          "                   array_index : i32,\n"
          "                   level       : i32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // array_index
                               4);                      // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevelDepth2dArrayOffsetF32,
          sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t           : texture_depth_2d_array,\n"
          "                   s           : sampler,\n"
          "                   coords      : vec2<f32>,\n"
          "                   array_index : i32,\n"
          "                   level       : i32,\n"
          "                   offset      : vec2<i32>) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // array_index
                               4,                       // level
                               b->vec2<i32>(5, 6));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevelDepthCubeF32, sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t      : texture_depth_cube,\n"
          "                   s      : sampler,\n"
          "                   coords : vec3<f32>,\n"
          "                   level  : i32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4);                           // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleLevelDepthCubeArrayF32,
          sem::IntrinsicType::kTextureSampleLevel,
          "textureSampleLevel(t           : texture_depth_cube_array,\n"
          "                   s           : sampler,\n"
          "                   coords      : vec3<f32>,\n"
          "                   array_index : i32,\n"
          "                   level       : i32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4,                            // array_index
                               5);                           // level
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleGrad2dF32, sem::IntrinsicType::kTextureSampleGrad,
          "textureSampleGrad(t      : texture_2d<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec2<f32>\n"
          "                  ddx    : vec2<f32>,\n"
          "                  ddy    : vec2<f32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                  // t
                               "sampler",                  // s
                               b->vec2<f32>(1.0f, 2.0f),   // coords
                               b->vec2<f32>(3.0f, 4.0f),   // ddx
                               b->vec2<f32>(5.0f, 6.0f));  // ddy
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleGrad2dOffsetF32, sem::IntrinsicType::kTextureSampleGrad,
          "textureSampleGrad(t      : texture_2d<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec2<f32>,\n"
          "                  ddx    : vec2<f32>,\n"
          "                  ddy    : vec2<f32>,\n"
          "                  offset : vec2<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               b->vec2<f32>(3.f, 4.f),  // ddx
                               b->vec2<f32>(5.f, 6.f),  // ddy
                               b->vec2<i32>(7, 8));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleGrad2dArrayF32, sem::IntrinsicType::kTextureSampleGrad,
          "textureSampleGrad(t           : texture_2d_array<f32>,\n"
          "                  s           : sampler,\n"
          "                  coords      : vec2<f32>,\n"
          "                  array_index : i32,\n"
          "                  ddx         : vec2<f32>,\n"
          "                  ddy         : vec2<f32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                // t
                               "sampler",                // s
                               b->vec2<f32>(1.f, 2.f),   // coords
                               3,                        // array_index
                               b->vec2<f32>(4.f, 5.f),   // ddx
                               b->vec2<f32>(6.f, 7.f));  // ddy
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleGrad2dArrayOffsetF32,
          sem::IntrinsicType::kTextureSampleGrad,
          "textureSampleGrad(t           : texture_2d_array<f32>,\n"
          "                  s           : sampler,\n"
          "                  coords      : vec2<f32>,\n"
          "                  array_index : i32,\n"
          "                  ddx         : vec2<f32>,\n"
          "                  ddy         : vec2<f32>,\n"
          "                  offset      : vec2<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3,                       // array_index
                               b->vec2<f32>(4.f, 5.f),  // ddx
                               b->vec2<f32>(6.f, 7.f),  // ddy
                               b->vec2<i32>(8, 9));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleGrad3dF32, sem::IntrinsicType::kTextureSampleGrad,
          "textureSampleGrad(t      : texture_3d<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec3<f32>,\n"
          "                  ddx    : vec3<f32>,\n"
          "                  ddy    : vec3<f32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                     // t
                               "sampler",                     // s
                               b->vec3<f32>(1.f, 2.f, 3.f),   // coords
                               b->vec3<f32>(4.f, 5.f, 6.f),   // ddx
                               b->vec3<f32>(7.f, 8.f, 9.f));  // ddy
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleGrad3dOffsetF32, sem::IntrinsicType::kTextureSampleGrad,
          "textureSampleGrad(t      : texture_3d<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec3<f32>,\n"
          "                  ddx    : vec3<f32>,\n"
          "                  ddy    : vec3<f32>,\n"
          "                  offset : vec3<i32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               b->vec3<f32>(4.f, 5.f, 6.f),  // ddx
                               b->vec3<f32>(7.f, 8.f, 9.f),  // ddy
                               b->vec3<i32>(10, 11, 12));    // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleGradCubeF32, sem::IntrinsicType::kTextureSampleGrad,
          "textureSampleGrad(t      : texture_cube<f32>,\n"
          "                  s      : sampler,\n"
          "                  coords : vec3<f32>,\n"
          "                  ddx    : vec3<f32>,\n"
          "                  ddy    : vec3<f32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                     // t
                               "sampler",                     // s
                               b->vec3<f32>(1.f, 2.f, 3.f),   // coords
                               b->vec3<f32>(4.f, 5.f, 6.f),   // ddx
                               b->vec3<f32>(7.f, 8.f, 9.f));  // ddy
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleGradCubeArrayF32, sem::IntrinsicType::kTextureSampleGrad,
          "textureSampleGrad(t           : texture_cube_array<f32>,\n"
          "                  s           : sampler,\n"
          "                  coords      : vec3<f32>,\n"
          "                  array_index : i32,\n"
          "                  ddx         : vec3<f32>,\n"
          "                  ddy         : vec3<f32>) -> vec4<f32>",
          TextureKind::kRegular, ast::SamplerKind::kSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                      // t
                               "sampler",                      // s
                               b->vec3<f32>(1.f, 2.f, 3.f),    // coords
                               4,                              // array_index
                               b->vec3<f32>(5.f, 6.f, 7.f),    // ddx
                               b->vec3<f32>(8.f, 9.f, 10.f));  // ddy
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleCompareDepth2dF32,
          sem::IntrinsicType::kTextureSampleCompare,
          "textureSampleCompare(t         : texture_depth_2d,\n"
          "                     s         : sampler_comparison,\n"
          "                     coords    : vec2<f32>,\n"
          "                     depth_ref : f32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kComparisonSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3.f);                    // depth_ref
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleCompareDepth2dOffsetF32,
          sem::IntrinsicType::kTextureSampleCompare,
          "textureSampleCompare(t         : texture_depth_2d,\n"
          "                     s         : sampler_comparison,\n"
          "                     coords    : vec2<f32>,\n"
          "                     depth_ref : f32,\n"
          "                     offset    : vec2<i32>) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kComparisonSampler,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               3.f,                     // depth_ref
                               b->vec2<i32>(4, 5));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleCompareDepth2dArrayF32,
          sem::IntrinsicType::kTextureSampleCompare,
          "textureSampleCompare(t           : texture_depth_2d_array,\n"
          "                     s           : sampler_comparison,\n"
          "                     coords      : vec2<f32>,\n"
          "                     array_index : i32,\n"
          "                     depth_ref   : f32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kComparisonSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               4,                       // array_index
                               3.f);                    // depth_ref
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleCompareDepth2dArrayOffsetF32,
          sem::IntrinsicType::kTextureSampleCompare,
          "textureSampleCompare(t           : texture_depth_2d_array,\n"
          "                     s           : sampler_comparison,\n"
          "                     coords      : vec2<f32>,\n"
          "                     array_index : i32,\n"
          "                     depth_ref   : f32,\n"
          "                     offset      : vec2<i32>) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kComparisonSampler,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               "sampler",               // s
                               b->vec2<f32>(1.f, 2.f),  // coords
                               4,                       // array_index
                               3.f,                     // depth_ref
                               b->vec2<i32>(5, 6));     // offset
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleCompareDepthCubeF32,
          sem::IntrinsicType::kTextureSampleCompare,
          "textureSampleCompare(t         : texture_depth_cube,\n"
          "                     s         : sampler_comparison,\n"
          "                     coords    : vec3<f32>,\n"
          "                     depth_ref : f32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kComparisonSampler,
          ast::TextureDimension::kCube, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4.f);                         // depth_ref
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kSampleCompareDepthCubeArrayF32,
          sem::IntrinsicType::kTextureSampleCompare,
          "textureSampleCompare(t           : texture_depth_cube_array,\n"
          "                     s           : sampler_comparison,\n"
          "                     coords      : vec3<f32>,\n"
          "                     array_index : i32,\n"
          "                     depth_ref   : f32) -> f32",
          TextureKind::kDepth, ast::SamplerKind::kComparisonSampler,
          ast::TextureDimension::kCubeArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                    // t
                               "sampler",                    // s
                               b->vec3<f32>(1.f, 2.f, 3.f),  // coords
                               4,                            // array_index
                               5.f);                         // depth_ref
          }),
      std::make_unique<TextureOverloadCase>(ID::kLoad1dLevelF32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_1d<f32>,\n"
                                            "            coords : i32,\n"
                                            "            level  : i32) -> "
                                            "vec4<f32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k1d,
                                            TextureDataType::kF32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",  // t
                                                  1,          // coords
                                                  3);         // level
                                            }),
      std::make_unique<TextureOverloadCase>(ID::kLoad1dLevelU32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_1d<u32>,\n"
                                            "            coords : i32,\n"
                                            "            level  : i32) -> "
                                            "vec4<u32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k1d,
                                            TextureDataType::kU32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",  // t
                                                  1,          // coords
                                                  3);         // level
                                            }),
      std::make_unique<TextureOverloadCase>(ID::kLoad1dLevelI32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_1d<i32>,\n"
                                            "            coords : i32,\n"
                                            "            level  : i32) -> "
                                            "vec4<i32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k1d,
                                            TextureDataType::kI32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",  // t
                                                  1,          // coords
                                                  3);         // level
                                            }),
      std::make_unique<TextureOverloadCase>(ID::kLoad2dLevelF32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_2d<f32>,\n"
                                            "            coords : vec2<i32>,\n"
                                            "            level  : i32) -> "
                                            "vec4<f32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k2d,
                                            TextureDataType::kF32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",           // t
                                                  b->vec2<i32>(1, 2),  // coords
                                                  3);                  // level
                                            }),
      std::make_unique<TextureOverloadCase>(ID::kLoad2dLevelU32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_2d<u32>,\n"
                                            "            coords : vec2<i32>,\n"
                                            "            level  : i32) -> "
                                            "vec4<u32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k2d,
                                            TextureDataType::kU32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",           // t
                                                  b->vec2<i32>(1, 2),  // coords
                                                  3);                  // level
                                            }),
      std::make_unique<TextureOverloadCase>(ID::kLoad2dLevelI32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_2d<i32>,\n"
                                            "            coords : vec2<i32>,\n"
                                            "            level  : i32) -> "
                                            "vec4<i32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k2d,
                                            TextureDataType::kI32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",           // t
                                                  b->vec2<i32>(1, 2),  // coords
                                                  3);                  // level
                                            }),
      std::
          make_unique<
              TextureOverloadCase>(ID::kLoad2dArrayLevelF32,
                                   sem::IntrinsicType::kTextureLoad,
                                   "textureLoad(t           : "
                                   "texture_2d_array<f32>,\n"
                                   "            coords      : vec2<i32>,\n"
                                   "            array_index : i32,\n"
                                   "            level       : i32) -> "
                                   "vec4<f32>",
                                   TextureKind::kRegular,
                                   ast::TextureDimension::k2dArray,
                                   TextureDataType::kF32,
                                   [](ProgramBuilder* b) {
                                     return b->ExprList(
                                         "texture",           // t
                                         b->vec2<i32>(1, 2),  // coords
                                         3,                   // array_index
                                         4);                  // level
                                   }),
      std::
          make_unique<
              TextureOverloadCase>(ID::kLoad2dArrayLevelU32,
                                   sem::IntrinsicType::kTextureLoad,
                                   "textureLoad(t           : "
                                   "texture_2d_array<u32>,\n"
                                   "            coords      : vec2<i32>,\n"
                                   "            array_index : i32,\n"
                                   "            level       : i32) -> "
                                   "vec4<u32>",
                                   TextureKind::kRegular,
                                   ast::TextureDimension::k2dArray,
                                   TextureDataType::kU32,
                                   [](ProgramBuilder* b) {
                                     return b->ExprList(
                                         "texture",           // t
                                         b->vec2<i32>(1, 2),  // coords
                                         3,                   // array_index
                                         4);                  // level
                                   }),
      std::
          make_unique<
              TextureOverloadCase>(ID::kLoad2dArrayLevelI32,
                                   sem::IntrinsicType::kTextureLoad,
                                   "textureLoad(t           : "
                                   "texture_2d_array<i32>,\n"
                                   "            coords      : vec2<i32>,\n"
                                   "            array_index : i32,\n"
                                   "            level       : i32) -> "
                                   "vec4<i32>",
                                   TextureKind::kRegular,
                                   ast::TextureDimension::k2dArray,
                                   TextureDataType::kI32,
                                   [](ProgramBuilder* b) {
                                     return b->ExprList(
                                         "texture",           // t
                                         b->vec2<i32>(1, 2),  // coords
                                         3,                   // array_index
                                         4);                  // level
                                   }),
      std::make_unique<TextureOverloadCase>(ID::kLoad3dLevelF32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_3d<f32>,\n"
                                            "            coords : vec3<i32>,\n"
                                            "            level  : i32) -> "
                                            "vec4<f32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k3d,
                                            TextureDataType::kF32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",  // t
                                                  b->vec3<i32>(1, 2,
                                                               3),  // coords
                                                  4);               // level
                                            }),
      std::make_unique<TextureOverloadCase>(ID::kLoad3dLevelU32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_3d<u32>,\n"
                                            "            coords : vec3<i32>,\n"
                                            "            level  : i32) -> "
                                            "vec4<u32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k3d,
                                            TextureDataType::kU32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",  // t
                                                  b->vec3<i32>(1, 2,
                                                               3),  // coords
                                                  4);               // level
                                            }),
      std::make_unique<TextureOverloadCase>(ID::kLoad3dLevelI32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_3d<i32>,\n"
                                            "            coords : vec3<i32>,\n"
                                            "            level  : i32) -> "
                                            "vec4<i32>",
                                            TextureKind::kRegular,
                                            ast::TextureDimension::k3d,
                                            TextureDataType::kI32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",  // t
                                                  b->vec3<i32>(1, 2,
                                                               3),  // coords
                                                  4);               // level
                                            }),
      std::
          make_unique<
              TextureOverloadCase>(ID::kLoadMultisampled2dF32,
                                   sem::IntrinsicType::kTextureLoad,
                                   "textureLoad(t            : "
                                   "texture_multisampled_2d<f32>,\n"
                                   "            coords       : vec2<i32>,\n"
                                   "            sample_index : i32) -> "
                                   "vec4<f32>",
                                   TextureKind::kMultisampled,
                                   ast::TextureDimension::k2d,
                                   TextureDataType::kF32,
                                   [](ProgramBuilder* b) {
                                     return b->ExprList(
                                         "texture",           // t
                                         b->vec2<i32>(1, 2),  // coords
                                         3);                  // sample_index
                                   }),
      std::
          make_unique<
              TextureOverloadCase>(ID::kLoadMultisampled2dU32,
                                   sem::IntrinsicType::kTextureLoad,
                                   "textureLoad(t            : "
                                   "texture_multisampled_2d<u32>,\n"
                                   "            coords       : vec2<i32>,\n"
                                   "            sample_index : i32) -> "
                                   "vec4<u32>",
                                   TextureKind::kMultisampled,
                                   ast::TextureDimension::k2d,
                                   TextureDataType::kU32,
                                   [](ProgramBuilder* b) {
                                     return b->ExprList(
                                         "texture",           // t
                                         b->vec2<i32>(1, 2),  // coords
                                         3);                  // sample_index
                                   }),
      std::
          make_unique<
              TextureOverloadCase>(ID::kLoadMultisampled2dI32,
                                   sem::IntrinsicType::kTextureLoad,
                                   "textureLoad(t            : "
                                   "texture_multisampled_2d<i32>,\n"
                                   "            coords       : vec2<i32>,\n"
                                   "            sample_index : i32) -> "
                                   "vec4<i32>",
                                   TextureKind::kMultisampled,
                                   ast::TextureDimension::k2d,
                                   TextureDataType::kI32,
                                   [](ProgramBuilder* b) {
                                     return b->ExprList(
                                         "texture",           // t
                                         b->vec2<i32>(1, 2),  // coords
                                         3);                  // sample_index
                                   }),
      std::make_unique<TextureOverloadCase>(ID::kLoadDepth2dLevelF32,
                                            sem::IntrinsicType::kTextureLoad,
                                            "textureLoad(t      : "
                                            "texture_depth_2d,\n"
                                            "            coords : vec2<i32>,\n"
                                            "            level  : i32) -> f32",
                                            TextureKind::kDepth,
                                            ast::TextureDimension::k2d,
                                            TextureDataType::kF32,
                                            [](ProgramBuilder* b) {
                                              return b->ExprList(
                                                  "texture",           // t
                                                  b->vec2<i32>(1, 2),  // coords
                                                  3);                  // level
                                            }),
      std::
          make_unique<
              TextureOverloadCase>(ID::kLoadDepth2dArrayLevelF32,
                                   sem::IntrinsicType::kTextureLoad,
                                   "textureLoad(t           : "
                                   "texture_depth_2d_array,\n"
                                   "            coords      : vec2<i32>,\n"
                                   "            array_index : i32,\n"
                                   "            level       : i32) -> f32",
                                   TextureKind::kDepth, ast::TextureDimension::k2dArray,
                                   TextureDataType::kF32,
                                   [](ProgramBuilder* b) {
                                     return b->ExprList(
                                         "texture",           // t
                                         b->vec2<i32>(1, 2),  // coords
                                         3,                   // array_index
                                         4);                  // level
                                   }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO1dRgba32float, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t      : texture_storage_1d<rgba32float>,\n"
          "            coords : i32) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k1d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",  // t
                               1);         // coords
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba8unorm, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba8unorm>,\n"
          "            coords      : vec2<i32>) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba8Unorm,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba8snorm, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba8snorm>,\n"
          "            coords      : vec2<i32>) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba8Snorm,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba8uint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba8uint>,\n"
          "            coords      : vec2<i32>) -> vec4<u32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba8Uint,
          ast::TextureDimension::k2d, TextureDataType::kU32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba8sint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba8sint>,\n"
          "            coords      : vec2<i32>) -> vec4<i32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba8Sint,
          ast::TextureDimension::k2d, TextureDataType::kI32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba16uint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba16uint>,\n"
          "            coords      : vec2<i32>) -> vec4<u32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba16Uint,
          ast::TextureDimension::k2d, TextureDataType::kU32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba16sint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba16sint>,\n"
          "            coords      : vec2<i32>) -> vec4<i32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba16Sint,
          ast::TextureDimension::k2d, TextureDataType::kI32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba16float, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba16float>,\n"
          "            coords      : vec2<i32>) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba16Float,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dR32uint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<r32uint>,\n"
          "            coords      : vec2<i32>) -> vec4<u32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kR32Uint,
          ast::TextureDimension::k2d, TextureDataType::kU32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dR32sint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<r32sint>,\n"
          "            coords      : vec2<i32>) -> vec4<i32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kR32Sint,
          ast::TextureDimension::k2d, TextureDataType::kI32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dR32float, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<r32float>,\n"
          "            coords      : vec2<i32>) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kR32Float,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRg32uint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rg32uint>,\n"
          "            coords      : vec2<i32>) -> vec4<u32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRg32Uint,
          ast::TextureDimension::k2d, TextureDataType::kU32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRg32sint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rg32sint>,\n"
          "            coords      : vec2<i32>) -> vec4<i32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRg32Sint,
          ast::TextureDimension::k2d, TextureDataType::kI32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRg32float, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rg32float>,\n"
          "            coords      : vec2<i32>) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRg32Float,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba32uint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba32uint>,\n"
          "            coords      : vec2<i32>) -> vec4<u32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Uint,
          ast::TextureDimension::k2d, TextureDataType::kU32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba32sint, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba32sint>,\n"
          "            coords      : vec2<i32>) -> vec4<i32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Sint,
          ast::TextureDimension::k2d, TextureDataType::kI32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dRgba32float, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : texture_storage_2d<rgba32float>,\n"
          "            coords      : vec2<i32>) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",            // t
                               b->vec2<i32>(1, 2));  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO2dArrayRgba32float,
          sem::IntrinsicType::kTextureLoad,
          "textureLoad(t           : "
          "texture_storage_2d_array<rgba32float>,\n"
          "            coords      : vec2<i32>,\n"
          "            array_index : i32) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",           // t
                               b->vec2<i32>(1, 2),  // coords
                               3);                  // array_index
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kLoadStorageRO3dRgba32float, sem::IntrinsicType::kTextureLoad,
          "textureLoad(t      : texture_storage_3d<rgba32float>,\n"
          "            coords : vec3<i32>) -> vec4<f32>",
          ast::AccessControl::kReadOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",               // t
                               b->vec3<i32>(1, 2, 3));  // coords
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kStoreWO1dRgba32float, sem::IntrinsicType::kTextureStore,
          "textureStore(t      : texture_storage_1d<rgba32float>,\n"
          "             coords : i32,\n"
          "             value  : vec4<T>)",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k1d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                          // t
                               1,                                  // coords
                               b->vec4<f32>(2.f, 3.f, 4.f, 5.f));  // value
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kStoreWO2dRgba32float, sem::IntrinsicType::kTextureStore,
          "textureStore(t      : texture_storage_2d<rgba32float>,\n"
          "             coords : vec2<i32>,\n"
          "             value  : vec4<T>)",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                          // t
                               b->vec2<i32>(1, 2),                 // coords
                               b->vec4<f32>(3.f, 4.f, 5.f, 6.f));  // value
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kStoreWO2dArrayRgba32float, sem::IntrinsicType::kTextureStore,
          "textureStore(t           : texture_storage_2d_array<rgba32float>,\n"
          "             coords      : vec2<i32>,\n"
          "             array_index : i32,\n"
          "             value       : vec4<T>)",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k2dArray, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",           // t
                               b->vec2<i32>(1, 2),  // coords
                               3,                   // array_index
                               b->vec4<f32>(4.f, 5.f, 6.f, 7.f));  // value
          }),
      std::make_unique<TextureOverloadCase>(
          ID::kStoreWO3dRgba32float, sem::IntrinsicType::kTextureStore,
          "textureStore(t      : texture_storage_3d<rgba32float>,\n"
          "             coords : vec3<i32>,\n"
          "             value  : vec4<T>)",
          ast::AccessControl::kWriteOnly, ast::ImageFormat::kRgba32Float,
          ast::TextureDimension::k3d, TextureDataType::kF32,
          [](ProgramBuilder* b) {
            return b->ExprList("texture",                          // t
                               b->vec3<i32>(1, 2, 3),              // coords
                               b->vec4<f32>(4.f, 5.f, 6.f, 7.f));  // value
          }),
  };
}  // namespace test

}  // namespace test
}  // namespace intrinsic
}  // namespace ast
}  // namespace tint
