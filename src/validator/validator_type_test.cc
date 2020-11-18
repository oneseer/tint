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
#include "spirv/unified1/GLSL.std.450.h"
#include "src/ast/array_accessor_expression.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/binary_expression.h"
#include "src/ast/bool_literal.h"
#include "src/ast/break_statement.h"
#include "src/ast/call_expression.h"
#include "src/ast/call_statement.h"
#include "src/ast/case_statement.h"
#include "src/ast/continue_statement.h"
#include "src/ast/else_statement.h"
#include "src/ast/float_literal.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/if_statement.h"
#include "src/ast/int_literal.h"
#include "src/ast/loop_statement.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/pipeline_stage.h"
#include "src/ast/return_statement.h"
#include "src/ast/scalar_constructor_expression.h"
#include "src/ast/sint_literal.h"
#include "src/ast/stage_decoration.h"
#include "src/ast/stride_decoration.h"
#include "src/ast/struct.h"
#include "src/ast/struct_member.h"
#include "src/ast/struct_member_decoration.h"
#include "src/ast/struct_member_offset_decoration.h"
#include "src/ast/switch_statement.h"
#include "src/ast/type/alias_type.h"
#include "src/ast/type/array_type.h"
#include "src/ast/type/bool_type.h"
#include "src/ast/type/f32_type.h"
#include "src/ast/type/i32_type.h"
#include "src/ast/type/matrix_type.h"
#include "src/ast/type/pointer_type.h"
#include "src/ast/type/struct_type.h"
#include "src/ast/type/vector_type.h"
#include "src/ast/type/void_type.h"
#include "src/ast/type_constructor_expression.h"
#include "src/ast/variable.h"
#include "src/ast/variable_decl_statement.h"
#include "src/type_determiner.h"
#include "src/validator/validator_impl.h"
#include "src/validator/validator_test_helper.h"

namespace tint {
namespace {

class ValidatorTypeTest : public ValidatorTestHelper, public testing::Test {};

TEST_F(ValidatorTypeTest, RuntimeArrayIsLast_Pass) {
  // struct Foo {
  //   [[offset (0)]] vf: f32;
  //   [[offset (0)]] rt: array<f32>;
  // };

  ast::type::F32Type f32;
  ast::type::ArrayType arr(&f32);
  {
    ast::ArrayDecorationList deco;
    deco.push_back(create<ast::StrideDecoration>(4, Source{}));
    arr.set_decorations(deco);
  }

  ast::StructMemberList members;
  {
    ast::StructMemberDecorationList deco;
    deco.push_back(create<ast::StructMemberOffsetDecoration>(0, Source{}));
    members.push_back(create<ast::StructMember>("vf", &f32, deco));
  }
  {
    ast::StructMemberDecorationList deco;
    deco.push_back(create<ast::StructMemberOffsetDecoration>(8, Source{}));
    members.push_back(create<ast::StructMember>(
        Source{Source::Location{12, 34}}, "rt", &arr, deco));
  }
  ast::StructDecorationList decos;
  auto* st = create<ast::Struct>(decos, members);
  ast::type::StructType struct_type("Foo", st);

  // mod()->AddConstructedType(&struct_type);
  // EXPECT_TRUE(v()->ValidateConstructedTypes(mod()->constructed_types()));
}

TEST_F(ValidatorTypeTest, DISABLED_RuntimeArrayIsNotLast_Fail) {
  // struct Foo {
  //   [[offset (0)]] rt: array<f32>;
  //   [[offset (8)]] vf: f32;
  // };

  ast::type::F32Type f32;
  ast::type::ArrayType arr(&f32);
  {
    ast::ArrayDecorationList deco;
    deco.push_back(create<ast::StrideDecoration>(4, Source{}));
    arr.set_decorations(deco);
  }

  ast::StructMemberList members;
  {
    ast::StructMemberDecorationList deco;
    deco.push_back(create<ast::StructMemberOffsetDecoration>(0, Source{}));
    members.push_back(create<ast::StructMember>(
        Source{Source::Location{12, 34}}, "rt", &arr, deco));
  }
  {
    ast::StructMemberDecorationList deco;
    deco.push_back(create<ast::StructMemberOffsetDecoration>(8, Source{}));
    members.push_back(create<ast::StructMember>("vf", &f32, deco));
  }
  ast::StructDecorationList decos;
  auto* st = create<ast::Struct>(decos, members);
  ast::type::StructType struct_type("Foo", st);

  mod()->AddConstructedType(&struct_type);
  // EXPECT_FALSE(v()->ValidateConstructedTypes(mod()->constructed_types()));
  // EXPECT_EQ(v()->error(),
  //           "12:34: v-0015: runtime arrays may only appear as the last member
  //           " "of a struct: 'rt'");
}
}  // namespace
}  // namespace tint
