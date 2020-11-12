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
#include "src/writer/hlsl/test_helper.h"

namespace tint {
namespace writer {
namespace hlsl {
namespace {

using HlslGeneratorImplTest_Expression = TestHelper;

TEST_F(HlslGeneratorImplTest_Expression, EmitExpression_ArrayAccessor) {
  ast::ArrayAccessorExpression expr(make_expr("ary"), make_expr(5));

  ASSERT_TRUE(gen.EmitExpression(pre, out, &expr)) << gen.error();
  EXPECT_EQ(result(), "tint_617279[5]");
}

TEST_F(HlslGeneratorImplTest_Expression, EmitArrayAccessor) {
  ast::ArrayAccessorExpression expr(make_expr("ary", make_expr("idx")));

  ASSERT_TRUE(gen.EmitExpression(pre, out, &expr)) << gen.error();
  EXPECT_EQ(result(), "tint_617279[tint_696478]");
}

}  // namespace
}  // namespace hlsl
}  // namespace writer
}  // namespace tint
