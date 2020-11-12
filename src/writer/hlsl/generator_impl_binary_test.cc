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

#include "src/ast/assignment_statement.h"
#include "src/ast/binary_expression.h"
#include "src/ast/bitcast_expression.h"
#include "src/ast/call_expression.h"
#include "src/ast/call_statement.h"
#include "src/ast/else_statement.h"
#include "src/ast/function.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/if_statement.h"
#include "src/ast/module.h"
#include "src/ast/return_statement.h"
#include "src/ast/scalar_constructor_expression.h"
#include "src/ast/sint_literal.h"
#include "src/ast/type/bool_type.h"
#include "src/ast/type/i32_type.h"
#include "src/ast/type/void_type.h"
#include "src/ast/variable.h"
#include "src/ast/variable_decl_statement.h"
#include "src/writer/hlsl/test_helper.h"

namespace tint {
namespace writer {
namespace hlsl {
namespace {

using HlslGeneratorImplTest_Binary = TestHelper;

struct BinaryData {
  const char* result;
  ast::BinaryOp op;
};
inline std::ostream& operator<<(std::ostream& out, BinaryData data) {
  out << data.op;
  return out;
}

using HlslBinaryTest = TestHelperBase<testing::TestWithParam<BinaryData>>;
TEST_P(HlslBinaryTest, Emit) {
  auto params = GetParam();

  auto left = std::make_unique<ast::IdentifierExpression>("left");
  auto right = std::make_unique<ast::IdentifierExpression>("right");

  ast::BinaryExpression expr(params.op, std::move(left), std::move(right));

  ASSERT_TRUE(gen().EmitExpression(pre(), out(), &expr)) << gen().error();
  EXPECT_EQ(result(), params.result);
}
INSTANTIATE_TEST_SUITE_P(
    HlslGeneratorImplTest,
    HlslBinaryTest,
    testing::Values(
        BinaryData{"(tint_6c656674 & tint_7269676874)", ast::BinaryOp::kAnd},
        BinaryData{"(tint_6c656674 | tint_7269676874)", ast::BinaryOp::kOr},
        BinaryData{"(tint_6c656674 ^ tint_7269676874)", ast::BinaryOp::kXor},
        BinaryData{"(tint_6c656674 == tint_7269676874)", ast::BinaryOp::kEqual},
        BinaryData{"(tint_6c656674 != tint_7269676874)",
                   ast::BinaryOp::kNotEqual},
        BinaryData{"(tint_6c656674 < tint_7269676874)",
                   ast::BinaryOp::kLessThan},
        BinaryData{"(tint_6c656674 > tint_7269676874)",
                   ast::BinaryOp::kGreaterThan},
        BinaryData{"(tint_6c656674 <= tint_7269676874)",
                   ast::BinaryOp::kLessThanEqual},
        BinaryData{"(tint_6c656674 >= tint_7269676874)",
                   ast::BinaryOp::kGreaterThanEqual},
        BinaryData{"(tint_6c656674 << tint_7269676874)",
                   ast::BinaryOp::kShiftLeft},
        BinaryData{"(tint_6c656674 >> tint_7269676874)",
                   ast::BinaryOp::kShiftRight},
        BinaryData{"(tint_6c656674 + tint_7269676874)", ast::BinaryOp::kAdd},
        BinaryData{"(tint_6c656674 - tint_7269676874)",
                   ast::BinaryOp::kSubtract},
        BinaryData{"(tint_6c656674 * tint_7269676874)",
                   ast::BinaryOp::kMultiply},
        BinaryData{"(tint_6c656674 / tint_7269676874)", ast::BinaryOp::kDivide},
        BinaryData{"(tint_6c656674 % tint_7269676874)",
                   ast::BinaryOp::kModulo}));

TEST_F(HlslGeneratorImplTest_Binary, Logical_And) {
  auto left = std::make_unique<ast::IdentifierExpression>("left");
  auto right = std::make_unique<ast::IdentifierExpression>("right");

  ast::BinaryExpression expr(ast::BinaryOp::kLogicalAnd, std::move(left),
                             std::move(right));

  ASSERT_TRUE(gen().EmitExpression(pre(), out(), &expr)) << gen().error();
  EXPECT_EQ(result(), "(tint_5f74696e745f746d70)");
  EXPECT_EQ(pre_result(), R"(bool tint_5f74696e745f746d70 = tint_6c656674;
if (tint_5f74696e745f746d70) {
  tint_5f74696e745f746d70 = tint_7269676874;
}
)");
}

TEST_F(HlslGeneratorImplTest_Binary, Logical_Multi) {
  // (a && b) || (c || d)
  auto a = std::make_unique<ast::IdentifierExpression>("a");
  auto b = std::make_unique<ast::IdentifierExpression>("b");
  auto c = std::make_unique<ast::IdentifierExpression>("c");
  auto d = std::make_unique<ast::IdentifierExpression>("d");

  ast::BinaryExpression expr(
      ast::BinaryOp::kLogicalOr,
      std::make_unique<ast::BinaryExpression>(ast::BinaryOp::kLogicalAnd,
                                              std::move(a), std::move(b)),
      std::make_unique<ast::BinaryExpression>(ast::BinaryOp::kLogicalOr,
                                              std::move(c), std::move(d)));

  ASSERT_TRUE(gen().EmitExpression(pre(), out(), &expr)) << gen().error();
  EXPECT_EQ(result(), "(tint_5f74696e745f746d705f30)");
  EXPECT_EQ(pre_result(), R"(bool tint_5f74696e745f746d70 = tint_61;
if (tint_5f74696e745f746d70) {
  tint_5f74696e745f746d70 = tint_62;
}
bool tint_5f74696e745f746d705f30 = (tint_5f74696e745f746d70);
if (!tint_5f74696e745f746d705f30) {
  bool tint_5f74696e745f746d705f31 = tint_63;
  if (!tint_5f74696e745f746d705f31) {
    tint_5f74696e745f746d705f31 = tint_64;
  }
  tint_5f74696e745f746d705f30 = (tint_5f74696e745f746d705f31);
}
)");
}

TEST_F(HlslGeneratorImplTest_Binary, Logical_Or) {
  auto left = std::make_unique<ast::IdentifierExpression>("left");
  auto right = std::make_unique<ast::IdentifierExpression>("right");

  ast::BinaryExpression expr(ast::BinaryOp::kLogicalOr, std::move(left),
                             std::move(right));

  ASSERT_TRUE(gen().EmitExpression(pre(), out(), &expr)) << gen().error();
  EXPECT_EQ(result(), "(tint_5f74696e745f746d70)");
  EXPECT_EQ(pre_result(), R"(bool tint_5f74696e745f746d70 = tint_6c656674;
if (!tint_5f74696e745f746d70) {
  tint_5f74696e745f746d70 = tint_7269676874;
}
)");
}

TEST_F(HlslGeneratorImplTest_Binary, If_WithLogical) {
  // if (a && b) {
  //   return 1;
  // } else if (b || c) {
  //   return 2;
  // } else {
  //   return 3;
  // }

  ast::type::I32Type i32;

  auto body = std::make_unique<ast::BlockStatement>();
  body->append(std::make_unique<ast::ReturnStatement>(
      std::make_unique<ast::ScalarConstructorExpression>(
          std::make_unique<ast::SintLiteral>(&i32, 3))));
  auto else_stmt = std::make_unique<ast::ElseStatement>(std::move(body));

  body = std::make_unique<ast::BlockStatement>();
  body->append(std::make_unique<ast::ReturnStatement>(
      std::make_unique<ast::ScalarConstructorExpression>(
          std::make_unique<ast::SintLiteral>(&i32, 2))));
  auto else_if_stmt = std::make_unique<ast::ElseStatement>(
      std::make_unique<ast::BinaryExpression>(
          ast::BinaryOp::kLogicalOr,
          std::make_unique<ast::IdentifierExpression>("b"),
          std::make_unique<ast::IdentifierExpression>("c")),
      std::move(body));

  ast::ElseStatementList else_stmts;
  else_stmts.push_back(std::move(else_if_stmt));
  else_stmts.push_back(std::move(else_stmt));

  body = std::make_unique<ast::BlockStatement>();
  body->append(std::make_unique<ast::ReturnStatement>(
      std::make_unique<ast::ScalarConstructorExpression>(
          std::make_unique<ast::SintLiteral>(&i32, 1))));

  ast::IfStatement expr(std::make_unique<ast::BinaryExpression>(
                            ast::BinaryOp::kLogicalAnd,
                            std::make_unique<ast::IdentifierExpression>("a"),
                            std::make_unique<ast::IdentifierExpression>("b")),
                        std::move(body));
  expr.set_else_statements(std::move(else_stmts));

  ASSERT_TRUE(gen().EmitStatement(out(), &expr)) << gen().error();
  EXPECT_EQ(result(), R"(bool tint_5f74696e745f746d70 = tint_61;
if (tint_5f74696e745f746d70) {
  tint_5f74696e745f746d70 = tint_62;
}
if ((tint_5f74696e745f746d70)) {
  return 1;
} else {
  bool tint_5f74696e745f746d705f30 = tint_62;
  if (!tint_5f74696e745f746d705f30) {
    tint_5f74696e745f746d705f30 = tint_63;
  }
  if ((tint_5f74696e745f746d705f30)) {
    return 2;
  } else {
    return 3;
  }
}
)");
}

TEST_F(HlslGeneratorImplTest_Binary, Return_WithLogical) {
  // return (a && b) || c;
  auto a = std::make_unique<ast::IdentifierExpression>("a");
  auto b = std::make_unique<ast::IdentifierExpression>("b");
  auto c = std::make_unique<ast::IdentifierExpression>("c");

  ast::ReturnStatement expr(std::make_unique<ast::BinaryExpression>(
      ast::BinaryOp::kLogicalOr,
      std::make_unique<ast::BinaryExpression>(ast::BinaryOp::kLogicalAnd,
                                              std::move(a), std::move(b)),
      std::move(c)));

  ASSERT_TRUE(gen().EmitStatement(out(), &expr)) << gen().error();
  EXPECT_EQ(result(), R"(bool tint_5f74696e745f746d70 = tint_61;
if (tint_5f74696e745f746d70) {
  tint_5f74696e745f746d70 = tint_62;
}
bool tint_5f74696e745f746d705f30 = (tint_5f74696e745f746d70);
if (!tint_5f74696e745f746d705f30) {
  tint_5f74696e745f746d705f30 = tint_63;
}
return (tint_5f74696e745f746d705f30);
)");
}

TEST_F(HlslGeneratorImplTest_Binary, Assign_WithLogical) {
  // a = (b || c) && d;
  auto a = std::make_unique<ast::IdentifierExpression>("a");
  auto b = std::make_unique<ast::IdentifierExpression>("b");
  auto c = std::make_unique<ast::IdentifierExpression>("c");
  auto d = std::make_unique<ast::IdentifierExpression>("d");

  ast::AssignmentStatement expr(
      std::move(a),
      std::make_unique<ast::BinaryExpression>(
          ast::BinaryOp::kLogicalAnd,
          std::make_unique<ast::BinaryExpression>(ast::BinaryOp::kLogicalOr,
                                                  std::move(b), std::move(c)),
          std::move(d)));

  ASSERT_TRUE(gen().EmitStatement(out(), &expr)) << gen().error();
  EXPECT_EQ(result(), R"(bool tint_5f74696e745f746d70 = tint_62;
if (!tint_5f74696e745f746d70) {
  tint_5f74696e745f746d70 = tint_63;
}
bool tint_5f74696e745f746d705f30 = (tint_5f74696e745f746d70);
if (tint_5f74696e745f746d705f30) {
  tint_5f74696e745f746d705f30 = tint_64;
}
tint_61 = (tint_5f74696e745f746d705f30);
)");
}

TEST_F(HlslGeneratorImplTest_Binary, Decl_WithLogical) {
  // var a : bool = (b && c) || d;
  ast::type::BoolType bool_type;

  auto b = std::make_unique<ast::IdentifierExpression>("b");
  auto c = std::make_unique<ast::IdentifierExpression>("c");
  auto d = std::make_unique<ast::IdentifierExpression>("d");

  auto var = std::make_unique<ast::Variable>("a", ast::StorageClass::kFunction,
                                             &bool_type);
  var->set_constructor(std::make_unique<ast::BinaryExpression>(
      ast::BinaryOp::kLogicalOr,
      std::make_unique<ast::BinaryExpression>(ast::BinaryOp::kLogicalAnd,
                                              std::move(b), std::move(c)),
      std::move(d)));

  ast::VariableDeclStatement expr(std::move(var));

  ASSERT_TRUE(gen().EmitStatement(out(), &expr)) << gen().error();
  EXPECT_EQ(result(), R"(bool tint_5f74696e745f746d70 = tint_62;
if (tint_5f74696e745f746d70) {
  tint_5f74696e745f746d70 = tint_63;
}
bool tint_5f74696e745f746d705f30 = (tint_5f74696e745f746d70);
if (!tint_5f74696e745f746d705f30) {
  tint_5f74696e745f746d705f30 = tint_64;
}
bool tint_61 = (tint_5f74696e745f746d705f30);
)");
}

TEST_F(HlslGeneratorImplTest_Binary, Bitcast_WithLogical) {
  // as<i32>(a && (b || c))
  ast::type::I32Type i32;

  auto a = std::make_unique<ast::IdentifierExpression>("a");
  auto b = std::make_unique<ast::IdentifierExpression>("b");
  auto c = std::make_unique<ast::IdentifierExpression>("c");

  ast::BitcastExpression expr(
      &i32, std::make_unique<ast::BinaryExpression>(
                ast::BinaryOp::kLogicalAnd, std::move(a),
                std::make_unique<ast::BinaryExpression>(
                    ast::BinaryOp::kLogicalOr, std::move(b), std::move(c))));

  ASSERT_TRUE(gen().EmitExpression(pre(), out(), &expr)) << gen().error();
  EXPECT_EQ(pre_result(), R"(bool tint_5f74696e745f746d70 = tint_61;
if (tint_5f74696e745f746d70) {
  bool tint_5f74696e745f746d705f30 = tint_62;
  if (!tint_5f74696e745f746d705f30) {
    tint_5f74696e745f746d705f30 = tint_63;
  }
  tint_5f74696e745f746d70 = (tint_5f74696e745f746d705f30);
}
)");
  EXPECT_EQ(result(), R"(asint((tint_5f74696e745f746d70)))");
}

TEST_F(HlslGeneratorImplTest_Binary, Call_WithLogical) {
  // foo(a && b, c || d, (a || c) && (b || d))

  ast::type::VoidType void_type;

  auto func =
      std::make_unique<ast::Function>("foo", ast::VariableList{}, &void_type);
  mod()->AddFunction(std::move(func));

  ast::ExpressionList params;
  params.push_back(std::make_unique<ast::BinaryExpression>(
      ast::BinaryOp::kLogicalAnd,
      std::make_unique<ast::IdentifierExpression>("a"),
      std::make_unique<ast::IdentifierExpression>("b")));
  params.push_back(std::make_unique<ast::BinaryExpression>(
      ast::BinaryOp::kLogicalOr,
      std::make_unique<ast::IdentifierExpression>("c"),
      std::make_unique<ast::IdentifierExpression>("d")));
  params.push_back(std::make_unique<ast::BinaryExpression>(
      ast::BinaryOp::kLogicalAnd,
      std::make_unique<ast::BinaryExpression>(
          ast::BinaryOp::kLogicalOr,
          std::make_unique<ast::IdentifierExpression>("a"),
          std::make_unique<ast::IdentifierExpression>("c")),
      std::make_unique<ast::BinaryExpression>(
          ast::BinaryOp::kLogicalOr,
          std::make_unique<ast::IdentifierExpression>("b"),
          std::make_unique<ast::IdentifierExpression>("d"))));

  ast::CallStatement expr(std::make_unique<ast::CallExpression>(
      std::make_unique<ast::IdentifierExpression>("foo"), std::move(params)));

  ASSERT_TRUE(gen().EmitStatement(out(), &expr)) << gen().error();
  EXPECT_EQ(result(), R"(bool tint_5f74696e745f746d70 = tint_61;
if (tint_5f74696e745f746d70) {
  tint_5f74696e745f746d70 = tint_62;
}
bool tint_5f74696e745f746d705f30 = tint_63;
if (!tint_5f74696e745f746d705f30) {
  tint_5f74696e745f746d705f30 = tint_64;
}
bool tint_5f74696e745f746d705f31 = tint_61;
if (!tint_5f74696e745f746d705f31) {
  tint_5f74696e745f746d705f31 = tint_63;
}
bool tint_5f74696e745f746d705f32 = (tint_5f74696e745f746d705f31);
if (tint_5f74696e745f746d705f32) {
  bool tint_5f74696e745f746d705f33 = tint_62;
  if (!tint_5f74696e745f746d705f33) {
    tint_5f74696e745f746d705f33 = tint_64;
  }
  tint_5f74696e745f746d705f32 = (tint_5f74696e745f746d705f33);
}
tint_666f6f((tint_5f74696e745f746d70), (tint_5f74696e745f746d705f30), (tint_5f74696e745f746d705f32));
)");
}

}  // namespace
}  // namespace hlsl
}  // namespace writer
}  // namespace tint
