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

#include "src/ast/transform/vertex_pulling_transform.h"

#include "gtest/gtest.h"
#include "src/ast/decorated_variable.h"
#include "src/ast/type/f32_type.h"
#include "src/ast/type/void_type.h"
#include "src/reader/wgsl/parser.h"
#include "src/type_determiner.h"
#include "src/validator.h"
#include "src/writer/wgsl/generator.h"

namespace tint {
namespace ast {
namespace transform {
namespace {

class VertexPullingTransformHelper {
 public:
  VertexPullingTransformHelper() {}

  void InitEmpty() {
    mod_ = std::make_unique<ast::Module>();
    transform_ = std::make_unique<VertexPullingTransform>(&ctx_, mod_.get());
  }

  void InitTransform(const std::string& source,
                     wgpu::VertexStateDescriptor&& vertex_state) {
    auto reader = std::make_unique<tint::reader::wgsl::Parser>(&ctx_, source);
    EXPECT_TRUE(reader->Parse());

    mod_ = std::make_unique<ast::Module>(reader->module());
    EXPECT_TRUE(mod_->IsValid());

    transform_ = std::make_unique<VertexPullingTransform>(&ctx_, mod_.get());
    transform_->SetVertexState(std::move(vertex_state));
    transform_->SetEntryPoint("main");
  }

  std::string GenerateWGSL() {
    tint::TypeDeterminer td(&ctx_, mod_.get());
    EXPECT_TRUE(td.Determine());

    tint::Validator v;
    EXPECT_TRUE(v.Validate(mod_.get()));

    auto writer =
        std::make_unique<tint::writer::wgsl::Generator>(std::move(*mod_));
    EXPECT_TRUE(writer->Generate());
    return writer->result();
  }

  VertexPullingTransform* transform() { return transform_.get(); }

 private:
  Context ctx_;
  std::unique_ptr<ast::Module> mod_;
  std::unique_ptr<VertexPullingTransform> transform_;
};

class VertexPullingTransformTest : public VertexPullingTransformHelper,
                                   public testing::Test {};

TEST_F(VertexPullingTransformTest, Error_NoVertexState) {
  InitEmpty();
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->GetError(), "SetVertexState not called");
}

TEST_F(VertexPullingTransformTest, Error_NoEntryPoint) {
  InitEmpty();
  transform()->SetVertexState({});
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->GetError(), "Vertex stage entry point not found");
}

TEST_F(VertexPullingTransformTest, Error_NoMatchingFunction) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      )",
      {});
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->GetError(),
            "Vertex function matching entry point not found");
}

TEST_F(VertexPullingTransformTest, Error_InvalidEntryPoint) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      fn vtx_main() -> void {}
      )",
      {});
  transform()->SetEntryPoint("_");
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->GetError(), "Vertex stage entry point not found");
}

TEST_F(VertexPullingTransformTest, Error_EntryPointWrongStage) {
  InitTransform(
      R"(
      entry_point fragment as "main" = vtx_main;
      fn vtx_main() -> void {}
      )",
      {});
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->GetError(), "Entry point is not for vertex stage");
}

TEST_F(VertexPullingTransformTest, EmptyModule) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      fn vtx_main() -> void {}
      )",
      {});
  EXPECT_TRUE(transform()->Run());
}

TEST_F(VertexPullingTransformTest, Error_AlreadyRanTransform) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      fn vtx_main() -> void {}
      )",
      {});
  EXPECT_TRUE(transform()->Run());
  EXPECT_FALSE(transform()->Run());
  EXPECT_EQ(transform()->GetError(), "Already ran transform");
}

TEST_F(VertexPullingTransformTest, ImportGLSL) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      fn vtx_main() -> void {}
      )",
      {});
  EXPECT_TRUE(transform()->Run());
  EXPECT_EQ(R"(import "GLSL.std.450" as std;

entry_point vertex as "main" = vtx_main;

[[builtin vertex_idx]] var<in> __pulling_vertexIndex : i32;
[[builtin instance_idx]] var<in> __pulling_instanceIndex : i32;
[[binding 0, set 6]] var<storage_buffer> __pulling_buffer_0 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};

fn vtx_main() -> void {
  {
    var __pulling_pos : u32;
  }
}

)",
            GenerateWGSL());
}

TEST_F(VertexPullingTransformTest, ImportGLSLAlreadyImported) {
  InitTransform(
      R"(
      import "GLSL.std.450" as std;
      entry_point vertex as "main" = vtx_main;
      fn vtx_main() -> void {}
      )",
      {});
  EXPECT_TRUE(transform()->Run());
  EXPECT_EQ(R"(import "GLSL.std.450" as std;

entry_point vertex as "main" = vtx_main;

[[builtin vertex_idx]] var<in> __pulling_vertexIndex : i32;
[[builtin instance_idx]] var<in> __pulling_instanceIndex : i32;
[[binding 0, set 6]] var<storage_buffer> __pulling_buffer_0 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};

fn vtx_main() -> void {
  {
    var __pulling_pos : u32;
  }
}

)",
            GenerateWGSL());
}

TEST_F(VertexPullingTransformTest, OneAttribute) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      [[location 0]] var<in> var_a : f32;
      fn vtx_main() -> void {}
      )",
      {{{4,
         tint::wgpu::InputStepMode::Vertex,
         {{tint::wgpu::VertexFormat::Float, 0, 0}}}}});

  EXPECT_TRUE(transform()->Run());

  EXPECT_EQ(R"(import "GLSL.std.450" as std;

entry_point vertex as "main" = vtx_main;

var<private> var_a : f32;
[[builtin vertex_idx]] var<in> __pulling_vertexIndex : i32;
[[builtin instance_idx]] var<in> __pulling_instanceIndex : i32;
[[binding 0, set 5]] var<storage_buffer> __pulling_buffer_0 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};
[[binding 0, set 6]] var<storage_buffer> __pulling_buffer_1 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};

fn vtx_main() -> void {
  {
    var __pulling_pos : u32;
    __pulling_pos = ((__pulling_vertexIndex * 4u) + 0u);
    var_a = as<f32>(__pulling_buffer_0._[(std::uclamp(__pulling_pos, 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]);
  }
}

)",
            GenerateWGSL());
}

TEST_F(VertexPullingTransformTest, OneInstancedAttribute) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      [[location 0]] var<in> var_a : f32;
      fn vtx_main() -> void {}
      )",
      {{{4,
         tint::wgpu::InputStepMode::Instance,
         {{tint::wgpu::VertexFormat::Float, 0, 0}}}}});

  EXPECT_TRUE(transform()->Run());

  EXPECT_EQ(R"(import "GLSL.std.450" as std;

entry_point vertex as "main" = vtx_main;

var<private> var_a : f32;
[[builtin vertex_idx]] var<in> __pulling_vertexIndex : i32;
[[builtin instance_idx]] var<in> __pulling_instanceIndex : i32;
[[binding 0, set 5]] var<storage_buffer> __pulling_buffer_0 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};
[[binding 0, set 6]] var<storage_buffer> __pulling_buffer_1 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};

fn vtx_main() -> void {
  {
    var __pulling_pos : u32;
    __pulling_pos = ((__pulling_instanceIndex * 4u) + 0u);
    var_a = as<f32>(__pulling_buffer_0._[(std::uclamp(__pulling_pos, 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]);
  }
}

)",
            GenerateWGSL());
}

TEST_F(VertexPullingTransformTest, ExistingVertexAndInstanceIndex) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      [[location 0]] var<in> var_a : f32;
      [[location 1]] var<in> var_b : f32;
      [[builtin vertex_idx]] var<in> custom_vertexIndex : i32;
      [[builtin instance_idx]] var<in> custom_instanceIndex : i32;
      fn vtx_main() -> void {}
      )",
      {{{4,
         tint::wgpu::InputStepMode::Vertex,
         {{tint::wgpu::VertexFormat::Float, 0, 0}}},
        {4,
         tint::wgpu::InputStepMode::Instance,
         {{tint::wgpu::VertexFormat::Float, 0, 1}}}}});

  EXPECT_TRUE(transform()->Run());

  EXPECT_EQ(R"(import "GLSL.std.450" as std;

entry_point vertex as "main" = vtx_main;

var<private> var_a : f32;
var<private> var_b : f32;
[[builtin vertex_idx]] var<in> custom_vertexIndex : i32;
[[builtin instance_idx]] var<in> custom_instanceIndex : i32;
[[binding 0, set 5]] var<storage_buffer> __pulling_buffer_0 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};
[[binding 1, set 5]] var<storage_buffer> __pulling_buffer_1 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};
[[binding 0, set 6]] var<storage_buffer> __pulling_buffer_2 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};

fn vtx_main() -> void {
  {
    var __pulling_pos : u32;
    __pulling_pos = ((custom_vertexIndex * 4u) + 0u);
    var_a = as<f32>(__pulling_buffer_0._[(std::uclamp(__pulling_pos, 0u, (__pulling_buffer_2._[(0u / 4u)] - 4u)) / 4u)]);
    __pulling_pos = ((custom_instanceIndex * 4u) + 0u);
    var_b = as<f32>(__pulling_buffer_1._[(std::uclamp(__pulling_pos, 0u, (__pulling_buffer_2._[(4u / 4u)] - 4u)) / 4u)]);
  }
}

)",
            GenerateWGSL());
}

TEST_F(VertexPullingTransformTest, TwoAttributesSameBuffer) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      [[location 0]] var<in> var_a : f32;
      [[location 1]] var<in> var_b : vec4<f32>;
      fn vtx_main() -> void {}
      )",
      {{{4,
         tint::wgpu::InputStepMode::Vertex,
         {{tint::wgpu::VertexFormat::Float, 0, 0},
          {tint::wgpu::VertexFormat::Float4, 0, 1}}}}});

  EXPECT_TRUE(transform()->Run());

  EXPECT_EQ(R"(import "GLSL.std.450" as std;

entry_point vertex as "main" = vtx_main;

var<private> var_a : f32;
var<private> var_b : vec4<f32>;
[[builtin vertex_idx]] var<in> __pulling_vertexIndex : i32;
[[builtin instance_idx]] var<in> __pulling_instanceIndex : i32;
[[binding 0, set 5]] var<storage_buffer> __pulling_buffer_0 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};
[[binding 0, set 6]] var<storage_buffer> __pulling_buffer_1 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};

fn vtx_main() -> void {
  {
    var __pulling_pos : u32;
    __pulling_pos = ((__pulling_vertexIndex * 4u) + 0u);
    var_a = as<f32>(__pulling_buffer_0._[(std::uclamp(__pulling_pos, 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]);
    __pulling_pos = ((__pulling_vertexIndex * 4u) + 0u);
    var_b = vec4<f32>(as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 0u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]), as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 4u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]), as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 8u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]), as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 12u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]));
  }
}

)",
            GenerateWGSL());
}

TEST_F(VertexPullingTransformTest, Float2Attribute) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      [[location 0]] var<in> var_a : vec2<f32>;
      fn vtx_main() -> void {}
      )",
      {{{4,
         tint::wgpu::InputStepMode::Vertex,
         {{tint::wgpu::VertexFormat::Float2, 0, 0}}}}});

  EXPECT_TRUE(transform()->Run());

  EXPECT_EQ(R"(import "GLSL.std.450" as std;

entry_point vertex as "main" = vtx_main;

var<private> var_a : vec2<f32>;
[[builtin vertex_idx]] var<in> __pulling_vertexIndex : i32;
[[builtin instance_idx]] var<in> __pulling_instanceIndex : i32;
[[binding 0, set 5]] var<storage_buffer> __pulling_buffer_0 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};
[[binding 0, set 6]] var<storage_buffer> __pulling_buffer_1 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};

fn vtx_main() -> void {
  {
    var __pulling_pos : u32;
    __pulling_pos = ((__pulling_vertexIndex * 4u) + 0u);
    var_a = vec2<f32>(as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 0u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]), as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 4u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]));
  }
}

)",
            GenerateWGSL());
}

TEST_F(VertexPullingTransformTest, Float3Attribute) {
  InitTransform(
      R"(
      entry_point vertex as "main" = vtx_main;
      [[location 0]] var<in> var_a : vec3<f32>;
      fn vtx_main() -> void {}
      )",
      {{{4,
         tint::wgpu::InputStepMode::Vertex,
         {{tint::wgpu::VertexFormat::Float3, 0, 0}}}}});

  EXPECT_TRUE(transform()->Run());

  EXPECT_EQ(R"(import "GLSL.std.450" as std;

entry_point vertex as "main" = vtx_main;

var<private> var_a : vec3<f32>;
[[builtin vertex_idx]] var<in> __pulling_vertexIndex : i32;
[[builtin instance_idx]] var<in> __pulling_instanceIndex : i32;
[[binding 0, set 5]] var<storage_buffer> __pulling_buffer_0 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};
[[binding 0, set 6]] var<storage_buffer> __pulling_buffer_1 : [[block]] struct {
  [[offset 0]] _ : [[stride 4]] array<u32>;
};

fn vtx_main() -> void {
  {
    var __pulling_pos : u32;
    __pulling_pos = ((__pulling_vertexIndex * 4u) + 0u);
    var_a = vec3<f32>(as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 0u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]), as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 4u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]), as<f32>(__pulling_buffer_0._[(std::uclamp((__pulling_pos + 8u), 0u, (__pulling_buffer_1._[(0u / 4u)] - 4u)) / 4u)]));
  }
}

)",
            GenerateWGSL());
}

}  // namespace
}  // namespace transform
}  // namespace ast
}  // namespace tint
