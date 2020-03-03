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

#include "src/ast/as_expression.h"

#include "gtest/gtest.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/type/f32_type.h"
#include "src/type_manager.h"

namespace tint {
namespace ast {

using AsExpressionTest = testing::Test;

TEST_F(AsExpressionTest, Create) {
  auto tm = TypeManager::Instance();

  auto type = tm->Get(std::make_unique<ast::type::F32Type>());
  auto expr = std::make_unique<IdentifierExpression>("expr");

  auto expr_ptr = expr.get();

  AsExpression exp(type, std::move(expr));
  ASSERT_EQ(exp.type(), type);
  ASSERT_EQ(exp.expr(), expr_ptr);

  TypeManager::Destroy();
}

TEST_F(AsExpressionTest, CreateWithSource) {
  auto tm = TypeManager::Instance();

  auto type = tm->Get(std::make_unique<ast::type::F32Type>());
  auto expr = std::make_unique<IdentifierExpression>("expr");

  AsExpression exp(Source{20, 2}, type, std::move(expr));
  auto src = exp.source();
  EXPECT_EQ(src.line, 20);
  EXPECT_EQ(src.column, 2);

  TypeManager::Destroy();
}

TEST_F(AsExpressionTest, IsAs) {
  AsExpression exp;
  EXPECT_TRUE(exp.IsAs());
}

TEST_F(AsExpressionTest, IsValid) {
  auto tm = TypeManager::Instance();

  auto type = tm->Get(std::make_unique<ast::type::F32Type>());
  auto expr = std::make_unique<IdentifierExpression>("expr");

  AsExpression exp(type, std::move(expr));
  EXPECT_TRUE(exp.IsValid());

  TypeManager::Destroy();
}

TEST_F(AsExpressionTest, IsValid_MissingType) {
  auto expr = std::make_unique<IdentifierExpression>("expr");

  AsExpression exp;
  exp.set_expr(std::move(expr));
  EXPECT_FALSE(exp.IsValid());
}

TEST_F(AsExpressionTest, IsValid_MissingIndex) {
  auto tm = TypeManager::Instance();

  auto type = tm->Get(std::make_unique<ast::type::F32Type>());

  AsExpression exp;
  exp.set_type(type);
  EXPECT_FALSE(exp.IsValid());

  TypeManager::Destroy();
}

TEST_F(AsExpressionTest, ToStr) {
  auto tm = TypeManager::Instance();

  auto type = tm->Get(std::make_unique<ast::type::F32Type>());
  auto expr = std::make_unique<IdentifierExpression>("expr");

  AsExpression exp(type, std::move(expr));
  std::ostringstream out;
  exp.to_str(out, 2);

  EXPECT_EQ(out.str(), R"(  As<__f32>{
    Identifier{expr}
  }
)");

  TypeManager::Destroy();
}

}  // namespace ast
}  // namespace tint
