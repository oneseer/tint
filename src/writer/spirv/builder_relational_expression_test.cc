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
#include "src/ast/float_literal.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/scalar_constructor_expression.h"
#include "src/ast/type/f32_type.h"
#include "src/ast/type/i32_type.h"
#include "src/ast/type/vector_type.h"
#include "src/writer/spirv/builder.h"
#include "src/ast/int_literal.h"
#include "src/ast/relational_expression.h"
#include "src/writer/spirv/spv_dump.h"
#include "src/context.h"
#include "src/type_determiner.h"

namespace tint {
namespace writer {
namespace spirv {
namespace {

class BuilderTest : public testing::Test {
 public:
  BuilderTest() : td_(&ctx_) {}

  void AddVar(std::unique_ptr<ast::Variable> var) {
    m_.AddGlobalVariable(std::move(var));
  }

  bool SetTypes(ast::Expression* expr) {
    if (!td.Determine(&m_)) {
      return false;
    }
    return td.DetermineResultType(expr);
  }

  std::string type_error() { return td_->error(); }

 private:
  Context ctx_;
  std::unique_ptr<TypeDeterminer> td_;
  Module m_;
};

TEST_F(BuilderTest, Relational_Add_Integer) {
  ast::type::I32Type i32;

  auto lhs = std::make_unique<ast::ScalarConstructorExpression>(
      std::make_unique<ast::IntLiteral>(&i32, 3));
  auto rhs = std::make_unique<ast::ScalarConstructorExpression>(
      std::make_unique<ast::IntLiteral>(&i32, 4));

  ast::RelationalExpression expr(ast::Relation::kAdd,
      std::move(lhs), std::move(rhs));

  ASSERT_TRUE(SetTypes(&expr)) << type_error();

  Builder b;
  b.push_function(Function{});

  ASSERT_EQ(b.GenerateRelationalExpression(&expr), 4) << b.error();
  EXPECT_EQ(DumpInstructions(b.types()), R"(%1 = OpTypeInt 32 1
%2 = OpConstant %1 3
%3 = OpConstant %1 4
)");
  EXPECT_EQ(DumpInstructions(b.functions()[0].instructions()), R"(%4 = OpIAdd %1 %2 %3
)");
}

TEST_F(BuilderTest, Relational_Add_Integer_Vectors) {
  ast::type::I32Type i32;
  ast::type::VectorType vec3(&i32, 3);

  AddVar(std::make_unique<ast::Variable>("vec", ast::StorageClass::kNone, &vec3);

  ast::RelationalExpression expr(ast::Relation::kAdd,
      std::make_unique<ast::IdentifierExpression>("vec"),
      std::make_unique<ast::IdentifierExpression>("vec"));

  ASSERT_TRUE(SetTypes(&expr)) << type_error();

  Builder b;
  b.push_function(Function{});

  ASSERT_EQ(b.GenerateRelationalExpression(&expr), 5) << b.error();
  EXPECT_EQ(DumpInstructions(b.types()), R"(%1 = OpTypeInt 32 1
%2 = OpTypeVector %1 3
)");
  EXPECT_EQ(DumpInstructions(b.functions()[0].instructions()), R"(%6 = OpLoad
  %5 = OpIAdd %2 %
}

TEST_F(BuilderTest, Relational_Add_Float) {
}

TEST_F(BuilderTest, Relational_Add_Float_Vectors) {
}

}  // namespace
}  // namespace spirv
}  // namespace writer
}  // namespace tint
