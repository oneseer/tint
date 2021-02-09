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
  [[offset(16)]]
  idx : i32;
  [[offset(20)]]
  flt : f32;
};

[[group(0), binding(0)]] var<uniform> u : vertexUniformBuffer;
[[builtin(position)]] var<out> Position : vec4<f32>;

// The following functions define different expression for accessing the contents
// of a composite type. Each function documents the expected SPIR-V op to obtain
// a scalar (f32) from the right-hand-side accessor expression.

struct Child {
  matrices: array<mat2x2<f32>, 2>;
};

struct Parent {
  child: Child;
};

fn makeMatrix() -> mat2x2<f32> {
  return mat2x2<f32>(u.mat[0], u.mat[1]);
}

fn makeMatrixArray() -> array<mat2x2<f32>, 2> {
  return array<mat2x2<f32>, 2>(u.mat, u.mat);
}

fn makeStruct() -> Parent {
    return Parent(Child(makeMatrixArray()));
}

// Expected: OpCompositeExtract
fn literalMatrixAccess() -> f32 {
    return makeMatrix()[0].x;
}

// Expected: OpCompositeExtract
fn literalMatrixAccessFromConstLocalVariable() -> f32 {
    const m : mat2x2<f32> = makeMatrix();
    return m[0].x;
}

// Expected: OpCompositeExtract
fn literalMatrixAccessFromLocalVariable() -> f32 {
    var m : mat2x2<f32> = makeMatrix();
    return m[0].x;
}

// Expected: OpAccessChain
fn variableMatrixAccess() -> f32 {
    return makeMatrix()[u.idx].x;
}

// Expected: OpCompositeExtract
fn literalVectorAccess() -> f32 {
    return vec2<f32>(u.mat[0])[0];
}

// Expected: OpVectorExtractDynamic
fn variableVectorAccess() -> f32 {
    return vec2<f32>(u.mat[0])[u.idx];
}

// Expected: OpCompositeExtract
fn literalScalarArrayAccess() -> f32 {
    return array<f32, 2>(u.flt, u.flt)[0];
}

// Expected: OpAccessChain
fn variableScalarArrayAccess() -> f32 {
    return array<f32, 2>(u.flt, u.flt)[u.idx];
}

// Expected: OpCompositeExtract
fn literalVectorArrayAccess() -> f32 {
    return array<vec2<f32>, 2>(u.mat[0], u.mat[1])[0].x;
}

// Expected: OpCompositeExtract
fn literalVectorArrayAccessFromConstLocalVariable() -> f32 {
    const a : array<vec2<f32>, 2> = array<vec2<f32>, 2>(u.mat[0], u.mat[1]);
    return a[0].x;
}

// Expected: OpAccessChain
fn variableVectorArrayAccess() -> f32 {
    return array<vec2<f32>, 2>(u.mat[0], u.mat[1])[u.idx].x;
}

// Expected: OpAccessChain
fn allVariableVectorArrayAccessChain() -> f32 {
    return array<vec2<f32>, 2>(u.mat[0], u.mat[1])[u.idx][u.idx];
}

// Expected: OpCompositeExtract
fn literalMatrixArrayAccess() -> f32 {
    return makeMatrixArray()[0][0].x;
}

// Expected: OpAccessChain
fn literalVariableMatrixArrayAccess() -> f32 {
    return makeMatrixArray()[0][u.idx].x;
}

// Expected: OpAccessChain
fn allVariableMatrixArrayAccess() -> f32 {
    return makeMatrixArray()[u.idx][u.idx][u.idx];
}

// Expected: OpCompositeExtract
fn literalMatrixArrayAccessFromConstLocalVariable() -> f32 {
    const a : array<mat2x2<f32>, 2> = makeMatrixArray();
    return a[0][0][0];
}

// Expected: OpAccessChain
fn literalMatrixArrayAccessFromLocalVariable() -> f32 {
    var a : array<mat2x2<f32>, 2> = makeMatrixArray();
    return a[0][0][0];
}

// Expected: OpCompositeExtract + OpVectorShuffle + OpCompositeExtract
fn literalIndexChainWithSwizzle() -> f32 {
    return makeMatrixArray()[0][0].yx.x;
}

// Expected: OpCompositeExtract + OpVectorShuffle + OpVectorExtractDynamic
fn literalAndVariableIndexChainsWithSwizzle() -> f32 {
    return makeMatrixArray()[0][0].yx[u.idx];
}

// Expected: OpAccessChain + OpVectorShuffle + OpCompositeExtract
fn variableAndLiteralIndexChainsWithSwizzle() -> f32 {
    return makeMatrixArray()[0][u.idx].yx[0];
}

// Expected: OpAccessChain + OpVectorShuffle + OpVectorExtractDynamic
fn allVariableIndexChainsWithSwizzle() -> f32 {
    return makeMatrixArray()[u.idx][u.idx].yx[u.idx];
}

// TODO(armansito): Uncomment once https://bugs.chromium.org/p/tint/issues/detail?id=493 is fixed.
//fn literalMatrix2dArrayAccessChain() -> f32 {
//    return array<array<mat2x2<f32>, 2>, 2>(
//        array<mat2x2<f32>>(u.mat, u.mat),
//        array<mat2x2<f32>>(u.mat, u.mat))[0][0][0].x;
//}

// Expected: OpCompositeExtract
fn structMemberAccessChain() -> f32 {
    return makeStruct().child.matrices[0][0].x;
}

// Expected: OpAccessChain
fn structMemberAccessChainFromLocalVariable() -> f32 {
    var s : Parent = makeStruct();
    return s.child.matrices[0][0].x;
}

// Expected: OpCompositeExtract
fn structArrayAccessChain() -> f32 {
    return array<Parent, 2>(makeStruct(), makeStruct())[0].child.matrices[0][0].x;
}

[[stage(vertex)]]
fn main() -> void {
}
