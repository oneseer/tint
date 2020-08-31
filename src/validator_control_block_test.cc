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

#include "src/validator_impl.h"

#include "gtest/gtest.h"
#include "spirv/unified1/GLSL.std.450.h"
#include "src/ast/case_statement.h"
#include "src/ast/return_statement.h"
#include "src/ast/scalar_constructor_expression.h"
#include "src/ast/sint_literal.h"
#include "src/ast/switch_statement.h"
#include "src/ast/type/i32_type.h"
#include "src/ast/variable.h"
#include "src/ast/variable_decl_statement.h"
#include "src/type_determiner.h"
#include "src/validator_test_helper.h"

namespace tint {
namespace {

class ValidateControlBlockTest : public ValidatorTestHelper,
                                 public testing::Test {};

TEST_F(ValidateControlBlockTest,
       DISABELED_CaseEndedWithOutReturnBreakFallthrough_Fail) {
  // var a : i32 = 2;
  // switch (a) {
  //   case 1: {}
  // }
  ast::type::I32Type i32;
  auto var =
      std::make_unique<ast::Variable>("a", ast::StorageClass::kNone, &i32);
  var->set_constructor(std::make_unique<ast::ScalarConstructorExpression>(
      std::make_unique<ast::SintLiteral>(&i32, 2)));

  auto cond = std::make_unique<ast::IdentifierExpression>("a");
  ast::CaseSelectorList csl;
  csl.push_back(std::make_unique<ast::SintLiteral>(&i32, 1));
  ast::CaseStatementList body;
  body.push_back(std::make_unique<ast::CaseStatement>(
      Source{12, 34}, std::move(csl), std::make_unique<ast::BlockStatement>()));

  auto block = std::make_unique<ast::BlockStatement>();
  block->append(std::make_unique<ast::VariableDeclStatement>(std::move(var)));
  block->append(
      std::make_unique<ast::SwitchStatement>(std::move(cond), std::move(body)));

  EXPECT_TRUE(td()->DetermineStatements(block.get())) << td()->error();
  EXPECT_FALSE(v()->ValidateStatements(block.get()));
  EXPECT_EQ(v()->error(),
            "12:34: v-0008: all members of a switch must end with a return, "
            "break, or fallthrough");
}

TEST_F(ValidateControlBlockTest,
       DISABLED_OneCaseEndedWithOutReturnBreakFallthrough_Fail) {
  // var a : i32 = 2;
  // switch (a) {
  //   case 1: { return; }
  //   case 2: {}
  // }
  ast::type::I32Type i32;
  auto var =
      std::make_unique<ast::Variable>("a", ast::StorageClass::kNone, &i32);
  var->set_constructor(std::make_unique<ast::ScalarConstructorExpression>(
      std::make_unique<ast::SintLiteral>(&i32, 2)));

  ast::CaseStatementList body;
  auto cond = std::make_unique<ast::IdentifierExpression>("a");

  ast::CaseSelectorList csl_1;
  csl_1.push_back(std::make_unique<ast::SintLiteral>(&i32, 1));
  auto case_block_1 = std::make_unique<ast::BlockStatement>();
  case_block_1->append(std::make_unique<ast::ReturnStatement>());
  body.push_back(std::make_unique<ast::CaseStatement>(std::move(csl_1),
                                                      std::move(case_block_1)));

  ast::CaseSelectorList csl_2;
  csl_2.push_back(std::make_unique<ast::SintLiteral>(&i32, 2));
  auto case_block_2 = std::make_unique<ast::BlockStatement>();
  body.push_back(std::make_unique<ast::CaseStatement>(
      Source{12, 34}, std::move(csl_2),
      std::make_unique<ast::BlockStatement>()));

  auto block = std::make_unique<ast::BlockStatement>();
  block->append(std::make_unique<ast::VariableDeclStatement>(std::move(var)));
  block->append(
      std::make_unique<ast::SwitchStatement>(std::move(cond), std::move(body)));

  EXPECT_TRUE(td()->DetermineStatements(block.get())) << td()->error();
  EXPECT_FALSE(v()->ValidateStatements(block.get()));
  EXPECT_EQ(v()->error(),
            "12:34: v-0008: all members of a switch must end with a return, "
            "break, or fallthrough");
}

TEST_F(ValidateControlBlockTest, CaseEndedWithReturn_Pass) {
  // var a : i32 = 2;
  // switch (a) {
  //   case 1: { return; }
  // }
  ast::type::I32Type i32;
  auto var =
      std::make_unique<ast::Variable>("a", ast::StorageClass::kNone, &i32);
  var->set_constructor(std::make_unique<ast::ScalarConstructorExpression>(
      std::make_unique<ast::SintLiteral>(&i32, 2)));

  auto cond = std::make_unique<ast::IdentifierExpression>("a");
  auto case_block = std::make_unique<ast::BlockStatement>();
  case_block->append(std::make_unique<ast::ReturnStatement>());
  ast::CaseSelectorList csl;
  csl.push_back(std::make_unique<ast::SintLiteral>(&i32, 1));
  ast::CaseStatementList body;
  body.push_back(std::make_unique<ast::CaseStatement>(
      Source{12, 34}, std::move(csl), std::move(case_block)));

  auto block = std::make_unique<ast::BlockStatement>();
  block->append(std::make_unique<ast::VariableDeclStatement>(std::move(var)));
  block->append(
      std::make_unique<ast::SwitchStatement>(std::move(cond), std::move(body)));

  EXPECT_TRUE(td()->DetermineStatements(block.get())) << td()->error();
  EXPECT_TRUE(v()->ValidateStatements(block.get())) << v()->error();
}

}  // namespace
}  // namespace tint
