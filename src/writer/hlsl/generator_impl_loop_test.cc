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
#include "src/ast/discard_statement.h"
#include "src/ast/float_literal.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/loop_statement.h"
#include "src/ast/module.h"
#include "src/ast/return_statement.h"
#include "src/ast/type/f32_type.h"
#include "src/ast/variable.h"
#include "src/ast/variable_decl_statement.h"
#include "src/writer/hlsl/test_helper.h"

namespace tint {
namespace writer {
namespace hlsl {
namespace {

using HlslGeneratorImplTest_Loop = TestHelper;

TEST_F(HlslGeneratorImplTest_Loop, Emit_Loop) {
  ast::LoopStatement l(make_block(make_discard()), {});
  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(out, &l)) << gen.error();
  EXPECT_EQ(result(), R"(  for(;;) {
    discard;
  }
)");
}

TEST_F(HlslGeneratorImplTest_Loop, Emit_LoopWithContinuing) {
  ast::LoopStatement l(make_block(make_discard()), make_block(make_return()));
  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(out, &l)) << gen.error();
  EXPECT_EQ(result(), R"(  {
    bool tint_74696e745f686c736c5f69735f66697273745f31 = true;
    for(;;) {
      if (!tint_74696e745f686c736c5f69735f66697273745f31) {
        return;
      }
      tint_74696e745f686c736c5f69735f66697273745f31 = false;

      discard;
    }
  }
)");
}

TEST_F(HlslGeneratorImplTest_Loop, Emit_LoopNestedWithContinuing) {
  auto body = make_block(std::make_unique<ast::LoopStatement>(
      make_block(make_discard()), make_block(make_return())));

  auto continuing = make_block(std::make_unique<ast::AssignmentStatement>(
      make_expr("lhs"), make_expr("rhs")));

  ast::LoopStatement outer(std::move(body), std::move(continuing));
  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(out, &outer)) << gen.error();
  EXPECT_EQ(result(), R"(  {
    bool tint_74696e745f686c736c5f69735f66697273745f31 = true;
    for(;;) {
      if (!tint_74696e745f686c736c5f69735f66697273745f31) {
        tint_6c6873 = tint_726873;
      }
      tint_74696e745f686c736c5f69735f66697273745f31 = false;

      {
        bool tint_74696e745f686c736c5f69735f66697273745f32 = true;
        for(;;) {
          if (!tint_74696e745f686c736c5f69735f66697273745f32) {
            return;
          }
          tint_74696e745f686c736c5f69735f66697273745f32 = false;

          discard;
        }
      }
    }
  }
)");
}

TEST_F(HlslGeneratorImplTest_Loop, Emit_LoopWithVarUsedInContinuing) {
  // loop {
  //   var lhs : f32 = 2.4;
  //   var other : f32;
  //   continuing {
  //     lhs = rhs
  //   }
  // }
  //
  // ->
  // {
  //   float lhs;
  //   float other;
  //   for (;;) {
  //     if (continuing) {
  //       lhs = rhs;
  //     }
  //     lhs = 2.4f;
  //     other = 0.0f;
  //   }
  // }

  auto var = make_var("lhs", ast::StorageClass::kFunction, &f32);
  var->set_constructor(make_expr(2.4f));

  auto body =
      make_block(std::make_unique<ast::VariableDeclStatement>(std::move(var)),
                 std::make_unique<ast::VariableDeclStatement>(
                     make_var("other", ast::StorageClass::kFunction, &f32)));

  auto continuing = make_block(std::make_unique<ast::AssignmentStatement>(
      make_expr("lhs"), make_expr("rhs")));

  ast::LoopStatement outer(std::move(body), std::move(continuing));
  gen.increment_indent();

  ASSERT_TRUE(gen.EmitStatement(out, &outer)) << gen.error();
  EXPECT_EQ(result(), R"(  {
    bool tint_74696e745f686c736c5f69735f66697273745f31 = true;
    float tint_6c6873;
    float tint_6f74686572;
    for(;;) {
      if (!tint_74696e745f686c736c5f69735f66697273745f31) {
        tint_6c6873 = tint_726873;
      }
      tint_74696e745f686c736c5f69735f66697273745f31 = false;

      tint_6c6873 = 2.40000010f;
      tint_6f74686572 = 0.0f;
    }
  }
)");
}

}  // namespace
}  // namespace hlsl
}  // namespace writer
}  // namespace tint
