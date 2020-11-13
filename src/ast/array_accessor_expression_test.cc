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

#include "src/ast/array_accessor_expression.h"

#include "gtest/gtest.h"
#include "src/ast/context.h"
#include "src/ast/identifier_expression.h"

namespace tint {
namespace ast {
namespace {

class ArrayAccessorExpressionTest : public testing::Test {
 protected:
  ast::Context ctx;
};

TEST_F(ArrayAccessorExpressionTest, Create) {
  auto ary = ctx.create<IdentifierExpression>("ary");
  auto idx = ctx.create<IdentifierExpression>("idx");

  ArrayAccessorExpression exp(ary, idx);
  ASSERT_EQ(exp.array(), ary);
  ASSERT_EQ(exp.idx_expr(), idx);
}
TEST_F(ArrayAccessorExpressionTest, CreateWithSource) {
  auto ary = ctx.create<IdentifierExpression>("ary");
  auto idx = ctx.create<IdentifierExpression>("idx");

  ArrayAccessorExpression exp(Source{Source::Location{20, 2}}, ary, idx);
  auto src = exp.source();
  EXPECT_EQ(src.range.begin.line, 20u);
  EXPECT_EQ(src.range.begin.column, 2u);
}

TEST_F(ArrayAccessorExpressionTest, IsArrayAccessor) {
  ArrayAccessorExpression exp;
  EXPECT_TRUE(exp.IsArrayAccessor());
}

TEST_F(ArrayAccessorExpressionTest, IsValid) {
  auto ary = ctx.create<IdentifierExpression>("ary");
  auto idx = ctx.create<IdentifierExpression>("idx");

  ArrayAccessorExpression exp(ary, idx);
  EXPECT_TRUE(exp.IsValid());
}

TEST_F(ArrayAccessorExpressionTest, IsValid_MissingArray) {
  auto idx = ctx.create<IdentifierExpression>("idx");

  ArrayAccessorExpression exp;
  exp.set_idx_expr(idx);
  EXPECT_FALSE(exp.IsValid());
}

TEST_F(ArrayAccessorExpressionTest, IsValid_MissingIndex) {
  auto ary = ctx.create<IdentifierExpression>("ary");

  ArrayAccessorExpression exp;
  exp.set_array(ary);
  EXPECT_FALSE(exp.IsValid());
}

TEST_F(ArrayAccessorExpressionTest, IsValid_InvalidArray) {
  auto ary = ctx.create<IdentifierExpression>("");
  auto idx = ctx.create<IdentifierExpression>("idx");
  ArrayAccessorExpression exp(ary, idx);
  EXPECT_FALSE(exp.IsValid());
}

TEST_F(ArrayAccessorExpressionTest, IsValid_InvalidIndex) {
  auto ary = ctx.create<IdentifierExpression>("ary");
  auto idx = ctx.create<IdentifierExpression>("");
  ArrayAccessorExpression exp(ary, idx);
  EXPECT_FALSE(exp.IsValid());
}

TEST_F(ArrayAccessorExpressionTest, ToStr) {
  auto ary = ctx.create<IdentifierExpression>("ary");
  auto idx = ctx.create<IdentifierExpression>("idx");

  ArrayAccessorExpression exp(ary, idx);
  std::ostringstream out;
  exp.to_str(out, 2);

  EXPECT_EQ(out.str(), R"(  ArrayAccessor{
    Identifier{ary}
    Identifier{idx}
  }
)");
}

}  // namespace
}  // namespace ast
}  // namespace tint
