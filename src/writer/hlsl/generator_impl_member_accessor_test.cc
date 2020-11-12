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

#include "src/ast/array_accessor_expression.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/binary_expression.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/stride_decoration.h"
#include "src/ast/type/array_type.h"
#include "src/ast/type/matrix_type.h"
#include "src/ast/type/struct_type.h"
#include "src/ast/type/vector_type.h"
#include "src/writer/hlsl/test_helper.h"

namespace tint {
namespace writer {
namespace hlsl {
namespace {

using HlslGeneratorImplTest_MemberAccessor = TestHelper;

TEST_F(HlslGeneratorImplTest_MemberAccessor, EmitExpression_MemberAccessor) {
  ast::StructMemberList members;
  append_struct_member_with_offset("mem", &f32, 0);

  auto strct = make_struct(std::move(members));
  ast::type::StructType s("Str", std::move(strct));

  auto str_var = make_decorated_var("str", ast::StorageClass::kPrivate, &s);

  ast::MemberAccessorExpression expr(make_expr("str"), make_expr("mem"));

  gen.register_global(str_var.get());
  mod.AddGlobalVariable(std::move(str_var));

  ASSERT_TRUE(td.DetermineResultType(&expr)) << td.error();
  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "tint_737472.tint_6d656d");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load) {
  // struct Data {
  //   [[offset(0)]] a : i32;
  //   [[offset(4)]] b : f32;
  // };
  // var<storage_buffer> data : Data;
  // data.b;
  //
  // -> asfloat(data.Load(4));

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &i32, 0);
  append_struct_member_with_offset("b", &f32, 4);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  ast::MemberAccessorExpression expr(make_expr("data"), make_expr("b"));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&expr));

  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "asfloat(tint_64617461.Load(4))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load_Int) {
  // struct Data {
  //   [[offset(0)]] a : i32;
  //   [[offset(4)]] b : f32;
  // };
  // var<storage_buffer> data : Data;
  // data.a;
  //
  // -> asint(data.Load(0));

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &i32, 0);
  append_struct_member_with_offset("b", &f32, 4);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  ast::MemberAccessorExpression expr(make_expr("data"), make_expr("a"));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&expr));

  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "asint(tint_64617461.Load(0))");
}
TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Store_Matrix) {
  // struct Data {
  //   [[offset(0)]] z : f32;
  //   [[offset(4)]] a : mat2x3<f32>;
  // };
  // var<storage_buffer> data : Data;
  // mat2x3<f32> b;
  // data.a = b;
  //
  // -> matrix<float, 3, 2> _tint_tmp = b;
  //    data.Store3(4 + 0, asuint(_tint_tmp[0]));
  //    data.Store3(4 + 16, asuint(_tint_tmp[1]));

  ast::type::MatrixType mat(&f32, 3, 2);

  ast::StructMemberList members;
  append_struct_member_with_offset("z", &i32, 0);
  append_struct_member_with_offset("a", &mat, 4);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto b_var = make_var("b", ast::StorageClass::kPrivate, &mat);
  auto coord_var = make_var("data", ast::StorageClass::kStorageBuffer, &s);

  auto lhs = std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                             make_expr("a"));

  ast::AssignmentStatement assign(std::move(lhs), make_expr("b"));

  gen.register_global(coord_var.get());
  gen.register_global(b_var.get());
  mod.AddGlobalVariable(std::move(coord_var));
  mod.AddGlobalVariable(std::move(b_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&assign));

  ASSERT_TRUE(gen.EmitStatement(out, &assign)) << gen.error();
  EXPECT_EQ(result(), R"(matrix<float, 3, 2> tint_5f74696e745f746d70 = tint_62;
tint_64617461.Store3(4 + 0, asuint(tint_5f74696e745f746d70[0]));
tint_64617461.Store3(4 + 16, asuint(tint_5f74696e745f746d70[1]));
)");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Store_Matrix_Empty) {
  // struct Data {
  //   [[offset(0)]] z : f32;
  //   [[offset(4)]] a : mat2x3<f32>;
  // };
  // var<storage_buffer> data : Data;
  // data.a = mat2x3<f32>();
  //
  // -> matrix<float, 3, 2> _tint_tmp = matrix<float, 3, 2>(0.0f, 0.0f, 0.0f,
  // 0.0f, 0.0f, 0.0f);
  //    data.Store3(4 + 0, asuint(_tint_tmp[0]);
  //    data.Store3(4 + 16, asuint(_tint_tmp[1]));

  ast::type::MatrixType mat(&f32, 3, 2);

  ast::StructMemberList members;
  append_struct_member_with_offset("z", &f32, 0);
  append_struct_member_with_offset("a", &mat, 4);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  auto lhs = std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                             make_expr("a"));

  ast::AssignmentStatement assign(std::move(lhs), construct(&mat));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&assign));

  ASSERT_TRUE(gen.EmitStatement(out, &assign)) << gen.error();
  EXPECT_EQ(
      result(),
      R"(matrix<float, 3, 2> tint_5f74696e745f746d70 = matrix<float, 3, 2>(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
tint_64617461.Store3(4 + 0, asuint(tint_5f74696e745f746d70[0]));
tint_64617461.Store3(4 + 16, asuint(tint_5f74696e745f746d70[1]));
)");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load_Matrix) {
  // struct Data {
  //   [[offset(0)]] z : f32;
  //   [[offset(4)]] a : mat3x2<f32>;
  // };
  // var<storage_buffer> data : Data;
  // data.a;
  //
  // -> asfloat(matrix<uint, 2, 3>(data.Load2(4 + 0), data.Load2(4 + 8),
  // data.Load2(4 + 16)));

  ast::type::MatrixType mat(&f32, 2, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("z", &f32, 0);
  append_struct_member_with_offset("a", &mat, 4);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  ast::MemberAccessorExpression expr(make_expr("data"), make_expr("a"));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&expr));

  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(),
            "asfloat(matrix<uint, 2, 3>(tint_64617461.Load2(4 + 0), "
            "tint_64617461.Load2(4 + 8), "
            "tint_64617461.Load2(4 + 16)))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load_Matrix_Nested) {
  // struct Data {
  //   [[offset(0)]] z : f32;
  //   [[offset(4)]] a : mat2x3<f32;
  // };
  // struct Outer {
  //   [[offset(0)]] c : f32;
  //   [[offset(4)]] b : Data;
  // };
  // var<storage_buffer> data : Outer;
  // data.b.a;
  //
  // -> asfloat(matrix<uint, 3, 2>(data.Load3(4 + 0), data.Load3(4 + 16)));

  ast::type::MatrixType mat(&f32, 3, 2);

  ast::StructMemberList members;
  append_struct_member_with_offset("z", &f32, 0);
  append_struct_member_with_offset("a", &mat, 4);

  auto inner_str = make_struct(std::move(members));
  ast::type::StructType inner_s("Data", std::move(inner_str));

  append_struct_member_with_offset("c", &i32, 0);
  append_struct_member_with_offset("b", &inner_s, 4);

  auto outer_str = make_struct(std::move(members));
  ast::type::StructType outer_s("Outer", std::move(outer_str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &outer_s);

  ast::MemberAccessorExpression expr(make_expr("data"), make_expr("a"));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&expr));

  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(),
            "asfloat(matrix<uint, 3, 2>(tint_64617461.Load3(4 + 4 + 0), "
            "tint_64617461.Load3(4 + 4 + 16)))");
}

TEST_F(
    HlslGeneratorImplTest_MemberAccessor,
    EmitExpression_MemberAccessor_StorageBuffer_Load_Matrix_By3_Is_16_Bytes) {
  // struct Data {
  //   [[offset(4)]] a : mat3x3<f32;
  // };
  // var<storage_buffer> data : Data;
  // data.a;
  //
  // -> asfloat(matrix<uint, 3, 3>(data.Load3(0), data.Load3(16),
  // data.Load3(32)));

  ast::type::MatrixType mat(&f32, 3, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &mat, 0);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  ast::MemberAccessorExpression expr(make_expr("data"), make_expr("a"));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&expr));

  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(),
            "asfloat(matrix<uint, 3, 3>(tint_64617461.Load3(0 + 0), "
            "tint_64617461.Load3(0 + 16), "
            "tint_64617461.Load3(0 + 32)))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load_Matrix_Single_Element) {
  // struct Data {
  //   [[offset(0)]] z : f32;
  //   [[offset(16)]] a : mat4x3<f32>;
  // };
  // var<storage_buffer> data : Data;
  // data.a[2][1];
  //
  // -> asfloat(data.Load((2 * 16) + (1 * 4) + 16)))

  ast::type::MatrixType mat(&f32, 3, 4);

  ast::StructMemberList members;
  append_struct_member_with_offset("z", &f32, 0);
  append_struct_member_with_offset("a", &mat, 16);

  auto str = make_struct(std::move(members));
  str->set_members(std::move(members));

  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  ast::ArrayAccessorExpression expr(
      std::make_unique<ast::ArrayAccessorExpression>(
          std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                          make_expr("a")),
          make_expr(2)),
      make_expr(1));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&expr));

  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "asfloat(tint_64617461.Load((4 * 1) + (16 * 2) + 16))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_ArrayAccessor_StorageBuffer_Load_Int_FromArray) {
  // struct Data {
  //   [[offset(0)]] a : [[stride(4)]] array<i32, 5>;
  // };
  // var<storage_buffer> data : Data;
  // data.a[2];
  //
  // -> asint(data.Load((2 * 4));

  ast::type::ArrayType ary(&i32, 5);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(4, Source{}));
  ary.set_decorations(std::move(decos));

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ary, 0);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  ast::ArrayAccessorExpression expr(
      std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                      make_expr("a")),
      make_expr(2));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&expr)) << td.error();

  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "asint(tint_64617461.Load((4 * 2) + 0))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_ArrayAccessor_StorageBuffer_Load_Int_FromArray_ExprIdx) {
  // struct Data {
  //   [[offset(0)]] a : [[stride(4)]] array<i32, 5>;
  // };
  // var<storage_buffer> data : Data;
  // data.a[(2 + 4) - 3];
  //
  // -> asint(data.Load((4 * ((2 + 4) - 3)));

  ast::type::ArrayType ary(&i32, 5);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(4, Source{}));
  ary.set_decorations(std::move(decos));

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ary, 0);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  ast::ArrayAccessorExpression expr(
      std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                      make_expr("a")),
      std::make_unique<ast::BinaryExpression>(
          ast::BinaryOp::kSubtract,
          std::make_unique<ast::BinaryExpression>(ast::BinaryOp::kAdd,
                                                  make_expr(2), make_expr(4)),
          make_expr(3)));

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();
  ASSERT_TRUE(td.DetermineResultType(&expr)) << td.error();

  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "asint(tint_64617461.Load((4 * ((2 + 4) - 3)) + 0))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Store) {
  // struct Data {
  //   [[offset(0)]] a : i32;
  //   [[offset(4)]] b : f32;
  // };
  // var<storage_buffer> data : Data;
  // data.b = 2.3f;
  //
  // -> data.Store(0, asuint(2.0f));

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &i32, 0);
  append_struct_member_with_offset("b", &f32, 4);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  auto lhs = std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                             make_expr("b"));

  ast::AssignmentStatement assign(std::move(lhs), make_expr(2.f));

  ASSERT_TRUE(td.DetermineResultType(&assign));
  ASSERT_TRUE(gen.EmitStatement(out, &assign)) << gen.error();
  EXPECT_EQ(result(), R"(tint_64617461.Store(4, asuint(2.00000000f));
)");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Store_ToArray) {
  // struct Data {
  //   [[offset(0)]] a : [[stride(4)]] array<i32, 5>;
  // };
  // var<storage_buffer> data : Data;
  // data.a[2] = 2;
  //
  // -> data.Store((2 * 4), asuint(2.3f));

  ast::type::ArrayType ary(&i32, 5);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(4, Source{}));
  ary.set_decorations(std::move(decos));

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ary, 0);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  auto lhs = std::make_unique<ast::ArrayAccessorExpression>(
      std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                      make_expr("a")),
      make_expr(2));

  ast::AssignmentStatement assign(std::move(lhs), make_expr(2));

  ASSERT_TRUE(td.DetermineResultType(&assign)) << td.error();
  ASSERT_TRUE(gen.EmitStatement(out, &assign)) << gen.error();
  EXPECT_EQ(result(), R"(tint_64617461.Store((4 * 2) + 0, asuint(2));
)");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Store_Int) {
  // struct Data {
  //   [[offset(0)]] a : i32;
  //   [[offset(4)]] b : f32;
  // };
  // var<storage_buffer> data : Data;
  // data.a = 2;
  //
  // -> data.Store(0, asuint(2));

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &i32, 0);
  append_struct_member_with_offset("b", &f32, 4);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  auto lhs = std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                             make_expr("a"));

  ast::AssignmentStatement assign(std::move(lhs), make_expr(2));

  ASSERT_TRUE(td.DetermineResultType(&assign));
  ASSERT_TRUE(gen.EmitStatement(out, &assign)) << gen.error();
  EXPECT_EQ(result(), R"(tint_64617461.Store(0, asuint(2));
)");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load_Vec3) {
  // struct Data {
  //   [[offset(0)]] a : vec3<i32>;
  //   [[offset(16)]] b : vec3<f32>;
  // };
  // var<storage_buffer> data : Data;
  // data.b;
  //
  // -> asfloat(data.Load(16));

  ast::type::VectorType ivec3(&i32, 3);
  ast::type::VectorType fvec3(&f32, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ivec3, 0);
  append_struct_member_with_offset("b", &fvec3, 16);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  ast::MemberAccessorExpression expr(make_expr("data"), make_expr("b"));

  ASSERT_TRUE(td.DetermineResultType(&expr));
  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "asfloat(tint_64617461.Load3(16))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Store_Vec3) {
  // struct Data {
  //   [[offset(0)]] a : vec3<i32>;
  //   [[offset(16)]] b : vec3<f32>;
  // };
  // var<storage_buffer> data : Data;
  // data.b = vec3<f32>(2.3f, 1.2f, 0.2f);
  //
  // -> data.Store(16, asuint(vector<float, 3>(2.3f, 1.2f, 0.2f)));

  ast::type::VectorType ivec3(&i32, 3);
  ast::type::VectorType fvec3(&f32, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ivec3, 0);
  append_struct_member_with_offset("b", &fvec3, 16);

  auto str = make_struct(std::move(members));
  ast::type::StructType s("Data", std::move(str));

  auto coord_var =
      make_decorated_var("data", ast::StorageClass::kStorageBuffer, &s);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  auto lhs = std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                             make_expr("b"));

  ast::AssignmentStatement assign(std::move(lhs),
                                  construct(&fvec3, 1.f, 2.f, 3.f));

  ASSERT_TRUE(td.DetermineResultType(&assign));
  ASSERT_TRUE(gen.EmitStatement(out, &assign)) << gen.error();
  EXPECT_EQ(
      result(),
      R"(tint_64617461.Store3(16, asuint(vector<float, 3>(1.00000000f, 2.00000000f, 3.00000000f)));
)");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load_MultiLevel) {
  // struct Data {
  //   [[offset(0)]] a : vec3<i32>;
  //   [[offset(16)]] b : vec3<f32>;
  // };
  // struct Pre {
  //   var c : [[stride(32)]] array<Data, 4>;
  // };
  //
  // var<storage_buffer> data : Pre;
  // data.c[2].b
  //
  // -> asfloat(data.Load3(16 + (2 * 32)))

  ast::type::VectorType ivec3(&i32, 3);
  ast::type::VectorType fvec3(&f32, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ivec3, 0);
  append_struct_member_with_offset("b", &fvec3, 16);

  auto str = make_struct(std::move(members));
  ast::type::StructType data("Data", std::move(data_str));

  ast::type::ArrayType ary(&data, 4);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(32, Source{}));
  ary.set_decorations(std::move(decos));

  members.clear();
  append_struct_member_with_offset("c", &ary, 0);

  auto pre_str = make_struct(std::move(members));
  ast::type::StructType pre_struct("Pre", std::move(pre_str));

  auto coord_var = make_decorated_var("data", ast::StorageClass::kStorageBuffer,
                                      &pre_struct);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  ast::MemberAccessorExpression expr(
      std::make_unique<ast::ArrayAccessorExpression>(
          std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                          make_expr("c")),
          make_expr(2)),
      make_expr("b"));

  ASSERT_TRUE(td.DetermineResultType(&expr));
  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "asfloat(tint_64617461.Load3(16 + (32 * 2) + 0))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load_MultiLevel_Swizzle) {
  // struct Data {
  //   [[offset(0)]] a : vec3<i32>;
  //   [[offset(16)]] b : vec3<f32>;
  // };
  // struct Pre {
  //   var c : [[stride(32)]] array<Data, 4>;
  // };
  //
  // var<storage_buffer> data : Pre;
  // data.c[2].b.xy
  //
  // -> asfloat(data.Load3(16 + (2 * 32))).xy

  ast::type::VectorType ivec3(&i32, 3);
  ast::type::VectorType fvec3(&f32, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ivec3, 0);
  append_struct_member_with_offset("b", &fvec3, 16);

  auto str = make_struct(std::move(members));
  ast::type::StructType data("Data", std::move(data_str));

  ast::type::ArrayType ary(&data, 4);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(32, Source{}));
  ary.set_decorations(std::move(decos));

  members.clear();
  append_struct_member_with_offset("c", &ary, 0);

  auto pre_str = make_struct(std::move(members));
  ast::type::StructType pre_struct("Pre", std::move(pre_str));

  auto coord_var = make_decorated_var("data", ast::StorageClass::kStorageBuffer,
                                      &pre_struct);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  ast::MemberAccessorExpression expr(
      std::make_unique<ast::MemberAccessorExpression>(
          std::make_unique<ast::ArrayAccessorExpression>(
              std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                              make_expr("c")),
              make_expr(2)),
          make_expr("b")),
      make_expr("xy"));

  ASSERT_TRUE(td.DetermineResultType(&expr));
  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(), "asfloat(tint_64617461.Load3(16 + (32 * 2) + 0)).xy");
}

TEST_F(
    HlslGeneratorImplTest_MemberAccessor,
    EmitExpression_MemberAccessor_StorageBuffer_Load_MultiLevel_Swizzle_SingleLetter) {  // NOLINT
  // struct Data {
  //   [[offset(0)]] a : vec3<i32>;
  //   [[offset(16)]] b : vec3<f32>;
  // };
  // struct Pre {
  //   var c : [[stride(32)]] array<Data, 4>;
  // };
  //
  // var<storage_buffer> data : Pre;
  // data.c[2].b.g
  //
  // -> asfloat(data.Load((4 * 1) + 16 + (2 * 32) + 0))

  ast::type::VectorType ivec3(&i32, 3);
  ast::type::VectorType fvec3(&f32, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ivec3, 0);
  append_struct_member_with_offset("b", &fvec3, 16);

  auto data_str = make_struct(std::move(members));
  ast::type::StructType data("Data", std::move(data_str));

  ast::type::ArrayType ary(&data, 4);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(32, Source{}));
  ary.set_decorations(std::move(decos));

  members.clear();
  append_struct_member_with_offset("c", &ary, 0);

  auto pre_str = make_struct(std::move(members));
  ast::type::StructType pre_struct("Pre", std::move(pre_str));

  auto coord_var = make_decorated_var("data", ast::StorageClass::kStorageBuffer,
                                      &pre_struct);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  ast::MemberAccessorExpression expr(
      std::make_unique<ast::MemberAccessorExpression>(
          std::make_unique<ast::ArrayAccessorExpression>(
              std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                              make_expr("c")),
              make_expr(2)),
          make_expr("b")),
      make_expr("g"));

  ASSERT_TRUE(td.DetermineResultType(&expr));
  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(),
            "asfloat(tint_64617461.Load((4 * 1) + 16 + (32 * 2) + 0))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Load_MultiLevel_Index) {
  // struct Data {
  //   [[offset(0)]] a : vec3<i32>;
  //   [[offset(16)]] b : vec3<f32>;
  // };
  // struct Pre {
  //   var c : [[stride(32)]] array<Data, 4>;
  // };
  //
  // var<storage_buffer> data : Pre;
  // data.c[2].b[1]
  //
  // -> asfloat(data.Load(4 + 16 + (2 * 32)))

  ast::type::VectorType ivec3(&i32, 3);
  ast::type::VectorType fvec3(&f32, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ivec3, 0);
  append_struct_member_with_offset("b", &fvec3, 16);

  auto data_str = make_struct(std::move(members));
  ast::type::StructType data("Data", std::move(data_str));

  ast::type::ArrayType ary(&data, 4);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(32, Source{}));
  ary.set_decorations(std::move(decos));

  members.clear();
  append_struct_member_with_offset("c", &ary, 0);

  auto pre_str = make_struct(std::move(members));
  ast::type::StructType pre_struct("Pre", std::move(pre_str));

  auto coord_var = make_decorated_var("data", ast::StorageClass::kStorageBuffer,
                                      &pre_struct);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  ast::ArrayAccessorExpression expr(
      std::make_unique<ast::MemberAccessorExpression>(
          std::make_unique<ast::ArrayAccessorExpression>(
              std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                              make_expr("c")),
              make_expr(2)),
          make_expr("b")),
      make_expr(1));

  ASSERT_TRUE(td.DetermineResultType(&expr));
  ASSERT_TRUE(gen.EmitExpression(pre(), out, &expr)) << gen.error();
  EXPECT_EQ(result(),
            "asfloat(tint_64617461.Load((4 * 1) + 16 + (32 * 2) + 0))");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Store_MultiLevel) {
  // struct Data {
  //   [[offset(0)]] a : vec3<i32>;
  //   [[offset(16)]] b : vec3<f32>;
  // };
  // struct Pre {
  //   var c : [[stride(32)]] array<Data, 4>;
  // };
  //
  // var<storage_buffer> data : Pre;
  // data.c[2].b = vec3<f32>(1.f, 2.f, 3.f);
  //
  // -> data.Store3(16 + (2 * 32), asuint(vector<float, 3>(1.0f, 2.0f, 3.0f)));

  ast::type::VectorType ivec3(&i32, 3);
  ast::type::VectorType fvec3(&f32, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ivec3, 0);
  append_struct_member_with_offset("b", &fvec3, 16);

  auto data_str = make_struct(std::move(members));
  ast::type::StructType data("Data", std::move(data_str));

  ast::type::ArrayType ary(&data, 4);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(32, Source{}));
  ary.set_decorations(std::move(decos));

  members.clear();
  append_struct_member_with_offset("c", &ary, 0);

  auto pre_str = make_struct(std::move(members));
  ast::type::StructType pre_struct("Pre", std::move(pre_str));

  auto coord_var = make_decorated_var("data", ast::StorageClass::kStorageBuffer,
                                      &pre_struct);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  auto lhs = std::make_unique<ast::MemberAccessorExpression>(
      std::make_unique<ast::ArrayAccessorExpression>(
          std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                          make_expr("c")),
          make_expr(2)),
      make_expr("b"));

  ast::AssignmentStatement assign(std::move(lhs),
                                  construct(&fvec3, 1.f, 2.f, 3.f));

  ASSERT_TRUE(td.DetermineResultType(&assign));
  ASSERT_TRUE(gen.EmitStatement(out, &assign)) << gen.error();
  EXPECT_EQ(
      result(),
      R"(tint_64617461.Store3(16 + (32 * 2) + 0, asuint(vector<float, 3>(1.00000000f, 2.00000000f, 3.00000000f)));
)");
}

TEST_F(HlslGeneratorImplTest_MemberAccessor,
       EmitExpression_MemberAccessor_StorageBuffer_Store_Swizzle_SingleLetter) {
  // struct Data {
  //   [[offset(0)]] a : vec3<i32>;
  //   [[offset(16)]] b : vec3<f32>;
  // };
  // struct Pre {
  //   var c : [[stride(32)]] array<Data, 4>;
  // };
  //
  // var<storage_buffer> data : Pre;
  // data.c[2].b.y = 1.f;
  //
  // -> data.Store((4 * 1) + 16 + (2 * 32) + 0, asuint(1.0f));

  ast::type::VectorType ivec3(&i32, 3);
  ast::type::VectorType fvec3(&f32, 3);

  ast::StructMemberList members;
  append_struct_member_with_offset("a", &ivec3, 0);
  append_struct_member_with_offset("b", &fvec3, 16);

  auto data_str = make_struct(std::move(members));
  ast::type::StructType data("Data", std::move(data_str));

  ast::type::ArrayType ary(&data, 4);
  ast::ArrayDecorationList decos;
  decos.push_back(std::make_unique<ast::StrideDecoration>(32, Source{}));
  ary.set_decorations(std::move(decos));

  members.clear();
  append_struct_member_with_offset("c", &ary, 0);

  auto pre_str = make_struct(std::move(members));
  ast::type::StructType pre_struct("Pre", std::move(pre_str));

  auto coord_var = make_decorated_var("data", ast::StorageClass::kStorageBuffer,
                                      &pre_struct);

  gen.register_global(coord_var.get());
  mod.AddGlobalVariable(std::move(coord_var));

  ASSERT_TRUE(td.Determine()) << td.error();

  auto lhs = std::make_unique<ast::MemberAccessorExpression>(
      std::make_unique<ast::MemberAccessorExpression>(
          std::make_unique<ast::ArrayAccessorExpression>(
              std::make_unique<ast::MemberAccessorExpression>(make_expr("data"),
                                                              make_expr("c")),
              make_expr(2)),
          make_expr("b")),
      make_expr("y"));

  ast::AssignmentStatement assign(std::move(lhs), make_expr(1.f));

  ASSERT_TRUE(td.DetermineResultType(&assign));
  ASSERT_TRUE(gen.EmitStatement(out, &assign)) << gen.error();
  EXPECT_EQ(
      result(),
      R"(tint_64617461.Store((4 * 1) + 16 + (32 * 2) + 0, asuint(1.00000000f));
)");
}

}  // namespace
}  // namespace hlsl
}  // namespace writer
}  // namespace tint
