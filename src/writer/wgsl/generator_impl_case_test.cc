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
#include "src/ast/break_statement.h"
#include "src/ast/case_statement.h"
#include "src/ast/context.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/sint_literal.h"
#include "src/ast/type/i32_type.h"
#include "src/writer/wgsl/generator_impl.h"

namespace tint {
namespace writer {
namespace wgsl {
namespace {

class WgslGeneratorImplCaseTest : public testing::Test {
 protected:
  template <typename T, typename... ARGS>
  T* create(ARGS&&... args) {
    return ast_.create<T>(std::forward<ARGS>(args)...);
  }

  ast::Context ast_;
  GeneratorImpl g;
};

TEST_F(WgslGeneratorImplCaseTest, Emit) {
  ast::type::I32Type i32;

  auto body = create<ast::BlockStatement>();
  body->append(create<ast::BreakStatement>());

  ast::CaseSelectorList lit;
  lit.push_back(create<ast::SintLiteral>(&i32, 5));
  ast::CaseStatement c(std::move(lit), std::move(body));

  g.increment_indent();

  ASSERT_TRUE(g.EmitCase(&c)) << g.error();
  EXPECT_EQ(g.result(), R"(  case 5: {
    break;
  }
)");
}

TEST_F(WgslGeneratorImplCaseTest, Emit_MultipleSelectors) {
  ast::type::I32Type i32;

  auto body = create<ast::BlockStatement>();
  body->append(create<ast::BreakStatement>());

  ast::CaseSelectorList lit;
  lit.push_back(create<ast::SintLiteral>(&i32, 5));
  lit.push_back(create<ast::SintLiteral>(&i32, 6));
  ast::CaseStatement c(std::move(lit), std::move(body));

  g.increment_indent();

  ASSERT_TRUE(g.EmitCase(&c)) << g.error();
  EXPECT_EQ(g.result(), R"(  case 5, 6: {
    break;
  }
)");
}

TEST_F(WgslGeneratorImplCaseTest, Emit_Default) {
  auto body = create<ast::BlockStatement>();
  body->append(create<ast::BreakStatement>());
  ast::CaseStatement c(body);

  g.increment_indent();

  ASSERT_TRUE(g.EmitCase(&c)) << g.error();
  EXPECT_EQ(g.result(), R"(  default: {
    break;
  }
)");
}

}  // namespace
}  // namespace wgsl
}  // namespace writer
}  // namespace tint
