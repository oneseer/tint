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
struct vertexUniformBuffer {
  [[offset(0)]]
  mat : mat2x2<f32>;
  [[offset(1)]]
  idx : i32;
  [[offset(2)]]
  flt : f32;
};

[[set(0), binding(0)]] var<uniform> u : vertexUniformBuffer;
[[builtin(position)]] var<out> Position : vec4<f32>;

fn literalMatrixAccess() -> f32 {
    var v : vec2<f32> = mat2x2<f32>(u.mat[0], u.mat[1])[0];
    return v.x;
}

fn variableMatrixAccess() -> f32 {
    var v : vec2<f32> = mat2x2<f32>(u.mat[0], u.mat[1])[u.idx];
    return v.x;
}

fn literalVectorAccess() -> f32 {
    return vec2<f32>(u.mat[0])[0];
}

fn variableVectorAccess() -> f32 {
    return vec2<f32>(u.mat[0])[u.idx];
}

fn literalScalarArrayAccess() -> f32 {
    return array<f32, 2>(u.flt, u.flt)[0];
}

fn variableScalarArrayAccess() -> f32 {
    return array<f32, 2>(u.flt, u.flt)[u.idx];
}

fn literalVectorArrayAccess() -> f32 {
    var v : vec2<f32> = array<vec2<f32>, 2>(u.mat[0], u.mat[1])[0];
    return v.x;
}

fn variableVectorArrayAccess() -> f32 {
    var v : vec2<f32> = array<vec2<f32>, 2>(u.mat[0], u.mat[1])[u.idx];
    return v.x;
}

fn literalVectorArrayAccessChain() -> f32 {
    return array<vec2<f32>, 2>(u.mat[0], u.mat[1])[0].x;
}

fn variableVectorArrayAccessChain() -> f32 {
    return array<vec2<f32>, 2>(u.mat[0], u.mat[1])[u.idx].x;
}

fn allVariableVectorArrayAccessChain() -> f32 {
    return array<vec2<f32>, 2>(u.mat[0], u.mat[1])[u.idx][u.idx];
}

fn literalMatrixArrayAccess() -> f32 {
    var v : vec2<f32> = array<mat2x2<f32>, 2>(u.mat, u.mat)[0][0];
    return v.x;
}

fn literalVariableMatrixArrayAccess() -> f32 {
    var v : vec2<f32> = array<mat2x2<f32>, 2>(u.mat, u.mat)[0][u.idx];
    return v.x;
}

fn allVariableMatrixArrayAccess() -> f32 {
    var v : vec2<f32> = array<mat2x2<f32>, 2>(u.mat, u.mat)[u.idx][u.idx];
    return v.x;
}

fn literalMatrixArrayAccessChain() -> f32 {
    return array<mat2x2<f32>, 2>(u.mat, u.mat)[0][0].x;
}

fn literalVariableLiteralMatrixArrayAccessChain() -> f32 {
    return array<mat2x2<f32>, 2>(u.mat, u.mat)[0][u.idx].x;
}

fn literalVariableVariableMatrixArrayAccessChain() -> f32 {
    return array<mat2x2<f32>, 2>(u.mat, u.mat)[0][u.idx][u.idx];
}

fn allVariableMatrixArrayAccessChain() -> f32 {
    return array<mat2x2<f32>, 2>(u.mat, u.mat)[u.idx][u.idx][u.idx];
}

fn literalMatrix2dArrayAccessChain() -> f32 {
    return array<array<mat2x2<f32>, 2>, 2>(
        array<mat2x2<f32>>(u.mat, u.mat),
        array<mat2x2<f32>>(u.mat, u.mat))[0][0][0].x;
}

// TODO: add array of struct member access test

[[stage(vertex)]]
fn main() -> void {
//  Position = vec4<f32>(constMatrixArray(), uniformSum(), uniformSumWithTemporaries(), uniformSumWithLocalVariables());
}
