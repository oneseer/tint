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

#include "src/transform/vertex_pulling.h"

#include <utility>

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using VertexPullingTest = TransformTest;

TEST_F(VertexPullingTest, Error_NoEntryPoint) {
  auto* src = "";

  auto* expect = "error: Vertex stage entry point not found";

  DataMap data;
  data.Add<VertexPulling::Config>();
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, Error_InvalidEntryPoint) {
  auto* src = R"(
[[stage(vertex)]]
fn main() -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>();
}
)";

  auto* expect = "error: Vertex stage entry point not found";

  VertexPulling::Config cfg;
  cfg.entry_point_name = "_";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, Error_EntryPointWrongStage) {
  auto* src = R"(
[[stage(fragment)]]
fn main() {}
)";

  auto* expect = "error: Vertex stage entry point not found";

  VertexPulling::Config cfg;
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, BasicModule) {
  auto* src = R"(
[[stage(vertex)]]
fn main() -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>();
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[stage(vertex)]]
fn main() -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>();
}
)";

  VertexPulling::Config cfg;
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, OneAttribute) {
  auto* src = R"(
[[stage(vertex)]]
fn main([[location(0)]] var_a : f32) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(var_a, 0.0, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index : u32) -> [[builtin(position)]] vec4<f32> {
  var var_a : f32;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index * 4u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    var_a = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)]);
  }
  return vec4<f32>(var_a, 0.0, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {
      {{4, InputStepMode::kVertex, {{VertexFormat::kFloat32, 0, 0}}}}};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, OneInstancedAttribute) {
  auto* src = R"(
[[stage(vertex)]]
fn main([[location(0)]] var_a : f32) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(var_a, 0.0, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(instance_index)]] tint_pulling_instance_index : u32) -> [[builtin(position)]] vec4<f32> {
  var var_a : f32;
  {
    let buffer_base_offset_0 = (tint_pulling_instance_index * 4u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    var_a = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)]);
  }
  return vec4<f32>(var_a, 0.0, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {
      {{4, InputStepMode::kInstance, {{VertexFormat::kFloat32, 0, 0}}}}};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, OneAttributeDifferentOutputSet) {
  auto* src = R"(
[[stage(vertex)]]
fn main([[location(0)]] var_a : f32) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(var_a, 0.0, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(5)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index : u32) -> [[builtin(position)]] vec4<f32> {
  var var_a : f32;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index * 4u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    var_a = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)]);
  }
  return vec4<f32>(var_a, 0.0, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {
      {{4, InputStepMode::kVertex, {{VertexFormat::kFloat32, 0, 0}}}}};
  cfg.pulling_group = 5;
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, OneAttribute_Struct) {
  auto* src = R"(
struct Inputs {
  [[location(0)]] var_a : f32;
};

[[stage(vertex)]]
fn main(inputs : Inputs) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(inputs.var_a, 0.0, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

struct Inputs {
  [[location(0)]]
  var_a : f32;
};

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index : u32) -> [[builtin(position)]] vec4<f32> {
  var inputs : Inputs;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index * 4u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    inputs.var_a = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)]);
  }
  return vec4<f32>(inputs.var_a, 0.0, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {
      {{4, InputStepMode::kVertex, {{VertexFormat::kFloat32, 0, 0}}}}};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

// We expect the transform to use an existing builtin variables if it finds them
TEST_F(VertexPullingTest, ExistingVertexIndexAndInstanceIndex) {
  auto* src = R"(
[[stage(vertex)]]
fn main([[location(0)]] var_a : f32,
        [[location(1)]] var_b : f32,
        [[builtin(vertex_index)]] custom_vertex_index : u32,
        [[builtin(instance_index)]] custom_instance_index : u32
        ) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(var_a, var_b, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[binding(1), group(4)]] var<storage, read> tint_pulling_vertex_buffer_1 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] custom_vertex_index : u32, [[builtin(instance_index)]] custom_instance_index : u32) -> [[builtin(position)]] vec4<f32> {
  var var_a : f32;
  var var_b : f32;
  {
    let buffer_base_offset_0 = (custom_vertex_index * 4u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    var_a = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)]);
    let buffer_base_offset_1 = (custom_instance_index * 4u);
    let pulling_offset_1 = (buffer_base_offset_1 + 0u);
    var_b = bitcast<f32>(tint_pulling_vertex_buffer_1.tint_vertex_data[(pulling_offset_1 / 4u)]);
  }
  return vec4<f32>(var_a, var_b, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {{
      {
          4,
          InputStepMode::kVertex,
          {{VertexFormat::kFloat32, 0, 0}},
      },
      {
          4,
          InputStepMode::kInstance,
          {{VertexFormat::kFloat32, 0, 1}},
      },
  }};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, ExistingVertexIndexAndInstanceIndex_Struct) {
  auto* src = R"(
struct Inputs {
  [[location(0)]] var_a : f32;
  [[location(1)]] var_b : f32;
  [[builtin(vertex_index)]] custom_vertex_index : u32;
  [[builtin(instance_index)]] custom_instance_index : u32;
};

[[stage(vertex)]]
fn main(inputs : Inputs) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(inputs.var_a, inputs.var_b, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[binding(1), group(4)]] var<storage, read> tint_pulling_vertex_buffer_1 : TintVertexData;

struct tint_symbol {
  [[builtin(vertex_index)]]
  custom_vertex_index : u32;
  [[builtin(instance_index)]]
  custom_instance_index : u32;
};

struct Inputs {
  [[location(0)]]
  var_a : f32;
  [[location(1)]]
  var_b : f32;
  [[builtin(vertex_index)]]
  custom_vertex_index : u32;
  [[builtin(instance_index)]]
  custom_instance_index : u32;
};

[[stage(vertex)]]
fn main(tint_symbol_1 : tint_symbol) -> [[builtin(position)]] vec4<f32> {
  var inputs : Inputs;
  inputs.custom_vertex_index = tint_symbol_1.custom_vertex_index;
  inputs.custom_instance_index = tint_symbol_1.custom_instance_index;
  {
    let buffer_base_offset_0 = (inputs.custom_vertex_index * 4u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    inputs.var_a = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)]);
    let buffer_base_offset_1 = (inputs.custom_instance_index * 4u);
    let pulling_offset_1 = (buffer_base_offset_1 + 0u);
    inputs.var_b = bitcast<f32>(tint_pulling_vertex_buffer_1.tint_vertex_data[(pulling_offset_1 / 4u)]);
  }
  return vec4<f32>(inputs.var_a, inputs.var_b, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {{
      {
          4,
          InputStepMode::kVertex,
          {{VertexFormat::kFloat32, 0, 0}},
      },
      {
          4,
          InputStepMode::kInstance,
          {{VertexFormat::kFloat32, 0, 1}},
      },
  }};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, ExistingVertexIndexAndInstanceIndex_SeparateStruct) {
  auto* src = R"(
struct Inputs {
  [[location(0)]] var_a : f32;
  [[location(1)]] var_b : f32;
};

struct Indices {
  [[builtin(vertex_index)]] custom_vertex_index : u32;
  [[builtin(instance_index)]] custom_instance_index : u32;
};

[[stage(vertex)]]
fn main(inputs : Inputs, indices : Indices) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(inputs.var_a, inputs.var_b, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[binding(1), group(4)]] var<storage, read> tint_pulling_vertex_buffer_1 : TintVertexData;

struct Inputs {
  [[location(0)]]
  var_a : f32;
  [[location(1)]]
  var_b : f32;
};

struct Indices {
  [[builtin(vertex_index)]]
  custom_vertex_index : u32;
  [[builtin(instance_index)]]
  custom_instance_index : u32;
};

[[stage(vertex)]]
fn main(indices : Indices) -> [[builtin(position)]] vec4<f32> {
  var inputs : Inputs;
  {
    let buffer_base_offset_0 = (indices.custom_vertex_index * 4u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    inputs.var_a = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)]);
    let buffer_base_offset_1 = (indices.custom_instance_index * 4u);
    let pulling_offset_1 = (buffer_base_offset_1 + 0u);
    inputs.var_b = bitcast<f32>(tint_pulling_vertex_buffer_1.tint_vertex_data[(pulling_offset_1 / 4u)]);
  }
  return vec4<f32>(inputs.var_a, inputs.var_b, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {{
      {
          4,
          InputStepMode::kVertex,
          {{VertexFormat::kFloat32, 0, 0}},
      },
      {
          4,
          InputStepMode::kInstance,
          {{VertexFormat::kFloat32, 0, 1}},
      },
  }};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, TwoAttributesSameBuffer) {
  auto* src = R"(
[[stage(vertex)]]
fn main([[location(0)]] var_a : f32,
        [[location(1)]] var_b : vec4<f32>) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>();
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index : u32) -> [[builtin(position)]] vec4<f32> {
  var var_a : f32;
  var var_b : vec4<f32>;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index * 16u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    var_a = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)]);
    let pulling_offset_1 = (buffer_base_offset_0 + 0u);
    var_b = vec4<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_1 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_1 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_1 + 8u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_1 + 12u) / 4u)]));
  }
  return vec4<f32>();
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {
      {{16,
        InputStepMode::kVertex,
        {{VertexFormat::kFloat32, 0, 0}, {VertexFormat::kVec4F32, 0, 1}}}}};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, FloatVectorAttributes) {
  auto* src = R"(
[[stage(vertex)]]
fn main([[location(0)]] var_a : vec2<f32>,
        [[location(1)]] var_b : vec3<f32>,
        [[location(2)]] var_c : vec4<f32>
        ) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>();
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[binding(1), group(4)]] var<storage, read> tint_pulling_vertex_buffer_1 : TintVertexData;

[[binding(2), group(4)]] var<storage, read> tint_pulling_vertex_buffer_2 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index : u32) -> [[builtin(position)]] vec4<f32> {
  var var_a : vec2<f32>;
  var var_b : vec3<f32>;
  var var_c : vec4<f32>;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index * 8u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    var_a = vec2<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_0 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_0 + 4u) / 4u)]));
    let buffer_base_offset_1 = (tint_pulling_vertex_index * 12u);
    let pulling_offset_1 = (buffer_base_offset_1 + 0u);
    var_b = vec3<f32>(bitcast<f32>(tint_pulling_vertex_buffer_1.tint_vertex_data[((pulling_offset_1 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_1.tint_vertex_data[((pulling_offset_1 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_1.tint_vertex_data[((pulling_offset_1 + 8u) / 4u)]));
    let buffer_base_offset_2 = (tint_pulling_vertex_index * 16u);
    let pulling_offset_2 = (buffer_base_offset_2 + 0u);
    var_c = vec4<f32>(bitcast<f32>(tint_pulling_vertex_buffer_2.tint_vertex_data[((pulling_offset_2 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_2.tint_vertex_data[((pulling_offset_2 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_2.tint_vertex_data[((pulling_offset_2 + 8u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_2.tint_vertex_data[((pulling_offset_2 + 12u) / 4u)]));
  }
  return vec4<f32>();
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {{
      {8, InputStepMode::kVertex, {{VertexFormat::kVec2F32, 0, 0}}},
      {12, InputStepMode::kVertex, {{VertexFormat::kVec3F32, 0, 1}}},
      {16, InputStepMode::kVertex, {{VertexFormat::kVec4F32, 0, 2}}},
  }};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, AttemptSymbolCollision) {
  auto* src = R"(
[[stage(vertex)]]
fn main([[location(0)]] var_a : f32,
        [[location(1)]] var_b : vec4<f32>) -> [[builtin(position)]] vec4<f32> {
  var tint_pulling_vertex_index : i32;
  var tint_pulling_vertex_buffer_0 : i32;
  var tint_vertex_data : i32;
  var tint_pulling_pos : i32;
  return vec4<f32>();
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data_1 : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0_1 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index_1 : u32) -> [[builtin(position)]] vec4<f32> {
  var var_a : f32;
  var var_b : vec4<f32>;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index_1 * 16u);
    let pulling_offset_0 = (buffer_base_offset_0 + 0u);
    var_a = bitcast<f32>(tint_pulling_vertex_buffer_0_1.tint_vertex_data_1[(pulling_offset_0 / 4u)]);
    let pulling_offset_1 = (buffer_base_offset_0 + 0u);
    var_b = vec4<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0_1.tint_vertex_data_1[((pulling_offset_1 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0_1.tint_vertex_data_1[((pulling_offset_1 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0_1.tint_vertex_data_1[((pulling_offset_1 + 8u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0_1.tint_vertex_data_1[((pulling_offset_1 + 12u) / 4u)]));
  }
  var tint_pulling_vertex_index : i32;
  var tint_pulling_vertex_buffer_0 : i32;
  var tint_vertex_data : i32;
  var tint_pulling_pos : i32;
  return vec4<f32>();
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {
      {{16,
        InputStepMode::kVertex,
        {{VertexFormat::kFloat32, 0, 0}, {VertexFormat::kVec4F32, 0, 1}}}}};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, std::move(data));

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, FormatsAligned) {
  auto* src = R"(
[[stage(vertex)]]
fn main(
    [[location(0)]] uint8x2 : vec2<u32>,
    [[location(1)]] uint8x4 : vec4<u32>,
    [[location(2)]] sint8x2 : vec2<i32>,
    [[location(3)]] sint8x4 : vec4<i32>,
    [[location(4)]] unorm8x2 : vec2<f32>,
    [[location(5)]] unorm8x4 : vec4<f32>,
    [[location(6)]] snorm8x2 : vec2<f32>,
    [[location(7)]] snorm8x4 : vec4<f32>,
    [[location(8)]] uint16x2 : vec2<u32>,
    [[location(9)]] uint16x4 : vec4<u32>,
    [[location(10)]] sint16x2 : vec2<i32>,
    [[location(11)]] sint16x4 : vec4<i32>,
    [[location(12)]] unorm16x2 : vec2<f32>,
    [[location(13)]] unorm16x4 : vec4<f32>,
    [[location(14)]] snorm16x2 : vec2<f32>,
    [[location(15)]] snorm16x4 : vec4<f32>,
    [[location(16)]] float16x2 : vec2<f32>,
    [[location(17)]] float16x4 : vec4<f32>,
    [[location(18)]] float32 : f32,
    [[location(19)]] float32x2 : vec2<f32>,
    [[location(20)]] float32x3 : vec3<f32>,
    [[location(21)]] float32x4 : vec4<f32>,
    [[location(22)]] uint32 : u32,
    [[location(23)]] uint32x2 : vec2<u32>,
    [[location(24)]] uint32x3 : vec3<u32>,
    [[location(25)]] uint32x4 : vec4<u32>,
    [[location(26)]] sint32 : i32,
    [[location(27)]] sint32x2 : vec2<i32>,
    [[location(28)]] sint32x3 : vec3<i32>,
    [[location(29)]] sint32x4 : vec4<i32>
  ) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(0.0, 0.0, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index : u32) -> [[builtin(position)]] vec4<f32> {
  var uint8x2 : vec2<u32>;
  var uint8x4 : vec4<u32>;
  var sint8x2 : vec2<i32>;
  var sint8x4 : vec4<i32>;
  var unorm8x2 : vec2<f32>;
  var unorm8x4 : vec4<f32>;
  var snorm8x2 : vec2<f32>;
  var snorm8x4 : vec4<f32>;
  var uint16x2 : vec2<u32>;
  var uint16x4 : vec4<u32>;
  var sint16x2 : vec2<i32>;
  var sint16x4 : vec4<i32>;
  var unorm16x2 : vec2<f32>;
  var unorm16x4 : vec4<f32>;
  var snorm16x2 : vec2<f32>;
  var snorm16x4 : vec4<f32>;
  var float16x2 : vec2<f32>;
  var float16x4 : vec4<f32>;
  var float32 : f32;
  var float32x2 : vec2<f32>;
  var float32x3 : vec3<f32>;
  var float32x4 : vec4<f32>;
  var uint32 : u32;
  var uint32x2 : vec2<u32>;
  var uint32x3 : vec3<u32>;
  var uint32x4 : vec4<u32>;
  var sint32 : i32;
  var sint32x2 : vec2<i32>;
  var sint32x3 : vec3<i32>;
  var sint32x4 : vec4<i32>;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index * 256u);
    let pulling_offset_0 = (buffer_base_offset_0 + 64u);
    uint8x2 = ((vec2<u32>((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)] << ((2u - (pulling_offset_0 & 2u)) * 8u))) << vec2<u32>(8u, 0u)) >> vec2<u32>(24u));
    let pulling_offset_1 = (buffer_base_offset_0 + 64u);
    uint8x4 = ((vec4<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_1 / 4u)]) << vec4<u32>(24u, 16u, 8u, 0u)) >> vec4<u32>(24u));
    let pulling_offset_2 = (buffer_base_offset_0 + 64u);
    sint8x2 = ((vec2<i32>(bitcast<i32>((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_2 / 4u)] << ((2u - (pulling_offset_2 & 2u)) * 8u)))) << vec2<u32>(8u, 0u)) >> vec2<u32>(24u));
    let pulling_offset_3 = (buffer_base_offset_0 + 64u);
    sint8x4 = ((vec4<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_3 / 4u)])) << vec4<u32>(24u, 16u, 8u, 0u)) >> vec4<u32>(24u));
    let pulling_offset_4 = (buffer_base_offset_0 + 64u);
    unorm8x2 = unpack4x8unorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_4 / 4u)] >> ((pulling_offset_4 & 2u) * 8u)) & 65535u)).xy;
    let pulling_offset_5 = (buffer_base_offset_0 + 64u);
    unorm8x4 = unpack4x8unorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_5 / 4u)]);
    let pulling_offset_6 = (buffer_base_offset_0 + 64u);
    snorm8x2 = unpack4x8snorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_6 / 4u)] >> ((pulling_offset_6 & 2u) * 8u)) & 65535u)).xy;
    let pulling_offset_7 = (buffer_base_offset_0 + 64u);
    snorm8x4 = unpack4x8snorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_7 / 4u)]);
    let pulling_offset_8 = (buffer_base_offset_0 + 64u);
    uint16x2 = ((vec2<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_8 / 4u)]) << vec2<u32>(16u, 0u)) >> vec2<u32>(16u));
    let pulling_offset_9 = (buffer_base_offset_0 + 64u);
    uint16x4 = ((vec2<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_9 / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_9 + 4u) / 4u)]).xxyy << vec4<u32>(16u, 0u, 16u, 0u)) >> vec4<u32>(16u));
    let pulling_offset_10 = (buffer_base_offset_0 + 64u);
    sint16x2 = ((vec2<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_10 / 4u)])) << vec2<u32>(16u, 0u)) >> vec2<u32>(16u));
    let pulling_offset_11 = (buffer_base_offset_0 + 64u);
    sint16x4 = ((vec2<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_11 / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_11 + 4u) / 4u)])).xxyy << vec4<u32>(16u, 0u, 16u, 0u)) >> vec4<u32>(16u));
    let pulling_offset_12 = (buffer_base_offset_0 + 64u);
    unorm16x2 = unpack2x16unorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_12 / 4u)]);
    let pulling_offset_13 = (buffer_base_offset_0 + 64u);
    unorm16x4 = vec4<f32>(unpack2x16unorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_13 / 4u)]), unpack2x16unorm(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_13 + 4u) / 4u)]));
    let pulling_offset_14 = (buffer_base_offset_0 + 64u);
    snorm16x2 = unpack2x16snorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_14 / 4u)]);
    let pulling_offset_15 = (buffer_base_offset_0 + 64u);
    snorm16x4 = vec4<f32>(unpack2x16snorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_15 / 4u)]), unpack2x16snorm(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_15 + 4u) / 4u)]));
    let pulling_offset_16 = (buffer_base_offset_0 + 64u);
    float16x2 = unpack2x16float(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_16 / 4u)]);
    let pulling_offset_17 = (buffer_base_offset_0 + 64u);
    float16x4 = vec4<f32>(unpack2x16float(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_17 / 4u)]), unpack2x16float(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_17 + 4u) / 4u)]));
    let pulling_offset_18 = (buffer_base_offset_0 + 64u);
    float32 = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_18 / 4u)]);
    let pulling_offset_19 = (buffer_base_offset_0 + 64u);
    float32x2 = vec2<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_19 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_19 + 4u) / 4u)]));
    let pulling_offset_20 = (buffer_base_offset_0 + 64u);
    float32x3 = vec3<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 8u) / 4u)]));
    let pulling_offset_21 = (buffer_base_offset_0 + 64u);
    float32x4 = vec4<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 8u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 12u) / 4u)]));
    let pulling_offset_22 = (buffer_base_offset_0 + 64u);
    uint32 = tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_22 / 4u)];
    let pulling_offset_23 = (buffer_base_offset_0 + 64u);
    uint32x2 = vec2<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_23 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_23 + 4u) / 4u)]);
    let pulling_offset_24 = (buffer_base_offset_0 + 64u);
    uint32x3 = vec3<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 4u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 8u) / 4u)]);
    let pulling_offset_25 = (buffer_base_offset_0 + 64u);
    uint32x4 = vec4<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 4u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 8u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 12u) / 4u)]);
    let pulling_offset_26 = (buffer_base_offset_0 + 64u);
    sint32 = bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_26 / 4u)]);
    let pulling_offset_27 = (buffer_base_offset_0 + 64u);
    sint32x2 = vec2<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_27 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_27 + 4u) / 4u)]));
    let pulling_offset_28 = (buffer_base_offset_0 + 64u);
    sint32x3 = vec3<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 4u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 8u) / 4u)]));
    let pulling_offset_29 = (buffer_base_offset_0 + 64u);
    sint32x4 = vec4<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 4u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 8u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 12u) / 4u)]));
  }
  return vec4<f32>(0.0, 0.0, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {{{256,
                        InputStepMode::kVertex,
                        {
                            {VertexFormat::kUint8x2, 64, 0},
                            {VertexFormat::kUint8x4, 64, 1},
                            {VertexFormat::kSint8x2, 64, 2},
                            {VertexFormat::kSint8x4, 64, 3},
                            {VertexFormat::kUnorm8x2, 64, 4},
                            {VertexFormat::kUnorm8x4, 64, 5},
                            {VertexFormat::kSnorm8x2, 64, 6},
                            {VertexFormat::kSnorm8x4, 64, 7},
                            {VertexFormat::kUint16x2, 64, 8},
                            {VertexFormat::kUint16x4, 64, 9},
                            {VertexFormat::kSint16x2, 64, 10},
                            {VertexFormat::kSint16x4, 64, 11},
                            {VertexFormat::kUnorm16x2, 64, 12},
                            {VertexFormat::kUnorm16x4, 64, 13},
                            {VertexFormat::kSnorm16x2, 64, 14},
                            {VertexFormat::kSnorm16x4, 64, 15},
                            {VertexFormat::kFloat16x2, 64, 16},
                            {VertexFormat::kFloat16x4, 64, 17},
                            {VertexFormat::kFloat32, 64, 18},
                            {VertexFormat::kFloat32x2, 64, 19},
                            {VertexFormat::kFloat32x3, 64, 20},
                            {VertexFormat::kFloat32x4, 64, 21},
                            {VertexFormat::kUint32, 64, 22},
                            {VertexFormat::kUint32x2, 64, 23},
                            {VertexFormat::kUint32x3, 64, 24},
                            {VertexFormat::kUint32x4, 64, 25},
                            {VertexFormat::kSint32, 64, 26},
                            {VertexFormat::kSint32x2, 64, 27},
                            {VertexFormat::kSint32x3, 64, 28},
                            {VertexFormat::kSint32x4, 64, 29},
                        }}}};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, FormatsStrideUnaligned) {
  auto* src = R"(
[[stage(vertex)]]
fn main(
    [[location(0)]] uint8x2 : vec2<u32>,
    [[location(1)]] uint8x4 : vec4<u32>,
    [[location(2)]] sint8x2 : vec2<i32>,
    [[location(3)]] sint8x4 : vec4<i32>,
    [[location(4)]] unorm8x2 : vec2<f32>,
    [[location(5)]] unorm8x4 : vec4<f32>,
    [[location(6)]] snorm8x2 : vec2<f32>,
    [[location(7)]] snorm8x4 : vec4<f32>,
    [[location(8)]] uint16x2 : vec2<u32>,
    [[location(9)]] uint16x4 : vec4<u32>,
    [[location(10)]] sint16x2 : vec2<i32>,
    [[location(11)]] sint16x4 : vec4<i32>,
    [[location(12)]] unorm16x2 : vec2<f32>,
    [[location(13)]] unorm16x4 : vec4<f32>,
    [[location(14)]] snorm16x2 : vec2<f32>,
    [[location(15)]] snorm16x4 : vec4<f32>,
    [[location(16)]] float16x2 : vec2<f32>,
    [[location(17)]] float16x4 : vec4<f32>,
    [[location(18)]] float32 : f32,
    [[location(19)]] float32x2 : vec2<f32>,
    [[location(20)]] float32x3 : vec3<f32>,
    [[location(21)]] float32x4 : vec4<f32>,
    [[location(22)]] uint32 : u32,
    [[location(23)]] uint32x2 : vec2<u32>,
    [[location(24)]] uint32x3 : vec3<u32>,
    [[location(25)]] uint32x4 : vec4<u32>,
    [[location(26)]] sint32 : i32,
    [[location(27)]] sint32x2 : vec2<i32>,
    [[location(28)]] sint32x3 : vec3<i32>,
    [[location(29)]] sint32x4 : vec4<i32>
  ) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(0.0, 0.0, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index : u32) -> [[builtin(position)]] vec4<f32> {
  var uint8x2 : vec2<u32>;
  var uint8x4 : vec4<u32>;
  var sint8x2 : vec2<i32>;
  var sint8x4 : vec4<i32>;
  var unorm8x2 : vec2<f32>;
  var unorm8x4 : vec4<f32>;
  var snorm8x2 : vec2<f32>;
  var snorm8x4 : vec4<f32>;
  var uint16x2 : vec2<u32>;
  var uint16x4 : vec4<u32>;
  var sint16x2 : vec2<i32>;
  var sint16x4 : vec4<i32>;
  var unorm16x2 : vec2<f32>;
  var unorm16x4 : vec4<f32>;
  var snorm16x2 : vec2<f32>;
  var snorm16x4 : vec4<f32>;
  var float16x2 : vec2<f32>;
  var float16x4 : vec4<f32>;
  var float32 : f32;
  var float32x2 : vec2<f32>;
  var float32x3 : vec3<f32>;
  var float32x4 : vec4<f32>;
  var uint32 : u32;
  var uint32x2 : vec2<u32>;
  var uint32x3 : vec3<u32>;
  var uint32x4 : vec4<u32>;
  var sint32 : i32;
  var sint32x2 : vec2<i32>;
  var sint32x3 : vec3<i32>;
  var sint32x4 : vec4<i32>;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index * 255u);
    let pulling_offset_0 = (buffer_base_offset_0 + 64u);
    uint8x2 = ((vec2<u32>((((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)] >> ((pulling_offset_0 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_0 + 4u) / 4u)] << (32u - ((pulling_offset_0 & 3u) * 8u)))) << 16u)) << vec2<u32>(8u, 0u)) >> vec2<u32>(24u));
    let pulling_offset_1 = (buffer_base_offset_0 + 64u);
    uint8x4 = ((vec4<u32>(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_1 / 4u)] >> ((pulling_offset_1 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_1 + 4u) / 4u)] << (32u - ((pulling_offset_1 & 3u) * 8u))))) << vec4<u32>(24u, 16u, 8u, 0u)) >> vec4<u32>(24u));
    let pulling_offset_2 = (buffer_base_offset_0 + 64u);
    sint8x2 = ((vec2<i32>(bitcast<i32>((((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_2 / 4u)] >> ((pulling_offset_2 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_2 + 4u) / 4u)] << (32u - ((pulling_offset_2 & 3u) * 8u)))) << 16u))) << vec2<u32>(8u, 0u)) >> vec2<u32>(24u));
    let pulling_offset_3 = (buffer_base_offset_0 + 64u);
    sint8x4 = ((vec4<i32>(bitcast<i32>(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_3 / 4u)] >> ((pulling_offset_3 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_3 + 4u) / 4u)] << (32u - ((pulling_offset_3 & 3u) * 8u)))))) << vec4<u32>(24u, 16u, 8u, 0u)) >> vec4<u32>(24u));
    let pulling_offset_4 = (buffer_base_offset_0 + 64u);
    unorm8x2 = unpack4x8unorm((((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_4 / 4u)] >> ((pulling_offset_4 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_4 + 4u) / 4u)] << (32u - ((pulling_offset_4 & 3u) * 8u)))) & 65535u)).xy;
    let pulling_offset_5 = (buffer_base_offset_0 + 64u);
    unorm8x4 = unpack4x8unorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_5 / 4u)] >> ((pulling_offset_5 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_5 + 4u) / 4u)] << (32u - ((pulling_offset_5 & 3u) * 8u)))));
    let pulling_offset_6 = (buffer_base_offset_0 + 64u);
    snorm8x2 = unpack4x8snorm((((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_6 / 4u)] >> ((pulling_offset_6 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_6 + 4u) / 4u)] << (32u - ((pulling_offset_6 & 3u) * 8u)))) & 65535u)).xy;
    let pulling_offset_7 = (buffer_base_offset_0 + 64u);
    snorm8x4 = unpack4x8snorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_7 / 4u)] >> ((pulling_offset_7 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_7 + 4u) / 4u)] << (32u - ((pulling_offset_7 & 3u) * 8u)))));
    let pulling_offset_8 = (buffer_base_offset_0 + 64u);
    uint16x2 = ((vec2<u32>(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_8 / 4u)] >> ((pulling_offset_8 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_8 + 4u) / 4u)] << (32u - ((pulling_offset_8 & 3u) * 8u))))) << vec2<u32>(16u, 0u)) >> vec2<u32>(16u));
    let pulling_offset_9 = (buffer_base_offset_0 + 64u);
    uint16x4 = ((vec2<u32>(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_9 / 4u)] >> ((pulling_offset_9 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_9 + 4u) / 4u)] << (32u - ((pulling_offset_9 & 3u) * 8u)))), ((tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_9 + 4u) / 4u)] >> (((pulling_offset_9 + 4u) & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[(((pulling_offset_9 + 4u) + 4u) / 4u)] << (32u - (((pulling_offset_9 + 4u) & 3u) * 8u))))).xxyy << vec4<u32>(16u, 0u, 16u, 0u)) >> vec4<u32>(16u));
    let pulling_offset_10 = (buffer_base_offset_0 + 64u);
    sint16x2 = ((vec2<i32>(bitcast<i32>(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_10 / 4u)] >> ((pulling_offset_10 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_10 + 4u) / 4u)] << (32u - ((pulling_offset_10 & 3u) * 8u)))))) << vec2<u32>(16u, 0u)) >> vec2<u32>(16u));
    let pulling_offset_11 = (buffer_base_offset_0 + 64u);
    sint16x4 = ((vec2<i32>(bitcast<i32>(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_11 / 4u)] >> ((pulling_offset_11 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_11 + 4u) / 4u)] << (32u - ((pulling_offset_11 & 3u) * 8u))))), bitcast<i32>(((tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_11 + 4u) / 4u)] >> (((pulling_offset_11 + 4u) & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[(((pulling_offset_11 + 4u) + 4u) / 4u)] << (32u - (((pulling_offset_11 + 4u) & 3u) * 8u)))))).xxyy << vec4<u32>(16u, 0u, 16u, 0u)) >> vec4<u32>(16u));
    let pulling_offset_12 = (buffer_base_offset_0 + 64u);
    unorm16x2 = unpack2x16unorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_12 / 4u)] >> ((pulling_offset_12 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_12 + 4u) / 4u)] << (32u - ((pulling_offset_12 & 3u) * 8u)))));
    let pulling_offset_13 = (buffer_base_offset_0 + 64u);
    unorm16x4 = vec4<f32>(unpack2x16unorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_13 / 4u)] >> ((pulling_offset_13 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_13 + 4u) / 4u)] << (32u - ((pulling_offset_13 & 3u) * 8u))))), unpack2x16unorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_13 + 4u) / 4u)] >> (((pulling_offset_13 + 4u) & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[(((pulling_offset_13 + 4u) + 4u) / 4u)] << (32u - (((pulling_offset_13 + 4u) & 3u) * 8u))))));
    let pulling_offset_14 = (buffer_base_offset_0 + 64u);
    snorm16x2 = unpack2x16snorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_14 / 4u)] >> ((pulling_offset_14 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_14 + 4u) / 4u)] << (32u - ((pulling_offset_14 & 3u) * 8u)))));
    let pulling_offset_15 = (buffer_base_offset_0 + 64u);
    snorm16x4 = vec4<f32>(unpack2x16snorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_15 / 4u)] >> ((pulling_offset_15 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_15 + 4u) / 4u)] << (32u - ((pulling_offset_15 & 3u) * 8u))))), unpack2x16snorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_15 + 4u) / 4u)] >> (((pulling_offset_15 + 4u) & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[(((pulling_offset_15 + 4u) + 4u) / 4u)] << (32u - (((pulling_offset_15 + 4u) & 3u) * 8u))))));
    let pulling_offset_16 = (buffer_base_offset_0 + 64u);
    float16x2 = unpack2x16float(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_16 / 4u)] >> ((pulling_offset_16 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_16 + 4u) / 4u)] << (32u - ((pulling_offset_16 & 3u) * 8u)))));
    let pulling_offset_17 = (buffer_base_offset_0 + 64u);
    float16x4 = vec4<f32>(unpack2x16float(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_17 / 4u)] >> ((pulling_offset_17 & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_17 + 4u) / 4u)] << (32u - ((pulling_offset_17 & 3u) * 8u))))), unpack2x16float(((tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_17 + 4u) / 4u)] >> (((pulling_offset_17 + 4u) & 3u) * 8u)) | (tint_pulling_vertex_buffer_0.tint_vertex_data[(((pulling_offset_17 + 4u) + 4u) / 4u)] << (32u - (((pulling_offset_17 + 4u) & 3u) * 8u))))));
    let pulling_offset_18 = (buffer_base_offset_0 + 64u);
    float32 = bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_18 / 4u)]);
    let pulling_offset_19 = (buffer_base_offset_0 + 64u);
    float32x2 = vec2<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_19 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_19 + 4u) / 4u)]));
    let pulling_offset_20 = (buffer_base_offset_0 + 64u);
    float32x3 = vec3<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 8u) / 4u)]));
    let pulling_offset_21 = (buffer_base_offset_0 + 64u);
    float32x4 = vec4<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 8u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 12u) / 4u)]));
    let pulling_offset_22 = (buffer_base_offset_0 + 64u);
    uint32 = tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_22 / 4u)];
    let pulling_offset_23 = (buffer_base_offset_0 + 64u);
    uint32x2 = vec2<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_23 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_23 + 4u) / 4u)]);
    let pulling_offset_24 = (buffer_base_offset_0 + 64u);
    uint32x3 = vec3<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 4u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 8u) / 4u)]);
    let pulling_offset_25 = (buffer_base_offset_0 + 64u);
    uint32x4 = vec4<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 4u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 8u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 12u) / 4u)]);
    let pulling_offset_26 = (buffer_base_offset_0 + 64u);
    sint32 = bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_26 / 4u)]);
    let pulling_offset_27 = (buffer_base_offset_0 + 64u);
    sint32x2 = vec2<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_27 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_27 + 4u) / 4u)]));
    let pulling_offset_28 = (buffer_base_offset_0 + 64u);
    sint32x3 = vec3<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 4u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 8u) / 4u)]));
    let pulling_offset_29 = (buffer_base_offset_0 + 64u);
    sint32x4 = vec4<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 4u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 8u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 12u) / 4u)]));
  }
  return vec4<f32>(0.0, 0.0, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {{{255,
                        InputStepMode::kVertex,
                        {
                            {VertexFormat::kUint8x2, 64, 0},
                            {VertexFormat::kUint8x4, 64, 1},
                            {VertexFormat::kSint8x2, 64, 2},
                            {VertexFormat::kSint8x4, 64, 3},
                            {VertexFormat::kUnorm8x2, 64, 4},
                            {VertexFormat::kUnorm8x4, 64, 5},
                            {VertexFormat::kSnorm8x2, 64, 6},
                            {VertexFormat::kSnorm8x4, 64, 7},
                            {VertexFormat::kUint16x2, 64, 8},
                            {VertexFormat::kUint16x4, 64, 9},
                            {VertexFormat::kSint16x2, 64, 10},
                            {VertexFormat::kSint16x4, 64, 11},
                            {VertexFormat::kUnorm16x2, 64, 12},
                            {VertexFormat::kUnorm16x4, 64, 13},
                            {VertexFormat::kSnorm16x2, 64, 14},
                            {VertexFormat::kSnorm16x4, 64, 15},
                            {VertexFormat::kFloat16x2, 64, 16},
                            {VertexFormat::kFloat16x4, 64, 17},
                            {VertexFormat::kFloat32, 64, 18},
                            {VertexFormat::kFloat32x2, 64, 19},
                            {VertexFormat::kFloat32x3, 64, 20},
                            {VertexFormat::kFloat32x4, 64, 21},
                            {VertexFormat::kUint32, 64, 22},
                            {VertexFormat::kUint32x2, 64, 23},
                            {VertexFormat::kUint32x3, 64, 24},
                            {VertexFormat::kUint32x4, 64, 25},
                            {VertexFormat::kSint32, 64, 26},
                            {VertexFormat::kSint32x2, 64, 27},
                            {VertexFormat::kSint32x3, 64, 28},
                            {VertexFormat::kSint32x4, 64, 29},
                        }}}};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(VertexPullingTest, FormatsWithVectorsResized) {
  auto* src = R"(
[[stage(vertex)]]
fn main(
    [[location(0)]] uint8x2 : vec3<u32>,
    [[location(1)]] uint8x4 : vec2<u32>,
    [[location(2)]] sint8x2 : i32,
    [[location(3)]] sint8x4 : vec2<i32>,
    [[location(4)]] unorm8x2 : vec4<f32>,
    [[location(5)]] unorm8x4 : f32,
    [[location(6)]] snorm8x2 : vec3<f32>,
    [[location(7)]] snorm8x4 : f32,
    [[location(8)]] uint16x2 : vec3<u32>,
    [[location(9)]] uint16x4 : vec2<u32>,
    [[location(10)]] sint16x2 : vec4<i32>,
    [[location(11)]] sint16x4 : i32,
    [[location(12)]] unorm16x2 : vec3<f32>,
    [[location(13)]] unorm16x4 : f32,
    [[location(14)]] snorm16x2 : vec4<f32>,
    [[location(15)]] snorm16x4 : vec3<f32>,
    [[location(16)]] float16x2 : vec4<f32>,
    [[location(17)]] float16x4 : f32,
    [[location(18)]] float32 : vec4<f32>,
    [[location(19)]] float32x2 : vec4<f32>,
    [[location(20)]] float32x3 : vec2<f32>,
    [[location(21)]] float32x4 : vec3<f32>,
    [[location(22)]] uint32 : vec3<u32>,
    [[location(23)]] uint32x2 : vec4<u32>,
    [[location(24)]] uint32x3 : vec4<u32>,
    [[location(25)]] uint32x4 : vec2<u32>,
    [[location(26)]] sint32 : vec4<i32>,
    [[location(27)]] sint32x2 : vec3<i32>,
    [[location(28)]] sint32x3 : i32,
    [[location(29)]] sint32x4 : vec2<i32>
  ) -> [[builtin(position)]] vec4<f32> {
  return vec4<f32>(0.0, 0.0, 0.0, 1.0);
}
)";

  auto* expect = R"(
[[block]]
struct TintVertexData {
  tint_vertex_data : [[stride(4)]] array<u32>;
};

[[binding(0), group(4)]] var<storage, read> tint_pulling_vertex_buffer_0 : TintVertexData;

[[stage(vertex)]]
fn main([[builtin(vertex_index)]] tint_pulling_vertex_index : u32) -> [[builtin(position)]] vec4<f32> {
  var uint8x2 : vec3<u32>;
  var uint8x4 : vec2<u32>;
  var sint8x2 : i32;
  var sint8x4 : vec2<i32>;
  var unorm8x2 : vec4<f32>;
  var unorm8x4 : f32;
  var snorm8x2 : vec3<f32>;
  var snorm8x4 : f32;
  var uint16x2 : vec3<u32>;
  var uint16x4 : vec2<u32>;
  var sint16x2 : vec4<i32>;
  var sint16x4 : i32;
  var unorm16x2 : vec3<f32>;
  var unorm16x4 : f32;
  var snorm16x2 : vec4<f32>;
  var snorm16x4 : vec3<f32>;
  var float16x2 : vec4<f32>;
  var float16x4 : f32;
  var float32 : vec4<f32>;
  var float32x2 : vec4<f32>;
  var float32x3 : vec2<f32>;
  var float32x4 : vec3<f32>;
  var uint32 : vec3<u32>;
  var uint32x2 : vec4<u32>;
  var uint32x3 : vec4<u32>;
  var uint32x4 : vec2<u32>;
  var sint32 : vec4<i32>;
  var sint32x2 : vec3<i32>;
  var sint32x3 : i32;
  var sint32x4 : vec2<i32>;
  {
    let buffer_base_offset_0 = (tint_pulling_vertex_index * 256u);
    let pulling_offset_0 = (buffer_base_offset_0 + 64u);
    uint8x2 = vec3<u32>(((vec2<u32>((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_0 / 4u)] << ((2u - (pulling_offset_0 & 2u)) * 8u))) << vec2<u32>(8u, 0u)) >> vec2<u32>(24u)), 0u);
    let pulling_offset_1 = (buffer_base_offset_0 + 64u);
    uint8x4 = (((vec4<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_1 / 4u)]) << vec4<u32>(24u, 16u, 8u, 0u)) >> vec4<u32>(24u))).xy;
    let pulling_offset_2 = (buffer_base_offset_0 + 64u);
    sint8x2 = (((vec2<i32>(bitcast<i32>((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_2 / 4u)] << ((2u - (pulling_offset_2 & 2u)) * 8u)))) << vec2<u32>(8u, 0u)) >> vec2<u32>(24u))).x;
    let pulling_offset_3 = (buffer_base_offset_0 + 64u);
    sint8x4 = (((vec4<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_3 / 4u)])) << vec4<u32>(24u, 16u, 8u, 0u)) >> vec4<u32>(24u))).xy;
    let pulling_offset_4 = (buffer_base_offset_0 + 64u);
    unorm8x2 = vec4<f32>(unpack4x8unorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_4 / 4u)] >> ((pulling_offset_4 & 2u) * 8u)) & 65535u)).xy, 0.0, 1.0);
    let pulling_offset_5 = (buffer_base_offset_0 + 64u);
    unorm8x4 = unpack4x8unorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_5 / 4u)]).x;
    let pulling_offset_6 = (buffer_base_offset_0 + 64u);
    snorm8x2 = vec3<f32>(unpack4x8snorm(((tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_6 / 4u)] >> ((pulling_offset_6 & 2u) * 8u)) & 65535u)).xy, 0.0);
    let pulling_offset_7 = (buffer_base_offset_0 + 64u);
    snorm8x4 = unpack4x8snorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_7 / 4u)]).x;
    let pulling_offset_8 = (buffer_base_offset_0 + 64u);
    uint16x2 = vec3<u32>(((vec2<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_8 / 4u)]) << vec2<u32>(16u, 0u)) >> vec2<u32>(16u)), 0u);
    let pulling_offset_9 = (buffer_base_offset_0 + 64u);
    uint16x4 = (((vec2<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_9 / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_9 + 4u) / 4u)]).xxyy << vec4<u32>(16u, 0u, 16u, 0u)) >> vec4<u32>(16u))).xy;
    let pulling_offset_10 = (buffer_base_offset_0 + 64u);
    sint16x2 = vec4<i32>(((vec2<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_10 / 4u)])) << vec2<u32>(16u, 0u)) >> vec2<u32>(16u)), 0, 1);
    let pulling_offset_11 = (buffer_base_offset_0 + 64u);
    sint16x4 = (((vec2<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_11 / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_11 + 4u) / 4u)])).xxyy << vec4<u32>(16u, 0u, 16u, 0u)) >> vec4<u32>(16u))).x;
    let pulling_offset_12 = (buffer_base_offset_0 + 64u);
    unorm16x2 = vec3<f32>(unpack2x16unorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_12 / 4u)]), 0.0);
    let pulling_offset_13 = (buffer_base_offset_0 + 64u);
    unorm16x4 = vec4<f32>(unpack2x16unorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_13 / 4u)]), unpack2x16unorm(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_13 + 4u) / 4u)])).x;
    let pulling_offset_14 = (buffer_base_offset_0 + 64u);
    snorm16x2 = vec4<f32>(unpack2x16snorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_14 / 4u)]), 0.0, 1.0);
    let pulling_offset_15 = (buffer_base_offset_0 + 64u);
    snorm16x4 = vec4<f32>(unpack2x16snorm(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_15 / 4u)]), unpack2x16snorm(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_15 + 4u) / 4u)])).xyz;
    let pulling_offset_16 = (buffer_base_offset_0 + 64u);
    float16x2 = vec4<f32>(unpack2x16float(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_16 / 4u)]), 0.0, 1.0);
    let pulling_offset_17 = (buffer_base_offset_0 + 64u);
    float16x4 = vec4<f32>(unpack2x16float(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_17 / 4u)]), unpack2x16float(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_17 + 4u) / 4u)])).x;
    let pulling_offset_18 = (buffer_base_offset_0 + 64u);
    float32 = vec4<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_18 / 4u)]), 0.0, 0.0, 1.0);
    let pulling_offset_19 = (buffer_base_offset_0 + 64u);
    float32x2 = vec4<f32>(vec2<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_19 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_19 + 4u) / 4u)])), 0.0, 1.0);
    let pulling_offset_20 = (buffer_base_offset_0 + 64u);
    float32x3 = vec3<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_20 + 8u) / 4u)])).xy;
    let pulling_offset_21 = (buffer_base_offset_0 + 64u);
    float32x4 = vec4<f32>(bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 0u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 4u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 8u) / 4u)]), bitcast<f32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_21 + 12u) / 4u)])).xyz;
    let pulling_offset_22 = (buffer_base_offset_0 + 64u);
    uint32 = vec3<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_22 / 4u)], 0u, 0u);
    let pulling_offset_23 = (buffer_base_offset_0 + 64u);
    uint32x2 = vec4<u32>(vec2<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_23 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_23 + 4u) / 4u)]), 0u, 1u);
    let pulling_offset_24 = (buffer_base_offset_0 + 64u);
    uint32x3 = vec4<u32>(vec3<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 4u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_24 + 8u) / 4u)]), 1u);
    let pulling_offset_25 = (buffer_base_offset_0 + 64u);
    uint32x4 = vec4<u32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 0u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 4u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 8u) / 4u)], tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_25 + 12u) / 4u)]).xy;
    let pulling_offset_26 = (buffer_base_offset_0 + 64u);
    sint32 = vec4<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[(pulling_offset_26 / 4u)]), 0, 0, 1);
    let pulling_offset_27 = (buffer_base_offset_0 + 64u);
    sint32x2 = vec3<i32>(vec2<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_27 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_27 + 4u) / 4u)])), 0);
    let pulling_offset_28 = (buffer_base_offset_0 + 64u);
    sint32x3 = vec3<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 4u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_28 + 8u) / 4u)])).x;
    let pulling_offset_29 = (buffer_base_offset_0 + 64u);
    sint32x4 = vec4<i32>(bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 0u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 4u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 8u) / 4u)]), bitcast<i32>(tint_pulling_vertex_buffer_0.tint_vertex_data[((pulling_offset_29 + 12u) / 4u)])).xy;
  }
  return vec4<f32>(0.0, 0.0, 0.0, 1.0);
}
)";

  VertexPulling::Config cfg;
  cfg.vertex_state = {{{256,
                        InputStepMode::kVertex,
                        {
                            {VertexFormat::kUint8x2, 64, 0},
                            {VertexFormat::kUint8x4, 64, 1},
                            {VertexFormat::kSint8x2, 64, 2},
                            {VertexFormat::kSint8x4, 64, 3},
                            {VertexFormat::kUnorm8x2, 64, 4},
                            {VertexFormat::kUnorm8x4, 64, 5},
                            {VertexFormat::kSnorm8x2, 64, 6},
                            {VertexFormat::kSnorm8x4, 64, 7},
                            {VertexFormat::kUint16x2, 64, 8},
                            {VertexFormat::kUint16x4, 64, 9},
                            {VertexFormat::kSint16x2, 64, 10},
                            {VertexFormat::kSint16x4, 64, 11},
                            {VertexFormat::kUnorm16x2, 64, 12},
                            {VertexFormat::kUnorm16x4, 64, 13},
                            {VertexFormat::kSnorm16x2, 64, 14},
                            {VertexFormat::kSnorm16x4, 64, 15},
                            {VertexFormat::kFloat16x2, 64, 16},
                            {VertexFormat::kFloat16x4, 64, 17},
                            {VertexFormat::kFloat32, 64, 18},
                            {VertexFormat::kFloat32x2, 64, 19},
                            {VertexFormat::kFloat32x3, 64, 20},
                            {VertexFormat::kFloat32x4, 64, 21},
                            {VertexFormat::kUint32, 64, 22},
                            {VertexFormat::kUint32x2, 64, 23},
                            {VertexFormat::kUint32x3, 64, 24},
                            {VertexFormat::kUint32x4, 64, 25},
                            {VertexFormat::kSint32, 64, 26},
                            {VertexFormat::kSint32x2, 64, 27},
                            {VertexFormat::kSint32x3, 64, 28},
                            {VertexFormat::kSint32x4, 64, 29},
                        }}}};
  cfg.entry_point_name = "main";

  DataMap data;
  data.Add<VertexPulling::Config>(cfg);
  auto got = Run<VertexPulling>(src, data);

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
