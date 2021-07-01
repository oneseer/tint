// Copyright 2021 The Tint Auth
// ors.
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

#include "src/resolver/resolver.h"

#include "gmock/gmock.h"
#include "src/resolver/resolver_test_helper.h"

namespace tint {
namespace resolver {
namespace {

using ResolverStorageClassLayoutValidationTest = ResolverTest;

// Detect unaligned member for storage buffers
TEST_F(ResolverStorageClassLayoutValidationTest,
       StorageBuffer_UnalignedMember) {
  // [[block]]
  // struct S {
  //     [[size(5)]] a : f32;
  //     [[align(1)]] b : f32;
  // };
  // [[group(0), binding(0)]]
  // var<storage> a : S;

  Structure("S",
            {Member("a", ty.f32(), {MemberSize(5)}),
             Member(Source{{12, 34}}, "b", ty.f32(), {MemberAlign(1)})},
            {StructBlock()});

  Global("a", ty.type_name("S"), ast::StorageClass::kStorage,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(
      r()->error(),
      R"(12:34 error: struct member's byte offset must be a multiple of 4 for storage class 'storage', but 'b' is currently at offset 5. Consider setting [[align(4)]] on this member
note: see layout of struct:
/*           align(4) size(12) */ struct S
/* offset(0) align(4) size( 5) */   a : f32
/* offset(5) align(1) size( 4) */   b : f32
/* offset(9) align(1) size( 3) */   -- implicit struct size padding --)");
}

TEST_F(ResolverStorageClassLayoutValidationTest,
       StorageBuffer_UnalignedMember_SuggestedFix) {
  // [[block]]
  // struct S {
  //     [[size(5)]] a : f32;
  //     [[align(4)]] b : f32;
  // };
  // [[group(0), binding(0)]]
  // var<storage> a : S;

  Structure("S",
            {Member("a", ty.f32(), {MemberSize(5)}),
             Member(Source{{12, 34}}, "b", ty.f32(), {MemberAlign(4)})},
            {StructBlock()});

  Global("a", ty.type_name("S"), ast::StorageClass::kStorage,
         GroupAndBinding(0, 0));

  ASSERT_TRUE(r()->Resolve()) << r()->error();
}

// Detect unaligned struct member for uniform buffers
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_UnalignedMember_Struct) {
  // struct Inner {
  //   scalar : i32;
  // };
  //
  // [[block]]
  // struct Outer {
  //   scalar : f32;
  //   inner : Inner;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;

  Structure("Inner", {Member("scalar", ty.i32())});

  Structure("Outer",
            {
                Member("scalar", ty.f32()),
                Member(Source{{12, 34}}, "inner", ty.type_name("Inner")),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(
      r()->error(),
      R"(12:34 error: struct member's byte offset must be a multiple of 16 for storage class 'uniform', but 'inner' is currently at offset 4. Consider setting [[align(16)]] on this member
note: see layout of struct:
/*           align(4) size(8) */ struct Outer
/* offset(0) align(4) size(4) */   scalar : f32
/* offset(4) align(4) size(4) */   inner : Inner
note: and layout of struct member:
/*           align(4) size(4) */ struct Inner
/* offset(0) align(4) size(4) */   scalar : i32)");
}

TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_UnalignedMember_Struct_SuggestedFix) {
  // struct Inner {
  //   scalar : i32;
  // };
  //
  // [[block]]
  // struct Outer {
  //   scalar : f32;
  //   [[align(16)]] inner : Inner;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;

  Structure("Inner", {Member("scalar", ty.i32())});

  Structure("Outer",
            {
                Member("scalar", ty.f32()),
                Member(Source{{12, 34}}, "inner", ty.type_name("Inner"),
                       {MemberAlign(16)}),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_TRUE(r()->Resolve()) << r()->error();
}

// Detect unaligned array member for uniform buffers
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_UnalignedMember_Array) {
  // type Inner = [[stride(16)]] array<f32, 10>;
  //
  // [[block]]
  // struct Outer {
  //   scalar : f32;
  //   inner : Inner;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;
  Alias("Inner", ty.array(ty.f32(), 10, 16));

  Structure("Outer",
            {
                Member("scalar", ty.f32()),
                Member(Source{{12, 34}}, "inner", ty.type_name("Inner")),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(
      r()->error(),
      R"(12:34 error: struct member's byte offset must be a multiple of 16 for storage class 'uniform', but 'inner' is currently at offset 4. Consider setting [[align(16)]] on this member
note: see layout of struct:
/*             align(4) size(164) */ struct Outer
/* offset(  0) align(4) size(  4) */   scalar : f32
/* offset(  4) align(4) size(160) */   inner : [[stride(16)]] array<f32, 10>)");
}

TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_UnalignedMember_Array_SuggestedFix) {
  // type Inner = [[stride(16)]] array<f32, 10>;
  //
  // [[block]]
  // struct Outer {
  //   scalar : f32;
  //   [[align(16)]] inner : Inner;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;
  Alias("Inner", ty.array(ty.f32(), 10, 16));

  Structure("Outer",
            {
                Member("scalar", ty.f32()),
                Member(Source{{12, 34}}, "inner", ty.type_name("Inner"),
                       {MemberAlign(16)}),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_TRUE(r()->Resolve()) << r()->error();
}

// Detect uniform buffers with byte offset between 2 members that is not a
// multiple of 16 bytes
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_MembersOffsetNotMultipleOf16) {
  // struct Inner {
  //   scalar : i32;
  // };
  //
  // [[block]]
  // struct Outer {
  //   inner : Inner;
  //   scalar : i32;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;

  Structure("Inner", {Member("scalar", ty.i32())});

  Structure("Outer",
            {
                Member(Source{{12, 34}}, "inner", ty.type_name("Inner")),
                Member(Source{{56, 78}}, "scalar", ty.i32()),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(
      r()->error(),
      R"(56:78 error: uniform storage requires that the number of bytes between the start of the previous member of type struct and the current member be a multiple of 16 bytes, but there are currently 4 bytes between 'inner' and 'scalar'. Consider setting [[align(16)]] on this member
note: see layout of struct:
/*           align(4) size(8) */ struct Outer
/* offset(0) align(4) size(4) */   inner : Inner
/* offset(4) align(4) size(4) */   scalar : i32
note: and layout of previous member struct:
/*           align(4) size(4) */ struct Inner
/* offset(0) align(4) size(4) */   scalar : i32)");
}

TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_MembersOffsetNotMultipleOf16_SuggestedFix) {
  // struct Inner {
  //   scalar : i32;
  // };
  //
  // [[block]]
  // struct Outer {
  //   [[align(16)]] inner : Inner;
  //   scalar : i32;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;

  Structure("Inner", {Member("scalar", ty.i32())});

  Structure("Outer",
            {
                Member(Source{{12, 34}}, "inner", ty.type_name("Inner")),
                Member(Source{{56, 78}}, "scalar", ty.i32(), {MemberAlign(16)}),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_TRUE(r()->Resolve()) << r()->error();
}

// Make sure that this doesn't fail validation because vec3's align is 16, but
// size is 12. 's' should be at offset 12, which is okay here.
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_Vec3MemberOffset_NoFail) {
  // [[block]]
  // struct ScalarPackedAtEndOfVec3 {
  //     v : vec3<f32>;
  //     s : f32;
  // };
  // [[group(0), binding(0)]]
  // var<uniform> a : ScalarPackedAtEndOfVec3;

  Structure("ScalarPackedAtEndOfVec3",
            {
                Member("v", ty.vec3(ty.f32())),
                Member("s", ty.f32()),
            },
            {StructBlock()});

  Global("a", ty.type_name("ScalarPackedAtEndOfVec3"),
         ast::StorageClass::kUniform, GroupAndBinding(0, 0));

  ASSERT_TRUE(r()->Resolve()) << r()->error();
}

// Detect array stride must be a multiple of 16 bytes for uniform buffers
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_InvalidArrayStride) {
  // type Inner = [[stride(8)]] array<f32, 10>;
  //
  // [[block]]
  // struct Outer {
  //   inner : Inner;
  //   scalar : i32;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;

  Alias("Inner", ty.array(ty.f32(), 10, 8));

  Structure("Outer",
            {
                Member("inner", ty.type_name(Source{{12, 34}}, "Inner")),
                Member("scalar", ty.i32()),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(
      r()->error(),
      R"(12:34 error: uniform storage requires that array elements be aligned to 16 bytes, but array stride of 'inner' is currently 8. Consider setting [[stride(16)]] on the array type
note: see layout of struct:
/*            align(4) size(84) */ struct Outer
/* offset( 0) align(4) size(80) */   inner : [[stride(8)]] array<f32, 10>
/* offset(80) align(4) size( 4) */   scalar : i32)");
}

TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_InvalidArrayStride_SuggestedFix) {
  // type Inner = [[stride(16)]] array<f32, 10>;
  //
  // [[block]]
  // struct Outer {
  //   inner : Inner;
  //   scalar : i32;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;

  Alias("Inner", ty.array(ty.f32(), 10, 16));

  Structure("Outer",
            {
                Member("inner", ty.type_name("Inner")),
                Member("scalar", ty.i32()),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_TRUE(r()->Resolve()) << r()->error();
}

}  // namespace
}  // namespace resolver
}  // namespace tint
