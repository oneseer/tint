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

[[block]]
struct vertexUniformBuffer1 {
  [[offset(0)]]
  transform : mat2x2<f32>;
};
[[block]]
struct vertexUniformBuffer2 {
  [[offset(0)]]
  transform : mat2x2<f32>;
};

[[group(0), binding(0)]] var<uniform> uniforms1 : vertexUniformBuffer1;
[[group(1), binding(0)]] var<uniform> uniforms2 : vertexUniformBuffer2;

[[builtin(position)]] var<out> Position : vec4<f32>;
[[builtin(vertex_index)]] var<in> VertexIndex : i32;

[[stage(vertex)]]
fn main() -> void {
  var indexable : array<vec2<f32>, 3> =
      array<vec2<f32>, 3>(vec2<f32>(-1.0, 1.0), vec2<f32>(1.0, 1.0), vec2<f32>(-1.0, -1.0));
  const m1 : mat2x2<f32> = uniforms1.transform;
  const m2 : mat2x2<f32> = uniforms2.transform;

  const vertex : vec2<f32> = indexable[VertexIndex];
  const transformed : vec2<f32> = (mat2x2<f32>((m1[0u] + m2[0]), (m1[1u] + m2[1])) * vertex);
  Position = vec4<f32>(transformed.xy, 0.0, 1.0);
}
