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
#include "src/ast/identifier_expression.h"
#include "src/writer/metal/generator_impl.h"

namespace tint {
namespace writer {
namespace metal {
namespace {

using MetalGeneratorImplTest = testing::Test;

TEST_F(MetalGeneratorImplTest, DISABLED_EmitExpression_Identifier) {
  ast::IdentifierExpression i(std::vector<std::string>{"std", "glsl"});

  GeneratorImpl g;
  ASSERT_TRUE(g.EmitExpression(&i)) << g.error();
  EXPECT_EQ(g.result(), "std::glsl");
}

TEST_F(MetalGeneratorImplTest, EmitIdentifierExpression_Single) {
  ast::IdentifierExpression i("foo");

  GeneratorImpl g;
  ASSERT_TRUE(g.EmitExpression(&i)) << g.error();
  EXPECT_EQ(g.result(), "foo");
}

// TODO(dsinclair): Handle import names
TEST_F(MetalGeneratorImplTest,
       DISABLED_EmitIdentifierExpression_MultipleNames) {
  ast::IdentifierExpression i({"std", "glsl", "init"});

  GeneratorImpl g;
  ASSERT_TRUE(g.EmitExpression(&i)) << g.error();
  EXPECT_EQ(g.result(), "std::glsl::init");
}

}  // namespace
}  // namespace metal
}  // namespace writer
}  // namespace tint
