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

#include "src/writer/msl/test_helper.h"

namespace tint {
namespace writer {
namespace msl {
namespace {

using MslGeneratorImplTest = TestHelper;

TEST_F(MslGeneratorImplTest, Emit_Assign) {
  auto* lhs = Var("lhs", ty.i32());
  auto* rhs = Var("rhs", ty.i32());
  auto* assign = Assign(lhs, rhs);
  WrapInFunction(lhs, rhs, assign);

  GeneratorImpl& gen = Build();

  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(assign)) << gen.error();
  EXPECT_EQ(gen.result(), "  lhs = rhs;\n");
}

TEST_F(MslGeneratorImplTest, MatrixTimesEqualsMatrix_Function) {
  auto* lhs = Var("lhs", ty.mat4x4<f32>(), ast::StorageClass::kFunction);
  auto* rhs = Var("rhs", ty.mat4x4<f32>());
  auto* assign = CompoundAssign(lhs, rhs, ast::BinaryOp::kMultiply);
  auto* loop = For(assign, nullptr, nullptr, Block({}));
  WrapInFunction(lhs, rhs, loop);

  GeneratorImpl& gen = Build();

  ASSERT_TRUE(gen.Generate()) << gen.error();
  EXPECT_EQ(gen.result(), R"(#include <metal_stdlib>

using namespace metal;

template<typename T, int K, int N, int M>
void tintMatrixMultiplyAccumulate(thread matrix<T, K, N>& lhs, matrix<T, M, K> rhs) {
  lhs = lhs * rhs;
}

kernel void test_function() {
  float4x4 lhs = float4x4(0.0f);
  float4x4 rhs = float4x4(0.0f);
  for(tintMatrixMultiplyAccumulate(lhs, rhs); ; ) {
  }
  return;
}

)");
}

TEST_F(MslGeneratorImplTest, MatrixTimesEqualsMatrix_Workgroup) {
  auto* lhs = Global("lhs", ty.mat4x4<f32>(), ast::StorageClass::kWorkgroup);
  auto* rhs = Var("rhs", ty.mat4x4<f32>());
  auto* assign = CompoundAssign(lhs, rhs, ast::BinaryOp::kMultiply);
  auto* loop = For(assign, nullptr, nullptr, Block({}));
  WrapInFunction(rhs, loop);

  GeneratorImpl& gen = SanitizeAndBuild();

  ASSERT_TRUE(gen.Generate()) << gen.error();
  EXPECT_EQ(gen.result(), R"(#include <metal_stdlib>

using namespace metal;

template<typename T, int K, int N, int M>
void tintMatrixMultiplyAccumulate(threadgroup matrix<T, K, N>& lhs, matrix<T, M, K> rhs) {
  lhs = lhs * rhs;
}

struct tint_symbol_3 {
  float4x4 lhs;
};

void test_function_inner(uint local_invocation_index, threadgroup float4x4* const tint_symbol) {
  {
    *(tint_symbol) = float4x4();
  }
  threadgroup_barrier(mem_flags::mem_threadgroup);
  float4x4 rhs = float4x4(0.0f);
  for(tintMatrixMultiplyAccumulate(*(tint_symbol), rhs); ; ) {
  }
}

kernel void test_function(threadgroup tint_symbol_3* tint_symbol_2 [[threadgroup(0)]], uint local_invocation_index [[thread_index_in_threadgroup]]) {
  threadgroup float4x4* const tint_symbol_1 = &((*(tint_symbol_2)).lhs);
  test_function_inner(local_invocation_index, tint_symbol_1);
  return;
}

)");
}

TEST_F(MslGeneratorImplTest, MatrixTimesEqualsMatrix_Storage) {
  auto* str = Structure("S", {Member("m", ty.mat4x4<f32>())});
  auto* lhs = Global("lhs", ty.Of(str), ast::StorageClass::kStorage,
                     ast::Access::kReadWrite, GroupAndBinding(0, 0));
  auto* rhs = Var("rhs", ty.mat4x4<f32>());
  auto* assign =
      CompoundAssign(MemberAccessor(lhs, "m"), rhs, ast::BinaryOp::kMultiply);
  auto* loop = For(nullptr, nullptr, assign, Block({}));
  WrapInFunction(rhs, loop);

  GeneratorImpl& gen = SanitizeAndBuild();

  ASSERT_TRUE(gen.Generate()) << gen.error();
  EXPECT_EQ(gen.result(), R"(#include <metal_stdlib>

using namespace metal;

template<typename T, int K, int N, int M>
void tintMatrixMultiplyAccumulate(device matrix<T, K, N>& lhs, matrix<T, M, K> rhs) {
  lhs = lhs * rhs;
}

struct S {
  /* 0x0000 */ float4x4 m;
};

kernel void test_function(device S* tint_symbol [[buffer(0)]]) {
  float4x4 rhs = float4x4(0.0f);
  for(; ; tintMatrixMultiplyAccumulate((*(tint_symbol)).m, rhs)) {
  }
  return;
}

)");
}

TEST_F(MslGeneratorImplTest, FloatModuloEqualsFloat_Function) {
  auto* lhs = Var("lhs", ty.f32(), ast::StorageClass::kFunction);
  auto* rhs = Var("rhs", ty.f32());
  auto* assign = CompoundAssign(lhs, rhs, ast::BinaryOp::kModulo);
  auto* loop = For(assign, nullptr, nullptr, Block({}));
  WrapInFunction(lhs, rhs, loop);

  GeneratorImpl& gen = Build();

  ASSERT_TRUE(gen.Generate()) << gen.error();
  EXPECT_EQ(gen.result(), R"(#include <metal_stdlib>

using namespace metal;

template<typename T>
void tintFloatModuloAccumulate(thread T& lhs, T rhs) {
  lhs = fmod(lhs, rhs);
}
template<typename T, int N>
void tintFloatModuloAccumulate(thread vec<T, N>& lhs, int idx, T rhs) {
  lhs[idx] = fmod(lhs[idx], rhs);
}

kernel void test_function() {
  float lhs = 0.0f;
  float rhs = 0.0f;
  for(tintFloatModuloAccumulate(lhs, rhs); ; ) {
  }
  return;
}

)");
}

TEST_F(MslGeneratorImplTest, FloatModuloEqualsFloat_Workgroup) {
  auto* lhs = Global("lhs", ty.f32(), ast::StorageClass::kWorkgroup);
  auto* rhs = Var("rhs", ty.f32());
  auto* assign = CompoundAssign(lhs, rhs, ast::BinaryOp::kModulo);
  auto* loop = For(assign, nullptr, nullptr, Block({}));
  WrapInFunction(rhs, loop);

  GeneratorImpl& gen = SanitizeAndBuild();

  ASSERT_TRUE(gen.Generate()) << gen.error();
  EXPECT_EQ(gen.result(), R"(#include <metal_stdlib>

using namespace metal;

template<typename T>
void tintFloatModuloAccumulate(threadgroup T& lhs, T rhs) {
  lhs = fmod(lhs, rhs);
}
template<typename T, int N>
void tintFloatModuloAccumulate(threadgroup vec<T, N>& lhs, int idx, T rhs) {
  lhs[idx] = fmod(lhs[idx], rhs);
}

void test_function_inner(uint local_invocation_index, threadgroup float* const tint_symbol) {
  {
    *(tint_symbol) = float();
  }
  threadgroup_barrier(mem_flags::mem_threadgroup);
  float rhs = 0.0f;
  for(tintFloatModuloAccumulate(*(tint_symbol), rhs); ; ) {
  }
}

kernel void test_function(uint local_invocation_index [[thread_index_in_threadgroup]]) {
  threadgroup float tint_symbol_1;
  test_function_inner(local_invocation_index, &(tint_symbol_1));
  return;
}

)");
}

TEST_F(MslGeneratorImplTest, FloatModuloEqualsFloat_Storage) {
  auto* str = Structure("S", {Member("m", ty.vec4<f32>())});
  auto* lhs = Global("lhs", ty.Of(str), ast::StorageClass::kStorage,
                     ast::Access::kReadWrite, GroupAndBinding(0, 0));
  auto* rhs = Var("rhs", ty.vec4<f32>());
  auto* assign =
      CompoundAssign(MemberAccessor(lhs, "m"), rhs, ast::BinaryOp::kModulo);
  auto* loop = For(nullptr, nullptr, assign, Block({}));
  WrapInFunction(rhs, loop);

  GeneratorImpl& gen = SanitizeAndBuild();

  ASSERT_TRUE(gen.Generate()) << gen.error();
  EXPECT_EQ(gen.result(), R"(#include <metal_stdlib>

using namespace metal;

template<typename T>
void tintFloatModuloAccumulate(device T& lhs, T rhs) {
  lhs = fmod(lhs, rhs);
}
template<typename T, int N>
void tintFloatModuloAccumulate(device vec<T, N>& lhs, int idx, T rhs) {
  lhs[idx] = fmod(lhs[idx], rhs);
}

struct S {
  /* 0x0000 */ float4 m;
};

kernel void test_function(device S* tint_symbol [[buffer(0)]]) {
  float4 rhs = 0.0f;
  for(; ; tintFloatModuloAccumulate((*(tint_symbol)).m, rhs)) {
  }
  return;
}

)");
}

TEST_F(MslGeneratorImplTest, FloatModuloEqualsFloat_VectorComponent_Index) {
  auto* str = Structure("S", {Member("m", ty.vec4<f32>())});
  auto* lhs = Global("lhs", ty.Of(str), ast::StorageClass::kStorage,
                     ast::Access::kReadWrite, GroupAndBinding(0, 0));
  auto* assign = CompoundAssign(IndexAccessor(MemberAccessor(lhs, "m"), 1), 2.f,
                                ast::BinaryOp::kModulo);
  auto* loop = For(nullptr, nullptr, assign, Block({}));
  WrapInFunction(loop);

  GeneratorImpl& gen = SanitizeAndBuild();

  ASSERT_TRUE(gen.Generate()) << gen.error();
  EXPECT_EQ(gen.result(), R"(#include <metal_stdlib>

using namespace metal;

template<typename T>
void tintFloatModuloAccumulate(device T& lhs, T rhs) {
  lhs = fmod(lhs, rhs);
}
template<typename T, int N>
void tintFloatModuloAccumulate(device vec<T, N>& lhs, int idx, T rhs) {
  lhs[idx] = fmod(lhs[idx], rhs);
}

struct S {
  /* 0x0000 */ float4 m;
};

kernel void test_function(device S* tint_symbol [[buffer(0)]]) {
  for(; ; tintFloatModuloAccumulate((*(tint_symbol)).m, 1, 2.0f)) {
  }
  return;
}

)");
}

TEST_F(MslGeneratorImplTest, FloatModuloEqualsFloat_VectorComponent_Member) {
  auto* str = Structure("S", {Member("m", ty.vec4<f32>())});
  auto* lhs = Global("lhs", ty.Of(str), ast::StorageClass::kStorage,
                     ast::Access::kReadWrite, GroupAndBinding(0, 0));
  auto* assign = CompoundAssign(MemberAccessor(MemberAccessor(lhs, "m"), "z"),
                                2.f, ast::BinaryOp::kModulo);
  auto* loop = For(nullptr, nullptr, assign, Block({}));
  WrapInFunction(loop);

  GeneratorImpl& gen = SanitizeAndBuild();

  ASSERT_TRUE(gen.Generate()) << gen.error();
  EXPECT_EQ(gen.result(), R"(#include <metal_stdlib>

using namespace metal;

template<typename T>
void tintFloatModuloAccumulate(device T& lhs, T rhs) {
  lhs = fmod(lhs, rhs);
}
template<typename T, int N>
void tintFloatModuloAccumulate(device vec<T, N>& lhs, int idx, T rhs) {
  lhs[idx] = fmod(lhs[idx], rhs);
}

struct S {
  /* 0x0000 */ float4 m;
};

kernel void test_function(device S* tint_symbol [[buffer(0)]]) {
  for(; ; tintFloatModuloAccumulate((*(tint_symbol)).m, 2, 2.0f)) {
  }
  return;
}

)");
}

}  // namespace
}  // namespace msl
}  // namespace writer
}  // namespace tint
