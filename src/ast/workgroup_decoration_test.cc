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

#include "src/ast/workgroup_decoration.h"

#include "src/ast/stage_decoration.h"
#include "src/ast/test_helper.h"

namespace tint {
namespace ast {
namespace {

using WorkgroupDecorationTest = TestHelper;

TEST_F(WorkgroupDecorationTest, Creation_1param) {
  auto* d = Workgroup(2);
  ast::Expression* x = nullptr;
  ast::Expression* y = nullptr;
  ast::Expression* z = nullptr;
  std::tie(x, y, z) = d->values();
  ASSERT_NE(x, nullptr);
  auto* x_scalar = x->As<ast::ScalarConstructorExpression>();
  ASSERT_TRUE(x_scalar);
  ASSERT_TRUE(x_scalar->literal()->Is<ast::IntLiteral>());
  EXPECT_EQ(x_scalar->literal()->As<ast::IntLiteral>()->value_as_u32(), 2u);

  EXPECT_EQ(y, nullptr);
  EXPECT_EQ(z, nullptr);
}
TEST_F(WorkgroupDecorationTest, Creation_2param) {
  auto* d = Workgroup(2, 4);
  ast::Expression* x = nullptr;
  ast::Expression* y = nullptr;
  ast::Expression* z = nullptr;
  std::tie(x, y, z) = d->values();
  ASSERT_NE(x, nullptr);
  auto* x_scalar = x->As<ast::ScalarConstructorExpression>();
  ASSERT_TRUE(x_scalar);
  ASSERT_TRUE(x_scalar->literal()->Is<ast::IntLiteral>());
  EXPECT_EQ(x_scalar->literal()->As<ast::IntLiteral>()->value_as_u32(), 2u);

  ASSERT_NE(y, nullptr);
  auto* y_scalar = y->As<ast::ScalarConstructorExpression>();
  ASSERT_TRUE(y_scalar);
  ASSERT_TRUE(y_scalar->literal()->Is<ast::IntLiteral>());
  EXPECT_EQ(y_scalar->literal()->As<ast::IntLiteral>()->value_as_u32(), 4u);

  EXPECT_EQ(z, nullptr);
}

TEST_F(WorkgroupDecorationTest, Creation_3param) {
  auto* d = Workgroup(2, 4, 6);
  ast::Expression* x = nullptr;
  ast::Expression* y = nullptr;
  ast::Expression* z = nullptr;
  std::tie(x, y, z) = d->values();
  ASSERT_NE(x, nullptr);
  auto* x_scalar = x->As<ast::ScalarConstructorExpression>();
  ASSERT_TRUE(x_scalar);
  ASSERT_TRUE(x_scalar->literal()->Is<ast::IntLiteral>());
  EXPECT_EQ(x_scalar->literal()->As<ast::IntLiteral>()->value_as_u32(), 2u);

  ASSERT_NE(y, nullptr);
  auto* y_scalar = y->As<ast::ScalarConstructorExpression>();
  ASSERT_TRUE(y_scalar);
  ASSERT_TRUE(y_scalar->literal()->Is<ast::IntLiteral>());
  EXPECT_EQ(y_scalar->literal()->As<ast::IntLiteral>()->value_as_u32(), 4u);

  ASSERT_NE(z, nullptr);
  auto* z_scalar = z->As<ast::ScalarConstructorExpression>();
  ASSERT_TRUE(z_scalar);
  ASSERT_TRUE(z_scalar->literal()->Is<ast::IntLiteral>());
  EXPECT_EQ(z_scalar->literal()->As<ast::IntLiteral>()->value_as_u32(), 6u);
}

TEST_F(WorkgroupDecorationTest, Creation_WithIdentifier) {
  auto* d = Workgroup(2, 4, "depth");
  ast::Expression* x = nullptr;
  ast::Expression* y = nullptr;
  ast::Expression* z = nullptr;
  std::tie(x, y, z) = d->values();
  ASSERT_NE(x, nullptr);
  auto* x_scalar = x->As<ast::ScalarConstructorExpression>();
  ASSERT_TRUE(x_scalar);
  ASSERT_TRUE(x_scalar->literal()->Is<ast::IntLiteral>());
  EXPECT_EQ(x_scalar->literal()->As<ast::IntLiteral>()->value_as_u32(), 2u);

  ASSERT_NE(y, nullptr);
  auto* y_scalar = y->As<ast::ScalarConstructorExpression>();
  ASSERT_TRUE(y_scalar);
  ASSERT_TRUE(y_scalar->literal()->Is<ast::IntLiteral>());
  EXPECT_EQ(y_scalar->literal()->As<ast::IntLiteral>()->value_as_u32(), 4u);

  ASSERT_NE(z, nullptr);
  auto* z_ident = z->As<ast::IdentifierExpression>();
  ASSERT_TRUE(z_ident);
  EXPECT_EQ(Symbols().NameFor(z_ident->symbol()), "depth");
}

TEST_F(WorkgroupDecorationTest, Is) {
  Decoration* d = Workgroup(2, 4, 6);
  EXPECT_TRUE(d->Is<WorkgroupDecoration>());
  EXPECT_FALSE(d->Is<StageDecoration>());
}

TEST_F(WorkgroupDecorationTest, ToStr) {
  auto* d = Workgroup(2, 4, "depth");
  EXPECT_EQ(str(d), R"(WorkgroupDecoration{
  ScalarConstructor[not set]{2}
  ScalarConstructor[not set]{4}
  Identifier[not set]{depth}
}
)");
}

}  // namespace
}  // namespace ast
}  // namespace tint
