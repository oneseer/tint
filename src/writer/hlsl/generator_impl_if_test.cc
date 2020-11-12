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

#include "src/ast/else_statement.h"
#include "src/ast/if_statement.h"
#include "src/writer/hlsl/test_helper.h"

namespace tint {
namespace writer {
namespace hlsl {
namespace {

using HlslGeneratorImplTest_If = TestHelper;

TEST_F(HlslGeneratorImplTest_If, Emit_If) {
  ast::IfStatement i(make_expr("cond"), make_block(make_return()));
  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(out, &i)) << gen.error();
  EXPECT_EQ(result(), R"(  if (tint_636f6e64) {
    return;
  }
)");
}

TEST_F(HlslGeneratorImplTest_If, Emit_IfWithElseIf) {
  ast::ElseStatementList elses;
  elses.push_back(std::make_unique<ast::ElseStatement>(
      make_expr("else_cond"), make_block(make_return())));

  ast::IfStatement i(make_expr("cond"), make_block(make_return()));
  i.set_else_statements(std::move(elses));

  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(out, &i)) << gen.error();
  EXPECT_EQ(result(), R"(  if (tint_636f6e64) {
    return;
  } else {
    if (tint_656c73655f636f6e64) {
      return;
    }
  }
)");
}

TEST_F(HlslGeneratorImplTest_If, Emit_IfWithElse) {
  ast::ElseStatementList elses;
  elses.push_back(
      std::make_unique<ast::ElseStatement>(make_block_make_return()));

  ast::IfStatement i(make_expr("cond"), make_block(make_return()));
  i.set_else_statements(std::move(elses));

  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(out, &i)) << gen.error();
  EXPECT_EQ(result(), R"(  if (tint_636f6e64) {
    return;
  } else {
    return;
  }
)");
}

TEST_F(HlslGeneratorImplTest_If, Emit_IfWithMultiple) {
  ast::ElseStatementList elses;
  elses.push_back(std::make_unique<ast::ElseStatement>(
      make_expr("else_cond"), make_block(make_return())));
  elses.push_back(
      std::make_unique<ast::ElseStatement>(make_block(make_return())));

  ast::IfStatement i(make_expr("cond"), make_block(make_return()));
  i.set_else_statements(std::move(elses));

  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(out, &i)) << gen.error();
  EXPECT_EQ(result(), R"(  if (tint_636f6e64) {
    return;
  } else {
    if (tint_656c73655f636f6e64) {
      return;
    } else {
      return;
    }
  }
)");
}

}  // namespace
}  // namespace hlsl
}  // namespace writer
}  // namespace tint
