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

#include "src/transform/bound_array_accessors_transform.h"

#include "gtest/gtest.h"

namespace tint {
namespace transform {
namespace {

TEST_F(BoundArrayAccessorsTest, Ptrs_Clamp) {
  // var arr : array<i32, 10>;
  // const i : i32 =  1;
  // const p : ptr<function, i32> = arr[i]
  //
  //   -> const p : ptr<function, i32> = arr[clamp(i, 0, 9)]
}

TEST_F(BoundArrayAccessorsTest, Array_Idx_Scalar) {
  // var a : array<f32, 3>
  // a[1];
  //
  // -> a[1]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Array_Idx_Scalar_UintIndex) {
  // var b : u32 = 2;
  // var a : array<f32, 3>
  // a[b];
  //
  // -> a[clamp(b, 0, 2)]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Array_Idx_Expr) {
  // var a : array<f32, 3>
  // a[b + 2 - 3]
  //
  // -> a[clamp((b + 2 - 3), 0, 2)]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Array_Idx_Negative) {
  // var a : array<f32, 3>
  // a[-1]
  //
  // -> a[0]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Array_Idx_OutOfBounds) {
  // var a : array<f32, 3>
  // a[3]
  //
  // -> a[2]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Vector_Idx_Scalar) {
  // var a : vec3<f32>
  // a[1];
  //
  // -> a[1)]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Vector_Idx_Expr) {
  // var a : vec3<f32>
  // a[b + 2 - 3]
  //
  // -> a[clamp((b + 2 - 3), 0, 2)]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Vector_Idx_Negative) {
  // var a : vec3<f32>
  // a[-1]
  //
  // -> a[0]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Vector_Idx_OutOfBounds) {
  // var a : vec3<f32>
  // a[3]
  //
  // -> a[2]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Matrix_Idx_Scalar) {
  // var a : mat3x2<f32>
  // a[2][1];
  //
  // -> a[2][1]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Matrix_Idx_Expr_Column) {
  // var a : mat3x2<f32>
  // a[b + 2 - 3][1]
  //
  // -> a[clamp((b + 2 - 3), 0, 2)][1]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Matrix_Idx_Expr_Row) {
  // var a : mat3x2<f32>
  // a[1][b + 2 - 3]
  //
  // -> a[1][clamp((b + 2 - 3), 0, 2)]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Matrix_Idx_Negative_Column) {
  // var a : mat3x2<f32>
  // a[-1][1]
  //
  // -> a[0][1]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Matrix_Idx_Negative_Row) {
  // var a : mat3x2<f32>
  // a[2][-1]
  //
  // -> a[2][0]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Matrix_Idx_OutOfBounds_Column) {
  // var a : mat3x2<f32>
  // a[5][1]
  //
  // -> a[2][1]
  FAIL();
}

TEST_F(BoundArrayAccessorsTest, Matrix_Idx_OutOfBounds_Row) {
  // var a : mat3x2<f32>
  // a[2][5]
  //
  // -> a[2][1]
  FAIL();
}

// TODO(dsinclair): Implement when constant_id exists
TEST_F(BoundArrayAccessorsTest, DISABLED_Vector_Constant_Id_Clamps) {
  // [[constant_id(1300)]] const idx : i32;
  // var a : vec3<f32>
  // a[idx]
  //
  // -> a[clamp(idx, 0, 2)]
}

// TODO(dsinclair): Implement when constant_id exists
TEST_F(BoundArrayAccessorsTest, DISABLED_Array_Constant_Id_Clamps) {
  // [[constant_id(1300)]] const idx : i32;
  // var a : array<f32, 4>
  // a[idx]
  //
  // -> a[clamp(idx, 0, 3)]
}

// TODO(dsinclair): Implement when constant_id exists
TEST_F(BoundArrayAccessorsTest, DISABLED_Matrix_Column_Constant_Id_Clamps) {
  // [[constant_id(1300)]] const idx : i32;
  // var a : mat3x2<f32>
  // a[idx][1]
  //
  // -> a[clamp(idx, 0, 2)][1]
}

// TODO(dsinclair): Implement when constant_id exists
TEST_F(BoundArrayAccessorsTest, DISABLED_Matrix_Row_Constant_Id_Clamps) {
  // [[constant_id(1300)]] const idx : i32;
  // var a : mat3x2<f32>
  // a[1][idx]
  //
  // -> a[1][clamp(idx, 0, 1)]
}

// TODO(dsinclair): Implement when we have arrayLength for Runtime Arrays
TEST_F(BoundArrayAccessorsTest, DISABLED_RuntimeArray_Clamps) {
  // struct S {
  //   a : f32;
  //   b : array<f32>;
  // }
  // S s;
  // s.b[25]
  //
  // -> s.b[clamp(25, 0, arrayLength(s.b))]
}

// TODO(dsinclair): Clamp atomics when available.
TEST_F(BoundArrayAccessorsTest, DISABLED_Atomics_Clamp) {
  FAIL();
}

// TODO(dsinclair): Clamp texture coord values. Depends on:
// https://github.com/gpuweb/gpuweb/issues/1107
TEST_F(BoundArrayAccessorsTest, DISABLED_TextureCoord_Clamp) {
  FAIL();
}

}  // namespace
}  // namespace transform
}  // namespace tint
