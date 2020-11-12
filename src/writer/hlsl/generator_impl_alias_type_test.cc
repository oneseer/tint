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

#include "src/ast/type/alias_type.h"
#include "src/ast/type/struct_type.h"
#include "src/writer/hlsl/test_helper.h"

namespace tint {
namespace writer {
namespace hlsl {
namespace {

using HlslGeneratorImplTest_AliasType = TestHelper;

TEST_F(HlslGeneratorImplTest_AliasType, EmitAliasType_F32) {
  ast::type::AliasType alias("a", &f32);

  ASSERT_TRUE(gen.EmitConstructedType(out, &alias)) << gen.error();
  EXPECT_EQ(result(), R"(typedef float tint_61;
)");
}

TEST_F(HlslGeneratorImplTest_AliasType, EmitAliasType_NameCollision) {
  ast::type::AliasType alias("float", &f32);

  ASSERT_TRUE(gen.EmitConstructedType(out, &alias)) << gen.error();
  EXPECT_EQ(result(), R"(typedef float tint_666c6f6174;
)");
}

TEST_F(HlslGeneratorImplTest_AliasType, EmitAliasType_Struct) {
  ast::StructMemberList members;
  append_struct_member(members, "a", &f32);
  append_struct_member_with_offset(members, "b", &i32, 4);

  auto str = make_struct(std::move(members));

  ast::type::StructType s("A", std::move(str));
  ast::type::AliasType alias("B", &s);

  ASSERT_TRUE(gen.EmitConstructedType(out, &alias)) << gen.error();
  EXPECT_EQ(result(), R"(struct tint_42 {
  float tint_61;
  int tint_62;
};
)");
}

}  // namespace
}  // namespace hlsl
}  // namespace writer
}  // namespace tint
