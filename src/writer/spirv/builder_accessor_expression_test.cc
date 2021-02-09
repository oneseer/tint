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

#include "gtest/gtest.h"
#include "src/ast/array_accessor_expression.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/binary_expression.h"
#include "src/ast/float_literal.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/scalar_constructor_expression.h"
#include "src/ast/sint_literal.h"
#include "src/ast/struct.h"
#include "src/ast/struct_member.h"
#include "src/ast/type_constructor_expression.h"
#include "src/ast/uint_literal.h"
#include "src/ast/variable.h"
#include "src/program.h"
#include "src/type/array_type.h"
#include "src/type/f32_type.h"
#include "src/type/i32_type.h"
#include "src/type/struct_type.h"
#include "src/type/u32_type.h"
#include "src/type/vector_type.h"
#include "src/type_determiner.h"
#include "src/writer/spirv/builder.h"
#include "src/writer/spirv/spv_dump.h"
#include "src/writer/spirv/test_helper.h"

namespace tint {
namespace writer {
namespace spirv {
namespace {

class BuilderTest_Accessor : public TestHelper {
 protected:
  ast::Variable* IntVar(std::string name) {
    return Global(name, ast::StorageClass::kFunction, ty.i32());
  }

  ast::Variable* ConstVec2Var(std::string name) {
    return GlobalConst(std::move(name), ast::StorageClass::kFunction,
                       ty.vec2<f32>(), vec2<f32>(0.0f, 0.5f),
                       ast::VariableDecorationList{});
  }

  ast::Variable* Vec2Var(std::string name) {
    return Global(std::move(name), ast::StorageClass::kFunction, ty.vec2<f32>(),
                  vec2<f32>(0.0f, 0.5f), ast::VariableDecorationList{});
  }

  ast::Variable* ConstMat2X2Var(std::string name) {
    return GlobalConst(
        std::move(name), ast::StorageClass::kFunction, ty.mat2x2<f32>(),
        mat2x2<f32>(vec2<f32>(0.0f, 0.5f), vec2<f32>(0.5f, 0.0f)),
        ast::VariableDecorationList{});
  }

  ast::Variable* Mat2X2Var(std::string name) {
    return Global(std::move(name), ast::StorageClass::kFunction,
                  ty.mat2x2<f32>(),
                  mat2x2<f32>(vec2<f32>(0.0f, 0.5f), vec2<f32>(0.5f, 0.0f)),
                  ast::VariableDecorationList{});
  }

  ast::Variable* ConstMatrixArrayVar(std::string name) {
    type::Array* arr = ty.array(ty.mat2x2<f32>(), 2);
    return GlobalConst(
        std::move(name), ast::StorageClass::kFunction, arr,
        Construct(arr,
                  mat2x2<f32>(vec2<f32>(0.0f, 0.5f), vec2<f32>(0.5f, 0.0f)),
                  mat2x2<f32>(vec2<f32>(0.5f, 0.0f), vec2<f32>(0.0f, 0.5f))),
        ast::VariableDecorationList{});
  }

  ast::Variable* MatrixArrayVar(std::string name) {
    return Global(std::move(name), ast::StorageClass::kFunction,
                  ty.array(ty.mat2x2<f32>(), 2));
  }

  // Declare the following struct type:
  // struct TestStruct {
  //   flt : f32;
  //   vec : vec2<f32>;
  //   arr : array<mat2x2<f32>, 2>;
  // };
  type::Struct* TestStructType() {
    auto* s = create<ast::Struct>(
        ast::StructMemberList{Member("flt", ty.f32()),
                              Member("vec", ty.vec2<f32>()),
                              Member("arr", ty.array(ty.mat2x2<f32>(), 2))},
        ast::StructDecorationList{});
    return ty.struct_("TestStruct", s);
  }

  ast::Expression* TestStructConstructor() {
    return Construct(
        TestStructType(), 0.5f, vec2<f32>(0.0f, 0.5f),
        Construct(ty.array(ty.mat2x2<f32>(), 2),
                  mat2x2<f32>(vec2<f32>(0.0f, 0.5f), vec2<f32>(0.0f, 0.5f)),
                  mat2x2<f32>(vec2<f32>(0.0f, 0.5f), vec2<f32>(0.0f, 0.5f))));
  }

  ast::Variable* StructVar(std::string name) {
    return Global(std::move(name), ast::StorageClass::kFunction,
                  TestStructType());
  }

  ast::Variable* ConstStructVar(std::string name) {
    return GlobalConst(std::move(name), ast::StorageClass::kFunction,
                       TestStructType(), TestStructConstructor(),
                       ast::VariableDecorationList{});
  }

  // struct NestedStruct {
  //   inner: TestStruct;
  // };
  type::Struct* NestedStructType() {
    auto* s = create<ast::Struct>(
        ast::StructMemberList{Member("inner", TestStructType())},
        ast::StructDecorationList{});
    return ty.struct_("NestedStruct", s);
  }

  ast::Variable* NestedStructVar(std::string name) {
    return Global(std::move(name), ast::StorageClass::kFunction,
                  NestedStructType());
  }

  ast::Variable* ConstNestedStructVar(std::string name) {
    auto* t = NestedStructType();
    return GlobalConst(std::move(name), ast::StorageClass::kFunction, t,
                       Construct(t, TestStructConstructor()),
                       ast::VariableDecorationList{});
  }

  ast::Variable* NestedStructArrayVar(std::string name) {
    auto* struct_type = NestedStructType();
    type::Array* arr = ty.array(struct_type, 2);
    return Global(std::move(name), ast::StorageClass::kFunction, arr);
  }

  ast::Variable* ConstNestedStructArrayVar(std::string name) {
    auto* struct_type = NestedStructType();
    type::Array* arr = ty.array(struct_type, 2);
    return GlobalConst(
        std::move(name), ast::StorageClass::kFunction, arr,
        Construct(arr, Construct(struct_type, TestStructConstructor()),
                  Construct(struct_type, TestStructConstructor())),
        ast::VariableDecorationList{});
  }

  spirv::Builder* BuildWithFunctionVariables(std::vector<ast::Variable*> vars) {
    spirv::Builder& b = Build();
    b.push_function(Function{});
    for (auto* var : vars) {
      bool generate = b.GenerateFunctionVariable(var);
      EXPECT_TRUE(generate) << b.error();
      if (!generate) {
        return nullptr;
      }
    }
    return &b;
  }
};

TEST_F(BuilderTest_Accessor, Accessor_Mixed_ArrayAndMember) {
  // type C = struct {
  //   baz : vec3<f32>
  // }
  // type B = struct {
  //  bar : C;
  // }
  // type A = struct {
  //   foo : array<B, 3>
  // }
  // var index : array<A, 2>
  // index[0].foo[2].bar.baz.yx

  auto* s =
      create<ast::Struct>(ast::StructMemberList{Member("baz", ty.vec3<f32>())},
                          ast::StructDecorationList{});
  auto* c_type = ty.struct_("C", s);

  s = create<ast::Struct>(ast::StructMemberList{Member("bar", c_type)},
                          ast::StructDecorationList{});
  auto* b_type = ty.struct_("B", s);
  type::Array b_ary_type(b_type, 3, ast::ArrayDecorationList{});
  s = create<ast::Struct>(ast::StructMemberList{Member("foo", &b_ary_type)},
                          ast::StructDecorationList{});
  auto* a_type = ty.struct_("A", s);

  type::Array a_ary_type(a_type, 2, ast::ArrayDecorationList{});
  auto* var = Global("index", ast::StorageClass::kFunction, &a_ary_type);
  auto* expr = MemberAccessor(
      MemberAccessor(
          MemberAccessor(
              IndexAccessor(MemberAccessor(IndexAccessor("index", 0), "foo"),
                            2),
              "bar"),
          "baz"),
      "yx");
  WrapInFunction(expr);

  spirv::Builder& b = Build();

  b.push_function(Function{});
  ASSERT_TRUE(b.GenerateFunctionVariable(var)) << b.error();

  EXPECT_EQ(b.GenerateAccessorExpression(expr), 22u);

  EXPECT_EQ(DumpInstructions(b.types()), R"(%9 = OpTypeFloat 32
%8 = OpTypeVector %9 3
%7 = OpTypeStruct %8
%6 = OpTypeStruct %7
%10 = OpTypeInt 32 0
%11 = OpConstant %10 3
%5 = OpTypeArray %6 %11
%4 = OpTypeStruct %5
%12 = OpConstant %10 2
%3 = OpTypeArray %4 %12
%2 = OpTypePointer Function %3
%13 = OpConstantNull %3
%14 = OpTypeInt 32 1
%15 = OpConstant %14 0
%16 = OpConstant %10 0
%17 = OpConstant %14 2
%19 = OpTypePointer Function %8
%20 = OpTypeVector %9 2
)");
  EXPECT_EQ(DumpInstructions(b.functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %13
)");
  EXPECT_EQ(DumpInstructions(b.functions()[0].instructions()),
            R"(%18 = OpAccessChain %19 %1 %15 %16 %17 %16 %16
%21 = OpLoad %20 %18
%22 = OpVectorShuffle %20 %21 %21 1 0
)");
}

TEST_F(BuilderTest_Accessor, DISABLED_Accessor_NonPointer_Multi) {
  // type A = struct {
  //   a : f32;
  //   b : vec3<f32, 3>;
  // };
  // type B = struct {
  //   c : A;
  // }
  // const b : array<B, 3>;
  // b[2].c.b.yx.x
  //
  // This needs to do an OpCompositeExtract similar to the AccessChain case
}

//// TODO: REMOVE THIS LINE

// Access into a vector value via member expression should use
// OpCompositeExtract.
TEST_F(BuilderTest_Accessor, Vector_Value_MemberAccess) {
  // const v : vec2<f32>;
  // v.x
  auto* v = ConstVec2Var("v");
  auto* expr = MemberAccessor("v", "x");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 6u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%6 = OpCompositeExtract %2 %5 0
)");
}

// Access into a vector pointer via member expression should use
// OpAccessChain.
TEST_F(BuilderTest_Accessor, Vector_Pointer_MemberAccess) {
  // var v : vec2<f32>;
  // v.x
  auto* v = Vec2Var("v");
  auto* expr = MemberAccessor("v", "x");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 11u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
%7 = OpTypePointer Function %1
%8 = OpConstantNull %1
%9 = OpTypeInt 32 0
%10 = OpConstant %9 0
%12 = OpTypePointer Function %2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%6 = OpVariable %7 Function %8
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %6 %5
%11 = OpAccessChain %12 %6 %10
)");
}

// Access into a vector value with a literal index should use
// OpCompositeExtract
TEST_F(BuilderTest_Accessor, Vector_Value_IndexAccess_LiteralIndex) {
  // const v : vec2<f32>;
  // v[0]
  auto* v = ConstVec2Var("v");
  auto* expr = IndexAccessor("v", 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 6u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%6 = OpCompositeExtract %2 %5 0
)");
}

// Access into a vector pointer with a literal index should use
// OpAccessChain.
TEST_F(BuilderTest_Accessor, Vector_Pointer_IndexAccess_LiteralIndex) {
  // var v : vec2<f32>;
  // v[0]
  auto* v = Vec2Var("v");
  auto* expr = IndexAccessor("v", 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 11u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
%7 = OpTypePointer Function %1
%8 = OpConstantNull %1
%9 = OpTypeInt 32 1
%10 = OpConstant %9 0
%12 = OpTypePointer Function %2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%6 = OpVariable %7 Function %8
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %6 %5
%11 = OpAccessChain %12 %6 %10
)");
}

// Access into a vector value with a variable index should use
// OpVectorExtractDynamic
TEST_F(BuilderTest_Accessor, Vector_Value_IndexAccess_VariableIndex) {
  // const v : vec2<f32>;
  // var i : i32;
  // v[i]
  auto* v = ConstVec2Var("v");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor("v", "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 11u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
%8 = OpTypeInt 32 1
%7 = OpTypePointer Function %8
%9 = OpConstantNull %8
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%6 = OpVariable %7 Function %9
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%10 = OpLoad %8 %6
%11 = OpVectorExtractDynamic %2 %5 %10
)");
}

// Access into a vector pointer with a variable index should use
// OpAccessChain.
TEST_F(BuilderTest_Accessor, Vector_Pointer_IndexAccess_VariableIndex) {
  // var v : vec2<f32>;
  // var i : i32;
  // v[i]
  auto* v = Vec2Var("v");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor("v", "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 14u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
%7 = OpTypePointer Function %1
%8 = OpConstantNull %1
%11 = OpTypeInt 32 1
%10 = OpTypePointer Function %11
%12 = OpConstantNull %11
%15 = OpTypePointer Function %2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%6 = OpVariable %7 Function %8
%9 = OpVariable %10 Function %12
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %6 %5
%13 = OpLoad %11 %9
%14 = OpAccessChain %15 %6 %13
)");
}

// Access into a vector value with an arithmetic expression should use
// OpVectorExtractDynamic
TEST_F(BuilderTest_Accessor, Vector_Value_IndexAccess_DynamicIndex) {
  // const v : vec2<f32>;
  // v[1 + 2]
  auto* v = ConstVec2Var("v");
  auto* expr = IndexAccessor("v", Add(1, 2));
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 10u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
%6 = OpTypeInt 32 1
%7 = OpConstant %6 1
%8 = OpConstant %6 2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%9 = OpIAdd %6 %7 %8
%10 = OpVectorExtractDynamic %2 %5 %9
)");
}

// Access into a vector value with a swizzle should use OpVectorShuffle.
TEST_F(BuilderTest_Accessor, Vector_Value_Swizzle) {
  // const v : vec2<f32>;
  // v.yx
  auto* v = ConstVec2Var("v");
  auto* expr = MemberAccessor("v", "yx");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 6u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%6 = OpVectorShuffle %1 %5 %5 1 0
)");
}

// Access into a vector pointer with a swizzle should use
// OpLoad + OpVectorShuffle.
TEST_F(BuilderTest_Accessor, Vector_Pointer_Swizzle) {
  // var v : vec2<f32>;
  // v.yx
  auto* v = Vec2Var("v");
  auto* expr = MemberAccessor("v", "yx");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 10u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
%7 = OpTypePointer Function %1
%8 = OpConstantNull %1
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%6 = OpVariable %7 Function %8
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %6 %5
%9 = OpLoad %1 %6
%10 = OpVectorShuffle %1 %9 %9 1 0
)");
}

// Chain access into a vector value with a swizzle followed by member expression
// should use OpVectorShuffle + OpCompositeExtract
TEST_F(BuilderTest_Accessor, Vector_Value_SwizzleAndMember) {
  // const v : vec2<f32>;
  // v.yx.y
  auto* v = ConstVec2Var("v");
  auto* expr = MemberAccessor(MemberAccessor("v", "yx"), "y");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 7u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%6 = OpVectorShuffle %1 %5 %5 1 0
%7 = OpCompositeExtract %2 %6 1
)");
}

// Chain access into a vector value with a swizzle followed by a variable index
// should use OpVectorShuffle + OpVectorExtractDynamic
TEST_F(BuilderTest_Accessor, Vector_Value_SwizzleAndVariableIndex) {
  // const v : vec2<f32>;
  // var i : i32;
  // v.yx[i]
  auto* v = ConstVec2Var("v");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(MemberAccessor("v", "yx"), "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 12u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
%8 = OpTypeInt 32 1
%7 = OpTypePointer Function %8
%9 = OpConstantNull %8
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%6 = OpVariable %7 Function %9
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%10 = OpVectorShuffle %1 %5 %5 1 0
%11 = OpLoad %8 %6
%12 = OpVectorExtractDynamic %2 %10 %11
)");
}

// Chain access into a vector value with multiple swizzles followed by member
// expression should use OpVectorShuffle + OpVectorShuffle + OpCompositeExtract
TEST_F(BuilderTest_Accessor, Vector_Value_SwizzleAndSwizzleAndMember) {
  // const v : vec2<f32>;
  // v.yx.yx.x
  auto* v = ConstVec2Var("v");
  auto* expr =
      MemberAccessor(MemberAccessor(MemberAccessor("v", "yx"), "yx"), "y");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({v});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 8u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%1 = OpTypeVector %2 2
%3 = OpConstant %2 0
%4 = OpConstant %2 0.5
%5 = OpConstantComposite %1 %3 %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%6 = OpVectorShuffle %1 %5 %5 1 0
%7 = OpVectorShuffle %1 %6 %6 1 0
%8 = OpCompositeExtract %2 %7 1
)");
}

// Access into a matrix value with a literal index should use OpCompositeExtract
TEST_F(BuilderTest_Accessor, Matrix_Value_IndexAccess_LiteralIndex) {
  // const m : mat2x2<f32>;
  // m[0]
  auto* m = ConstMat2X2Var("m");
  auto* expr = IndexAccessor("m", 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 9u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%9 = OpCompositeExtract %2 %8 0
)");
}

// Access into a matrix pointer with a literal index should use OpAccessChain
// and return a vec2
TEST_F(BuilderTest_Accessor, Matrix_Pointer_IndexAccess_LiteralIndex) {
  // var m : mat2x2<f32>;
  // m[0]
  auto* m = Mat2X2Var("m");
  auto* expr = IndexAccessor("m", 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 14u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%10 = OpTypePointer Function %1
%11 = OpConstantNull %1
%12 = OpTypeInt 32 1
%13 = OpConstant %12 0
%15 = OpTypePointer Function %2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %11
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %9 %8
%14 = OpAccessChain %15 %9 %13
)");
}

// Access into a matrix value with a variable index should store the matrix
// in a pointer variable, use OpAccessChain and return a vec2 pointer
TEST_F(BuilderTest_Accessor, Matrix_Value_IndexAccess_VariableIndex) {
  // const m : mat2x2<f32>;
  // var i : i32;
  // m[i]
  auto* m = ConstMat2X2Var("m");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor("m", "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 17u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%11 = OpTypeInt 32 1
%10 = OpTypePointer Function %11
%12 = OpConstantNull %11
%15 = OpTypePointer Function %1
%16 = OpConstantNull %1
%18 = OpTypePointer Function %2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %12
%14 = OpVariable %15 Function %16
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%13 = OpLoad %11 %9
OpStore %14 %8
%17 = OpAccessChain %18 %14 %13
)");
}

// Chain access into subcomponents of a matrix value with literal indices
// should use a single OpCompositeExtract and return a float
TEST_F(BuilderTest_Accessor, Matrix_Value_AccessChain_LiteralIndices) {
  // const m : mat2x2<f32>;
  // m[0][0]
  auto* m = ConstMat2X2Var("m");
  auto* expr = IndexAccessor(IndexAccessor("m", 0), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 9u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%9 = OpCompositeExtract %3 %8 0 0
)");
}

// Chain access into subcomponents of a matrix value with a literal index
// and a vector member expression should use a single OpCompositeExtract and
// return a float
TEST_F(BuilderTest_Accessor, Matrix_Value_AccessChain_LiteralIndexAndMember) {
  // const m : mat2x2<f32>;
  // m[0].x
  auto* m = ConstMat2X2Var("m");
  auto* expr = MemberAccessor(IndexAccessor("m", 0), "x");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 9u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%9 = OpCompositeExtract %3 %8 0 0
)");
}

// Chain access into subcomponents of a matrix value with a variable index
// and a vector member expression should store the matrix in a pointer variable,
// use a single OpAccessChain and return a float pointer
TEST_F(BuilderTest_Accessor, Matrix_Value_AccessChain_VariableIndexAndMember) {
  // const m : mat2x2<f32>;
  // var i : i32;
  // m[i].x
  auto* m = ConstMat2X2Var("m");
  auto* i = IntVar("i");
  auto* expr = MemberAccessor(IndexAccessor("m", "i"), "x");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 19u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%11 = OpTypeInt 32 1
%10 = OpTypePointer Function %11
%12 = OpConstantNull %11
%15 = OpTypePointer Function %1
%16 = OpConstantNull %1
%17 = OpTypeInt 32 0
%18 = OpConstant %17 0
%20 = OpTypePointer Function %3
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %12
%14 = OpVariable %15 Function %16
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%13 = OpLoad %11 %9
OpStore %14 %8
%19 = OpAccessChain %20 %14 %13 %18
)");
}

// Chain access into subcomponents of a matrix pointer with a literal index
// and a vector member expression should use a single OpAccessChain and
// return a float pointer
TEST_F(BuilderTest_Accessor, Matrix_Pointer_AccessChain_LiteralIndices) {
  // var m : mat2x2<f32>;
  // m[0][0]
  auto* m = Mat2X2Var("m");
  auto* expr = IndexAccessor(IndexAccessor("m", 0), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 14u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%10 = OpTypePointer Function %1
%11 = OpConstantNull %1
%12 = OpTypeInt 32 1
%13 = OpConstant %12 0
%15 = OpTypePointer Function %3
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %11
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %9 %8
%14 = OpAccessChain %15 %9 %13 %13
)");
}

// Chain access into subcomponents of a matrix value with literal and variable
// index should store the matrix in a pointer variable and use a single
// OpAccessChain and return a float pointer
TEST_F(BuilderTest_Accessor,
       Matrix_Value_AccessChain_LiteralAndVariableIndices) {
  // const m : mat2x2<f32>;
  // var i : i32;
  // m[0][i]
  auto* m = ConstMat2X2Var("m");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(IndexAccessor("m", 0), "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 18u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%11 = OpTypeInt 32 1
%10 = OpTypePointer Function %11
%12 = OpConstantNull %11
%13 = OpConstant %11 0
%15 = OpTypePointer Function %1
%16 = OpConstantNull %1
%19 = OpTypePointer Function %3
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %12
%14 = OpVariable %15 Function %16
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %14 %8
%17 = OpLoad %11 %9
%18 = OpAccessChain %19 %14 %13 %17
)");
}

// Chain access into subcomponents of a matrix value with a variable then a
// literal index should use store the matrix in a pointer, a single
// OpAccessChain and return a float pointer.
TEST_F(BuilderTest_Accessor,
       Matrix_Value_AccessChain_VariableAndLiteralIndices) {
  // const m : mat2x2<f32>;
  // var i : i32;
  // m[i][0]
  auto* m = ConstMat2X2Var("m");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(IndexAccessor("m", "i"), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 18u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%11 = OpTypeInt 32 1
%10 = OpTypePointer Function %11
%12 = OpConstantNull %11
%15 = OpTypePointer Function %1
%16 = OpConstantNull %1
%17 = OpConstant %11 0
%19 = OpTypePointer Function %3
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %12
%14 = OpVariable %15 Function %16
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%13 = OpLoad %11 %9
OpStore %14 %8
%18 = OpAccessChain %19 %14 %13 %17
)");
}

// Chain access into subcomponents of a matrix value with variable indices
// should store the matrix in a pointer variable, use a single
// OpAccessChain and return a float pointer
TEST_F(BuilderTest_Accessor, Matrix_Value_AccessChain_VariableIndices) {
  // const m : mat2x2<f32>;
  // var i : i32;
  // m[i][i]
  auto* m = ConstMat2X2Var("m");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(IndexAccessor("m", "i"), "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 18u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%11 = OpTypeInt 32 1
%10 = OpTypePointer Function %11
%12 = OpConstantNull %11
%15 = OpTypePointer Function %1
%16 = OpConstantNull %1
%19 = OpTypePointer Function %3
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %12
%14 = OpVariable %15 Function %16
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%13 = OpLoad %11 %9
OpStore %14 %8
%17 = OpLoad %11 %9
%18 = OpAccessChain %19 %14 %13 %17
)");
}

// Chain access into subcomponents into a matrix value with literal index
// and a swizzle should use OpCompositeExtract + OpVectorShuffle +
// OpCompositeExtract
TEST_F(BuilderTest_Accessor,
       Matrix_Value_AccessChain_LiteralIndexAndSwizzleAndLiteralIndex) {
  // const m : mat2x2<f32>;
  // m[0].yx[0]
  auto* m = ConstMat2X2Var("m");
  auto* expr = IndexAccessor(MemberAccessor(IndexAccessor("m", 0), "yx"), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 11u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%9 = OpCompositeExtract %2 %8 0
%10 = OpVectorShuffle %2 %9 %9 1 0
%11 = OpCompositeExtract %3 %10 0
)");
}

// Chain access into subcomponents into a matrix value with literal index ->
// swizzle -> variable index should use OpCompositeExtract + OpVectorShuffle +
// OpVectorExtractDynamic
TEST_F(BuilderTest_Accessor,
       Matrix_Value_AccessChain_LiteralIndexAndSwizzleAndVariableIndex) {
  // const m : mat2x2<f32>;
  // var i : i32;
  // m[0].yx[i]
  auto* m = ConstMat2X2Var("m");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(MemberAccessor(IndexAccessor("m", 0), "yx"), "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 16u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%11 = OpTypeInt 32 1
%10 = OpTypePointer Function %11
%12 = OpConstantNull %11
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %12
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%13 = OpCompositeExtract %2 %8 0
%14 = OpVectorShuffle %2 %13 %13 1 0
%15 = OpLoad %11 %9
%16 = OpVectorExtractDynamic %3 %14 %15
)");
}

// Chain access into subcomponents into a matrix value with variable index ->
// swizzle -> literal index should store the matrix in a pointer variable and
// use OpAccessChain + OpVectorShuffle + OpCompositeExtract
TEST_F(BuilderTest_Accessor,
       Matrix_Value_AccessChain_VariableIndexAndSwizzleAndLiteralIndex) {
  // const m : mat2x2<f32>;
  // var i : i32;
  // m[i].yx[0]
  auto* m = ConstMat2X2Var("m");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(MemberAccessor(IndexAccessor("m", "i"), "yx"), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({m, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 21u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%2 = OpTypeVector %3 2
%1 = OpTypeMatrix %2 2
%4 = OpConstant %3 0
%5 = OpConstant %3 0.5
%6 = OpConstantComposite %2 %4 %5
%7 = OpConstantComposite %2 %5 %4
%8 = OpConstantComposite %1 %6 %7
%11 = OpTypeInt 32 1
%10 = OpTypePointer Function %11
%12 = OpConstantNull %11
%15 = OpTypePointer Function %1
%16 = OpConstantNull %1
%18 = OpTypePointer Function %2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%9 = OpVariable %10 Function %12
%14 = OpVariable %15 Function %16
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%13 = OpLoad %11 %9
OpStore %14 %8
%17 = OpAccessChain %18 %14 %13
%19 = OpLoad %2 %17
%20 = OpVectorShuffle %2 %19 %19 1 0
%21 = OpCompositeExtract %3 %20 0
)");
}

// Access into a matrix array value with a literal index should use
// OpCompositeExtract and return a matrix.
TEST_F(BuilderTest_Accessor, Array_Value_IndexAccess_LiteralIndex) {
  // const a : array<mat2x2<f32>>;
  // a[0]
  auto* a = ConstMatrixArrayVar("a");
  auto* expr = IndexAccessor("a", 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 14u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%3 = OpTypeVector %4 2
%2 = OpTypeMatrix %3 2
%5 = OpTypeInt 32 0
%6 = OpConstant %5 2
%1 = OpTypeArray %2 %6
%7 = OpConstant %4 0
%8 = OpConstant %4 0.5
%9 = OpConstantComposite %3 %7 %8
%10 = OpConstantComposite %3 %8 %7
%11 = OpConstantComposite %2 %9 %10
%12 = OpConstantComposite %2 %10 %9
%13 = OpConstantComposite %1 %11 %12
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%14 = OpCompositeExtract %2 %13 0
)");
}

// Access into a matrix array pointer with a literal index should use
// OpAccessChain and return a matrix pointer.
TEST_F(BuilderTest_Accessor, Array_Pointer_IndexAccess_LiteralIndex) {
  // var a : array<mat2x2<f32>>;
  // a[0]
  auto* a = MatrixArrayVar("a");
  auto* expr = IndexAccessor("a", 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 12u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%6 = OpTypeFloat 32
%5 = OpTypeVector %6 2
%4 = OpTypeMatrix %5 2
%7 = OpTypeInt 32 0
%8 = OpConstant %7 2
%3 = OpTypeArray %4 %8
%2 = OpTypePointer Function %3
%9 = OpConstantNull %3
%10 = OpTypeInt 32 1
%11 = OpConstant %10 0
%13 = OpTypePointer Function %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %9
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%12 = OpAccessChain %13 %1 %11
)");
}

// Access into a matrix array value with a variable index should store the array
// in a pointer variable, use OpAccessChain and return a matrix pointer.
TEST_F(BuilderTest_Accessor, Array_Value_IndexAccess_VariableIndex) {
  // const a : array<mat2x2<f32>>;
  // var i : i32;
  // a[i]
  auto* a = ConstMatrixArrayVar("a");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor("a", "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 22u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%3 = OpTypeVector %4 2
%2 = OpTypeMatrix %3 2
%5 = OpTypeInt 32 0
%6 = OpConstant %5 2
%1 = OpTypeArray %2 %6
%7 = OpConstant %4 0
%8 = OpConstant %4 0.5
%9 = OpConstantComposite %3 %7 %8
%10 = OpConstantComposite %3 %8 %7
%11 = OpConstantComposite %2 %9 %10
%12 = OpConstantComposite %2 %10 %9
%13 = OpConstantComposite %1 %11 %12
%16 = OpTypeInt 32 1
%15 = OpTypePointer Function %16
%17 = OpConstantNull %16
%20 = OpTypePointer Function %1
%21 = OpConstantNull %1
%23 = OpTypePointer Function %2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%14 = OpVariable %15 Function %17
%19 = OpVariable %20 Function %21
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%18 = OpLoad %16 %14
OpStore %19 %13
%22 = OpAccessChain %23 %19 %18
)");
}

// Access into a matrix array pointer with a variable index should use
// OpAccessChain and return a matrix pointer.
TEST_F(BuilderTest_Accessor, Array_Pointer_IndexAccess_VariableIndex) {
  // var a : array<mat2x2<f32>>;
  // var i : i32;
  // a[i]
  auto* a = MatrixArrayVar("a");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor("a", "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 15u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%6 = OpTypeFloat 32
%5 = OpTypeVector %6 2
%4 = OpTypeMatrix %5 2
%7 = OpTypeInt 32 0
%8 = OpConstant %7 2
%3 = OpTypeArray %4 %8
%2 = OpTypePointer Function %3
%9 = OpConstantNull %3
%12 = OpTypeInt 32 1
%11 = OpTypePointer Function %12
%13 = OpConstantNull %12
%16 = OpTypePointer Function %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %9
%10 = OpVariable %11 Function %13
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%14 = OpLoad %12 %10
%15 = OpAccessChain %16 %1 %14
)");
}

// Chain access into a matrix array value with variable indices should use
// a single OpCompositeExract and return a float value.
TEST_F(BuilderTest_Accessor, Array_Value_AccessChain_LiteralIndices) {
  // const a : array<mat2x2<f32>>;
  // a[0][0][0]
  auto* a = ConstMatrixArrayVar("a");
  auto* expr = IndexAccessor(IndexAccessor(IndexAccessor("a", 0), 0), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 14u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%3 = OpTypeVector %4 2
%2 = OpTypeMatrix %3 2
%5 = OpTypeInt 32 0
%6 = OpConstant %5 2
%1 = OpTypeArray %2 %6
%7 = OpConstant %4 0
%8 = OpConstant %4 0.5
%9 = OpConstantComposite %3 %7 %8
%10 = OpConstantComposite %3 %8 %7
%11 = OpConstantComposite %2 %9 %10
%12 = OpConstantComposite %2 %10 %9
%13 = OpConstantComposite %1 %11 %12
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%14 = OpCompositeExtract %4 %13 0 0 0
)");
}

// Chain access into a matrix array value with a variable index should store the
// array in a pointer variable and use a single OpAccessChain and return a float
// pointer.
TEST_F(BuilderTest_Accessor,
       Array_Value_AccessChain_LiteralAndVariableIndices) {
  // const a : array<mat2x2<f32>>;
  // var i : i32;
  // a[0][i][0]
  auto* a = ConstMatrixArrayVar("a");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(IndexAccessor(IndexAccessor("a", 0), "i"), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 23u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%3 = OpTypeVector %4 2
%2 = OpTypeMatrix %3 2
%5 = OpTypeInt 32 0
%6 = OpConstant %5 2
%1 = OpTypeArray %2 %6
%7 = OpConstant %4 0
%8 = OpConstant %4 0.5
%9 = OpConstantComposite %3 %7 %8
%10 = OpConstantComposite %3 %8 %7
%11 = OpConstantComposite %2 %9 %10
%12 = OpConstantComposite %2 %10 %9
%13 = OpConstantComposite %1 %11 %12
%16 = OpTypeInt 32 1
%15 = OpTypePointer Function %16
%17 = OpConstantNull %16
%18 = OpConstant %16 0
%20 = OpTypePointer Function %1
%21 = OpConstantNull %1
%24 = OpTypePointer Function %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%14 = OpVariable %15 Function %17
%19 = OpVariable %20 Function %21
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %19 %13
%22 = OpLoad %16 %14
%23 = OpAccessChain %24 %19 %18 %22 %18
)");
}

// Chain access into a matrix array value with literal indices, followed by a
// swizzle, followed by a literal index should use OpCompositeExtract +
// OpVectorShuffle + OpCompositeExtract.
TEST_F(BuilderTest_Accessor,
       Array_Value_AccessChain_LiteralIndexAndSwizzleAndLiteralIndex) {
  // const a : array<mat2x2<f32>>;
  // a[0][0].yx[0]
  auto* a = ConstMatrixArrayVar("a");
  auto* expr = IndexAccessor(
      MemberAccessor(IndexAccessor(IndexAccessor("a", 0), 0), "yx"), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 16u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%3 = OpTypeVector %4 2
%2 = OpTypeMatrix %3 2
%5 = OpTypeInt 32 0
%6 = OpConstant %5 2
%1 = OpTypeArray %2 %6
%7 = OpConstant %4 0
%8 = OpConstant %4 0.5
%9 = OpConstantComposite %3 %7 %8
%10 = OpConstantComposite %3 %8 %7
%11 = OpConstantComposite %2 %9 %10
%12 = OpConstantComposite %2 %10 %9
%13 = OpConstantComposite %1 %11 %12
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%14 = OpCompositeExtract %3 %13 0 0
%15 = OpVectorShuffle %3 %14 %14 1 0
%16 = OpCompositeExtract %4 %15 0
)");
}

// Chain access into a matrix array value with a variable index, followed by a
// swizzle, followed by a literal index should store the array in a pointer
// variable and use OpAccessChain + OpVectorShuffle + OpCompositeExtract.
TEST_F(BuilderTest_Accessor,
       Array_Value_AccessChain_VariableIndexAndSwizzleAndLiteralIndex) {
  // const a : array<mat2x2<f32>>;
  // var i : i32;
  // a[0][i].yx[0]
  auto* a = ConstMatrixArrayVar("a");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(
      MemberAccessor(IndexAccessor(IndexAccessor("a", 0), "i"), "yx"), 0);
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 27u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%3 = OpTypeVector %4 2
%2 = OpTypeMatrix %3 2
%5 = OpTypeInt 32 0
%6 = OpConstant %5 2
%1 = OpTypeArray %2 %6
%7 = OpConstant %4 0
%8 = OpConstant %4 0.5
%9 = OpConstantComposite %3 %7 %8
%10 = OpConstantComposite %3 %8 %7
%11 = OpConstantComposite %2 %9 %10
%12 = OpConstantComposite %2 %10 %9
%13 = OpConstantComposite %1 %11 %12
%16 = OpTypeInt 32 1
%15 = OpTypePointer Function %16
%17 = OpConstantNull %16
%18 = OpConstant %16 0
%20 = OpTypePointer Function %1
%21 = OpConstantNull %1
%24 = OpTypePointer Function %3
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%14 = OpVariable %15 Function %17
%19 = OpVariable %20 Function %21
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %19 %13
%22 = OpLoad %16 %14
%23 = OpAccessChain %24 %19 %18 %22
%25 = OpLoad %3 %23
%26 = OpVectorShuffle %3 %25 %25 1 0
%27 = OpCompositeExtract %4 %26 0
)");
}

// Chain access into a matrix array value with literal indices, followed by a
// swizzle, followed by a variable index should use OpCompositeExtract +
// OpVectorShuffle + OpVectorExtractDynamic
TEST_F(BuilderTest_Accessor,
       Array_Value_AccessChain_LiteralIndexAndSwizzleAndVariableIndex) {
  // const a : array<mat2x2<f32>>;
  // var i : i32;
  // a[0][0].yx[i]
  auto* a = ConstMatrixArrayVar("a");
  auto* i = IntVar("i");
  auto* expr = IndexAccessor(
      MemberAccessor(IndexAccessor(IndexAccessor("a", 0), 0), "yx"), "i");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 21u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%3 = OpTypeVector %4 2
%2 = OpTypeMatrix %3 2
%5 = OpTypeInt 32 0
%6 = OpConstant %5 2
%1 = OpTypeArray %2 %6
%7 = OpConstant %4 0
%8 = OpConstant %4 0.5
%9 = OpConstantComposite %3 %7 %8
%10 = OpConstantComposite %3 %8 %7
%11 = OpConstantComposite %2 %9 %10
%12 = OpConstantComposite %2 %10 %9
%13 = OpConstantComposite %1 %11 %12
%16 = OpTypeInt 32 1
%15 = OpTypePointer Function %16
%17 = OpConstantNull %16
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%14 = OpVariable %15 Function %17
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%18 = OpCompositeExtract %3 %13 0 0
%19 = OpVectorShuffle %3 %18 %18 1 0
%20 = OpLoad %16 %14
%21 = OpVectorExtractDynamic %4 %19 %20
)");
}

// Access into a struct value via member expression should use
// OpCompositeExtract and return a value.
TEST_F(BuilderTest_Accessor, Struct_Value_MemberAccess) {
  // const s : TestStruct;
  // s.flt
  auto* s = ConstStructVar("s");
  auto* expr = MemberAccessor("s", "flt");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({s});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 14u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%2 = OpTypeFloat 32
%3 = OpTypeVector %2 2
%5 = OpTypeMatrix %3 2
%6 = OpTypeInt 32 0
%7 = OpConstant %6 2
%4 = OpTypeArray %5 %7
%1 = OpTypeStruct %2 %3 %4
%8 = OpConstant %2 0.5
%9 = OpConstant %2 0
%10 = OpConstantComposite %3 %9 %8
%11 = OpConstantComposite %5 %10 %10
%12 = OpConstantComposite %4 %11 %11
%13 = OpConstantComposite %1 %8 %10 %12
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%14 = OpCompositeExtract %2 %13 0
)");
}

// Access into a struct pointer via member expression should use
// OpAccessChain and return a pointer.
TEST_F(BuilderTest_Accessor, Struct_Pointer_MemberAccess) {
  // var s : TestStruct;
  // s.flt
  auto* s = StructVar("s");
  auto* expr = MemberAccessor("s", "flt");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({s});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 12u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%5 = OpTypeVector %4 2
%7 = OpTypeMatrix %5 2
%8 = OpTypeInt 32 0
%9 = OpConstant %8 2
%6 = OpTypeArray %7 %9
%3 = OpTypeStruct %4 %5 %6
%2 = OpTypePointer Function %3
%10 = OpConstantNull %3
%11 = OpConstant %8 0
%13 = OpTypePointer Function %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %10
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%12 = OpAccessChain %13 %1 %11
)");
}

TEST_F(BuilderTest_Accessor, NestedStructs_Value_MemberAccessChain) {
  // const s : NestedStruct;
  // s.inner.flt
  auto* s = ConstNestedStructVar("s");
  auto* expr = MemberAccessor(MemberAccessor("s", "inner"), "flt");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({s});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 16u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%4 = OpTypeVector %3 2
%6 = OpTypeMatrix %4 2
%7 = OpTypeInt 32 0
%8 = OpConstant %7 2
%5 = OpTypeArray %6 %8
%2 = OpTypeStruct %3 %4 %5
%1 = OpTypeStruct %2
%9 = OpConstant %3 0.5
%10 = OpConstant %3 0
%11 = OpConstantComposite %4 %10 %9
%12 = OpConstantComposite %6 %11 %11
%13 = OpConstantComposite %5 %12 %12
%14 = OpConstantComposite %2 %9 %11 %13
%15 = OpConstantComposite %1 %14
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%16 = OpCompositeExtract %3 %15 0 0
)");
}

TEST_F(BuilderTest_Accessor, NestedStructs_Pointer_MemberAccessChain) {
  // var s : NestedStruct;
  // s.inner.flt
  auto* s = NestedStructVar("s");
  auto* expr = MemberAccessor(MemberAccessor("s", "inner"), "flt");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({s});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 13u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%5 = OpTypeFloat 32
%6 = OpTypeVector %5 2
%8 = OpTypeMatrix %6 2
%9 = OpTypeInt 32 0
%10 = OpConstant %9 2
%7 = OpTypeArray %8 %10
%4 = OpTypeStruct %5 %6 %7
%3 = OpTypeStruct %4
%2 = OpTypePointer Function %3
%11 = OpConstantNull %3
%12 = OpConstant %9 0
%14 = OpTypePointer Function %5
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %11
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%13 = OpAccessChain %14 %1 %12 %12
)");
}

TEST_F(BuilderTest_Accessor,
       NestedStructs_Pointer_MemberAccessorChain_WithAlias) {
  // type Inner = struct {
  //   a : f32
  //   b : f32
  // }
  // my_struct {
  //   inner : Inner
  // }
  //
  // var ident : my_struct
  // ident.inner.a
  auto* inner_struct = ty.struct_(
      "Inner", create<ast::Struct>(ast::StructMemberList{Member("a", ty.f32()),
                                                         Member("b", ty.f32())},
                                   ast::StructDecorationList{}));

  auto* alias = ty.alias("Inner", inner_struct);
  auto* s_type = ty.struct_(
      "Outer",
      create<ast::Struct>(ast::StructMemberList{Member("inner", alias)},
                          ast::StructDecorationList{}));

  auto* var = Global("ident", ast::StorageClass::kFunction, s_type);
  auto* expr = MemberAccessor(MemberAccessor("ident", "inner"), "a");
  WrapInFunction(expr);

  spirv::Builder& b = Build();

  b.push_function(Function{});
  ASSERT_TRUE(b.GenerateFunctionVariable(var)) << b.error();

  EXPECT_EQ(b.GenerateAccessorExpression(expr), 9u);

  EXPECT_EQ(DumpInstructions(b.types()), R"(%5 = OpTypeFloat 32
%4 = OpTypeStruct %5 %5
%3 = OpTypeStruct %4
%2 = OpTypePointer Function %3
%6 = OpConstantNull %3
%7 = OpTypeInt 32 0
%8 = OpConstant %7 0
%10 = OpTypePointer Function %5
)");
  EXPECT_EQ(DumpInstructions(b.functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %6
)");
  EXPECT_EQ(DumpInstructions(b.functions()[0].instructions()),
            R"(%9 = OpAccessChain %10 %1 %8 %8
)");
}

TEST_F(BuilderTest_Accessor,
       NestedStructs_Pointer_MemberAccessChain_AssignmentLHS) {
  // var s : NestedStruct;
  // var store : f32 = s.inner.flt;
  // s.inner.flt = 2.0f;
  auto* s = NestedStructVar("s");
  auto* expr = create<ast::AssignmentStatement>(
      MemberAccessor(MemberAccessor("s", "inner"), "flt"), Expr(2.0f));
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({s});
  ASSERT_TRUE(b);

  EXPECT_TRUE(b->GenerateAssignStatement(expr)) << b->error();
  EXPECT_EQ(DumpInstructions(b->types()), R"(%5 = OpTypeFloat 32
%6 = OpTypeVector %5 2
%8 = OpTypeMatrix %6 2
%9 = OpTypeInt 32 0
%10 = OpConstant %9 2
%7 = OpTypeArray %8 %10
%4 = OpTypeStruct %5 %6 %7
%3 = OpTypeStruct %4
%2 = OpTypePointer Function %3
%11 = OpConstantNull %3
%12 = OpConstant %9 0
%14 = OpTypePointer Function %5
%15 = OpConstant %5 2
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %11
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%13 = OpAccessChain %14 %1 %12 %12
OpStore %13 %15
)");
}

TEST_F(BuilderTest_Accessor,
       NestedStructs_Value_MemberAccessChain_AssignmentRHS) {
  // const s : NestedStruct;
  // var store : f32 = s.inner.flt;
  auto* s = ConstNestedStructVar("s");
  auto* store = Global("store", ast::StorageClass::kFunction, ty.f32());
  auto* expr = create<ast::AssignmentStatement>(
      Expr("store"), MemberAccessor(MemberAccessor("s", "inner"), "flt"));
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({s, store});
  ASSERT_TRUE(b);

  EXPECT_TRUE(b->GenerateAssignStatement(expr)) << b->error();
  EXPECT_EQ(DumpInstructions(b->types()), R"(%3 = OpTypeFloat 32
%4 = OpTypeVector %3 2
%6 = OpTypeMatrix %4 2
%7 = OpTypeInt 32 0
%8 = OpConstant %7 2
%5 = OpTypeArray %6 %8
%2 = OpTypeStruct %3 %4 %5
%1 = OpTypeStruct %2
%9 = OpConstant %3 0.5
%10 = OpConstant %3 0
%11 = OpConstantComposite %4 %10 %9
%12 = OpConstantComposite %6 %11 %11
%13 = OpConstantComposite %5 %12 %12
%14 = OpConstantComposite %2 %9 %11 %13
%15 = OpConstantComposite %1 %14
%17 = OpTypePointer Function %3
%18 = OpConstantNull %3
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%16 = OpVariable %17 Function %18
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%19 = OpCompositeExtract %3 %15 0 0
OpStore %16 %19
)");
}

TEST_F(BuilderTest_Accessor,
       NestedStructs_Pointer_MemberAccessChain_AssignmentRHS) {
  // var s : NestedStruct;
  // var store : f32 = s.inner.flt;
  auto* s = NestedStructVar("s");
  auto* store = Global("store", ast::StorageClass::kFunction, ty.f32());
  auto* expr = create<ast::AssignmentStatement>(
      Expr("store"), MemberAccessor(MemberAccessor("s", "inner"), "flt"));
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({s, store});
  ASSERT_TRUE(b);

  EXPECT_TRUE(b->GenerateAssignStatement(expr)) << b->error();
  EXPECT_EQ(DumpInstructions(b->types()), R"(%5 = OpTypeFloat 32
%6 = OpTypeVector %5 2
%8 = OpTypeMatrix %6 2
%9 = OpTypeInt 32 0
%10 = OpConstant %9 2
%7 = OpTypeArray %8 %10
%4 = OpTypeStruct %5 %6 %7
%3 = OpTypeStruct %4
%2 = OpTypePointer Function %3
%11 = OpConstantNull %3
%13 = OpTypePointer Function %5
%14 = OpConstantNull %5
%15 = OpConstant %9 0
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %11
%12 = OpVariable %13 Function %14
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%16 = OpAccessChain %13 %1 %15 %15
%17 = OpLoad %5 %16
OpStore %12 %17
)");
}

// Performing a long chain on a highly nested composite type value using literal
// indices should use a single OpCompositeExtract.
TEST_F(BuilderTest_Accessor,
       NestedStructArray_Value_AccessChain_LongLiteralCombination) {
  // const a : array<NestedStruct, 2>;
  // a[0].inner.arr[0][0].x;
  auto* a = ConstNestedStructArrayVar("a");
  auto* expr = MemberAccessor(
      IndexAccessor(
          IndexAccessor(
              MemberAccessor(MemberAccessor(IndexAccessor("a", 0), "inner"),
                             "arr"),
              0),
          0),
      "x");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 18u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%5 = OpTypeVector %4 2
%7 = OpTypeMatrix %5 2
%8 = OpTypeInt 32 0
%9 = OpConstant %8 2
%6 = OpTypeArray %7 %9
%3 = OpTypeStruct %4 %5 %6
%2 = OpTypeStruct %3
%1 = OpTypeArray %2 %9
%10 = OpConstant %4 0.5
%11 = OpConstant %4 0
%12 = OpConstantComposite %5 %11 %10
%13 = OpConstantComposite %7 %12 %12
%14 = OpConstantComposite %6 %13 %13
%15 = OpConstantComposite %3 %10 %12 %14
%16 = OpConstantComposite %2 %15
%17 = OpConstantComposite %1 %16 %16
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()), "");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%18 = OpCompositeExtract %4 %17 0 0 2 0 0 0
)");
}

// Performing a long chain on a highly nested composite type value using
// variable indices should store the value in a pointer variable and use a
// single OpAccessChain.
TEST_F(BuilderTest_Accessor,
       NestedStructArray_Value_AccessChain_LongVariableCombination) {
  // const a : array<NestedStruct, 2>;
  // var i : i32;
  // a[0].inner.arr[i][0].x;
  auto* a = ConstNestedStructArrayVar("a");
  auto* i = IntVar("i");
  auto* expr = MemberAccessor(
      IndexAccessor(
          IndexAccessor(
              MemberAccessor(MemberAccessor(IndexAccessor("a", 0), "inner"),
                             "arr"),
              "i"),
          0),
      "x");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a, i});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 28u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%4 = OpTypeFloat 32
%5 = OpTypeVector %4 2
%7 = OpTypeMatrix %5 2
%8 = OpTypeInt 32 0
%9 = OpConstant %8 2
%6 = OpTypeArray %7 %9
%3 = OpTypeStruct %4 %5 %6
%2 = OpTypeStruct %3
%1 = OpTypeArray %2 %9
%10 = OpConstant %4 0.5
%11 = OpConstant %4 0
%12 = OpConstantComposite %5 %11 %10
%13 = OpConstantComposite %7 %12 %12
%14 = OpConstantComposite %6 %13 %13
%15 = OpConstantComposite %3 %10 %12 %14
%16 = OpConstantComposite %2 %15
%17 = OpConstantComposite %1 %16 %16
%20 = OpTypeInt 32 1
%19 = OpTypePointer Function %20
%21 = OpConstantNull %20
%22 = OpConstant %20 0
%24 = OpTypePointer Function %1
%25 = OpConstantNull %1
%26 = OpConstant %8 0
%29 = OpTypePointer Function %4
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%18 = OpVariable %19 Function %21
%23 = OpVariable %24 Function %25
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(OpStore %23 %17
%27 = OpLoad %20 %18
%28 = OpAccessChain %29 %23 %22 %26 %9 %27 %22 %26
)");
}

// Performing a long chain on a highly nested composite type pointer using
// literal indices should use a single OpAccessChain.
TEST_F(BuilderTest_Accessor,
       NestedStructArray_Pointer_AccessChain_LongLiteralCombination) {
  // var a : array<NestedStruct, 2>;
  // a[0].inner.arr[0][0].x;
  auto* a = NestedStructArrayVar("a");
  auto* expr = MemberAccessor(
      IndexAccessor(
          IndexAccessor(
              MemberAccessor(MemberAccessor(IndexAccessor("a", 0), "inner"),
                             "arr"),
              0),
          0),
      "x");
  WrapInFunction(expr);

  spirv::Builder* b = BuildWithFunctionVariables({a});
  ASSERT_TRUE(b);

  EXPECT_EQ(b->GenerateAccessorExpression(expr), 16u);
  EXPECT_EQ(DumpInstructions(b->types()), R"(%6 = OpTypeFloat 32
%7 = OpTypeVector %6 2
%9 = OpTypeMatrix %7 2
%10 = OpTypeInt 32 0
%11 = OpConstant %10 2
%8 = OpTypeArray %9 %11
%5 = OpTypeStruct %6 %7 %8
%4 = OpTypeStruct %5
%3 = OpTypeArray %4 %11
%2 = OpTypePointer Function %3
%12 = OpConstantNull %3
%13 = OpTypeInt 32 1
%14 = OpConstant %13 0
%15 = OpConstant %10 0
%17 = OpTypePointer Function %6
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].variables()),
            R"(%1 = OpVariable %2 Function %12
)");
  EXPECT_EQ(DumpInstructions(b->functions()[0].instructions()),
            R"(%16 = OpAccessChain %17 %1 %14 %15 %11 %14 %14 %15
)");
}

}  // namespace
}  // namespace spirv
}  // namespace writer
}  // namespace tint
