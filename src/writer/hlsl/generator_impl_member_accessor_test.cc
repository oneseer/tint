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

#include <memory>

#include "gtest/gtest.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/module.h"
#include "src/writer/hlsl/generator_impl.h"

namespace tint {
namespace writer {
namespace hlsl {
namespace {

using HlslGeneratorImplTest = testing::Test;

TEST_F(HlslGeneratorImplTest, EmitExpression_MemberAccessor) {
  auto str = std::make_unique<ast::IdentifierExpression>("str");
  auto mem = std::make_unique<ast::IdentifierExpression>("mem");

  ast::MemberAccessorExpression expr(std::move(str), std::move(mem));

  ast::Module m;
  GeneratorImpl g(&m);
  ASSERT_TRUE(g.EmitExpression(&expr)) << g.error();
  EXPECT_EQ(g.result(), "str.mem");
}

TEST_F(HlslGeneratorImplTest, EmitExpression_MemberAccessor_StorageBuffer_Load) {
  // struct Data {
  //   var a : f32;
  // };
  // var<storage_buffer> data : Data;
  // var b : f32 = data.a;
  //
  // -> float b = asfloat(data.Load(0));
  FAIL();
}

TEST_F(HlslGeneratorImplTest, EmitExpression_MemberAccessor_StorageBuffer_Store) {
  // struct Data {
  //   var a : f32;
  // };
  // var<storage_buffer> data : Data;
  // data.a = 2.3f;
  //
  // -> data.Store(0, asuint(2.3f));

  FAIL();
}

TEST_F(HlslGeneratorImplTest, EmitExpression_MemberAccessor_StorageBuffer_Load_Vec3) {
  // struct Data {
  //   var a : vec3<f32>;
  // };
  // var<storage_buffer> data : Data;
  // var b : vec3<f32> = data.a;
  //
  // -> float3 b = asfloat(data.Load(0));
  FAIL();
}

TEST_F(HlslGeneratorImplTest, EmitExpression_MemberAccessor_StorageBuffer_Store_Vec3) {
  // struct Data {
  //   var a : vec3<f32>;
  // };
  // var<storage_buffer> data : Data;
  // data.a = vec3<f32>(2.3f, 1.2f, 0.2f);
  //
  // -> data.Store(0, asuint(vector<float, 3>(2.3f, 1.2f, 0.2f)));
  FAIL();
}

TEST_F(HlslGeneratorImplTest, EmitExpression_MemberAccessor_StorageBuffer_Load_MultiLevel) {
  FAIL();
}

TEST_F(HlslGeneratorImplTest, EmitExpression_MemberAccessor_StorageBuffer_Store_MultiLevel) {
  FAIL();
}

}  // namespace
}  // namespace hlsl
}  // namespace writer
}  // namespace tint
