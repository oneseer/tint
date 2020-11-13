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
#include <vector>

#include "gtest/gtest.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/module.h"
#include "src/context.h"
#include "src/writer/msl/generator_impl.h"

namespace tint {
namespace writer {
namespace msl {
namespace {

class MslGeneratorImplAssignTest : public testing::Test {
 protected:
  template <typename T, typename... ARGS>
  T* create(ARGS&&... args) {
    return ctx.create<T>(std::forward<ARGS>(args)...);
  }

  Context ctx;
  ast::Module mod;
  GeneratorImpl g{&mod};
};

TEST_F(MslGeneratorImplAssignTest, Emit) {
  auto lhs = create<ast::IdentifierExpression>("lhs");
  auto rhs = create<ast::IdentifierExpression>("rhs");
  ast::AssignmentStatement assign(std::move(lhs), std::move(rhs));

  g.increment_indent();

  ASSERT_TRUE(g.EmitStatement(&assign)) << g.error();
  EXPECT_EQ(g.result(), "  lhs = rhs;\n");
}

}  // namespace
}  // namespace msl
}  // namespace writer
}  // namespace tint
