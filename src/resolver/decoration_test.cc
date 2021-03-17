// Copyright 2021 The Tint Authors.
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

#include "src/ast/access_decoration.h"
#include "src/ast/constant_id_decoration.h"
#include "src/ast/stage_decoration.h"
#include "src/ast/struct_block_decoration.h"
#include "src/ast/workgroup_decoration.h"
#include "src/resolver/resolver.h"
#include "src/resolver/resolver_test_helper.h"

#include "gmock/gmock.h"

namespace tint {
namespace {

enum class DecorationKind {
  kAccess,
  kAlign,
  kBinding,
  kBuiltin,
  kConstantId,
  kGroup,
  kLocation,
  kOffset,
  kSize,
  kStage,
  kStride,
  kStructBlock,
  kWorkgroup,
};
struct DecorationTestParams {
  DecorationKind kind;
  bool should_pass;
};
class ResolverDecorationTestWithParams
    : public resolver::TestHelper,
      public testing::TestWithParam<DecorationTestParams> {};

ast::Decoration* createDecoration(const Source& source,
                                  ProgramBuilder& builder,
                                  DecorationKind kind) {
  switch (kind) {
    case DecorationKind::kAccess:
      return builder.create<ast::AccessDecoration>(
          source, ast::AccessControl::kReadOnly);
    case DecorationKind::kAlign:
      return builder.create<ast::StructMemberAlignDecoration>(source, 4u);
    case DecorationKind::kBinding:
      return builder.create<ast::BindingDecoration>(source, 1);
    case DecorationKind::kBuiltin:
      return builder.create<ast::BuiltinDecoration>(source,
                                                    ast::Builtin::kPosition);
    case DecorationKind::kConstantId:
      return builder.create<ast::ConstantIdDecoration>(source, 0u);
    case DecorationKind::kGroup:
      return builder.create<ast::GroupDecoration>(source, 1u);
    case DecorationKind::kLocation:
      return builder.create<ast::LocationDecoration>(source, 1);
    case DecorationKind::kOffset:
      return builder.create<ast::StructMemberOffsetDecoration>(source, 4u);
    case DecorationKind::kSize:
      return builder.create<ast::StructMemberSizeDecoration>(source, 4u);
    case DecorationKind::kStage:
      return builder.create<ast::StageDecoration>(source,
                                                  ast::PipelineStage::kCompute);
    case DecorationKind::kStride:
      return builder.create<ast::StrideDecoration>(source, 4u);
    case DecorationKind::kStructBlock:
      return builder.create<ast::StructBlockDecoration>(source);
    case DecorationKind::kWorkgroup:
      return builder.create<ast::WorkgroupDecoration>(source, 1u, 1u, 1u);
  }
  return nullptr;
}

using ResolverArrayDecorationTest = ResolverDecorationTestWithParams;

TEST_P(ResolverArrayDecorationTest, Decoration_IsValid) {
  auto params = GetParam();

  ast::StructMemberList members{Member(
      "a", create<type::Array>(ty.f32(), 0,
                               ast::DecorationList{createDecoration(
                                   Source{{12, 34}}, *this, params.kind)}))};
  auto* s = create<ast::Struct>(
      members, ast::DecorationList{create<ast::StructBlockDecoration>()});
  auto* s_ty = ty.struct_("mystruct", s);
  AST().AddConstructedType(s_ty);

  WrapInFunction();

  if (params.should_pass) {
    EXPECT_TRUE(r()->Resolve()) << r()->error();
  } else {
    EXPECT_FALSE(r()->Resolve()) << r()->error();
    EXPECT_EQ(r()->error(),
              "12:34 error: decoration is not valid for array types");
  }
}
INSTANTIATE_TEST_SUITE_P(
    ResolverTest,
    ResolverArrayDecorationTest,
    testing::Values(DecorationTestParams{DecorationKind::kAccess, false},
                    DecorationTestParams{DecorationKind::kAlign, false},
                    DecorationTestParams{DecorationKind::kBinding, false},
                    DecorationTestParams{DecorationKind::kBuiltin, false},
                    DecorationTestParams{DecorationKind::kConstantId, false},
                    DecorationTestParams{DecorationKind::kGroup, false},
                    DecorationTestParams{DecorationKind::kLocation, false},
                    DecorationTestParams{DecorationKind::kOffset, false},
                    DecorationTestParams{DecorationKind::kSize, false},
                    DecorationTestParams{DecorationKind::kStage, false},
                    DecorationTestParams{DecorationKind::kStride, true},
                    DecorationTestParams{DecorationKind::kStructBlock, false},
                    DecorationTestParams{DecorationKind::kWorkgroup, false}));

using ResolverStructDecorationTest = ResolverDecorationTestWithParams;
TEST_P(ResolverStructDecorationTest, Decoration_IsValid) {
  auto params = GetParam();

  auto* s = create<ast::Struct>(ast::StructMemberList{},
                                ast::DecorationList{createDecoration(
                                    Source{{12, 34}}, *this, params.kind)});
  auto* s_ty = ty.struct_("mystruct", s);
  AST().AddConstructedType(s_ty);

  WrapInFunction();

  if (params.should_pass) {
    EXPECT_TRUE(r()->Resolve()) << r()->error();
  } else {
    EXPECT_FALSE(r()->Resolve()) << r()->error();
    EXPECT_EQ(r()->error(),
              "12:34 error: decoration is not valid for struct declarations");
  }
}
INSTANTIATE_TEST_SUITE_P(
    ResolverTest,
    ResolverStructDecorationTest,
    testing::Values(DecorationTestParams{DecorationKind::kAccess, false},
                    DecorationTestParams{DecorationKind::kAlign, false},
                    DecorationTestParams{DecorationKind::kBinding, false},
                    DecorationTestParams{DecorationKind::kBuiltin, false},
                    DecorationTestParams{DecorationKind::kConstantId, false},
                    DecorationTestParams{DecorationKind::kGroup, false},
                    DecorationTestParams{DecorationKind::kLocation, false},
                    DecorationTestParams{DecorationKind::kOffset, false},
                    DecorationTestParams{DecorationKind::kSize, false},
                    DecorationTestParams{DecorationKind::kStage, false},
                    DecorationTestParams{DecorationKind::kStride, false},
                    DecorationTestParams{DecorationKind::kStructBlock, true},
                    DecorationTestParams{DecorationKind::kWorkgroup, false}));

using ResolverStructMemberDecorationTest = ResolverDecorationTestWithParams;
TEST_P(ResolverStructMemberDecorationTest, Decoration_IsValid) {
  auto params = GetParam();

  ast::StructMemberList members{
      Member("a", ty.i32(),
             ast::DecorationList{
                 createDecoration(Source{{12, 34}}, *this, params.kind)})};
  auto* s = create<ast::Struct>(members, ast::DecorationList{});
  auto* s_ty = ty.struct_("mystruct", s);
  AST().AddConstructedType(s_ty);

  WrapInFunction();

  if (params.should_pass) {
    EXPECT_TRUE(r()->Resolve()) << r()->error();
  } else {
    EXPECT_FALSE(r()->Resolve()) << r()->error();
    EXPECT_EQ(r()->error(),
              "12:34 error: decoration is not valid for structure members");
  }
}
INSTANTIATE_TEST_SUITE_P(
    ResolverTest,
    ResolverStructMemberDecorationTest,
    testing::Values(DecorationTestParams{DecorationKind::kAccess, false},
                    DecorationTestParams{DecorationKind::kAlign, true},
                    DecorationTestParams{DecorationKind::kBinding, false},
                    DecorationTestParams{DecorationKind::kBuiltin, true},
                    DecorationTestParams{DecorationKind::kConstantId, false},
                    DecorationTestParams{DecorationKind::kGroup, false},
                    DecorationTestParams{DecorationKind::kLocation, true},
                    DecorationTestParams{DecorationKind::kOffset, true},
                    DecorationTestParams{DecorationKind::kSize, true},
                    DecorationTestParams{DecorationKind::kStage, false},
                    DecorationTestParams{DecorationKind::kStride, false},
                    DecorationTestParams{DecorationKind::kStructBlock, false},
                    DecorationTestParams{DecorationKind::kWorkgroup, false}));

}  // namespace
}  // namespace tint
