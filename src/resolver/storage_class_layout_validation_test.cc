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

// Detect bad alignment of scalar due to size of prev member AND alignment of
// next
TEST_F(ResolverStorageClassLayoutValidationTest,
       StorageBuffer_UnalignedMember_PrevMemberSizeAndCurrMemberAlign) {
  // [[block]]
  // struct S {
  //     [[size(5)]] a : f32;
  //     [[align(2)]] b : f32; // Error: should be 4-byte aligned!
  // };
  // [[group(0), binding(0)]]
  // var<storage> a : S;

  Structure("S",
            {Member("a", ty.f32(), {MemberSize(5)}),
             Member(Source{{12, 34}}, "b", ty.f32(), {MemberAlign(2)})},
            {StructBlock()});

  Global("a", ty.type_name("S"), ast::StorageClass::kStorage,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), R"()");
}

// Detect bad alignment of scalar due to size of prev ATOMIC member AND
// alignment of next
TEST_F(ResolverStorageClassLayoutValidationTest,
       StorageBuffer_UnalignedMember_PrevAtomicMemberSizeAndCurrMemberAlign) {
  // [[block]]
  // struct S {
  //     [[size(5)]] a : atomic<u32>;
  //     [[align(2)]] b : f32; // Error: should be 4-byte aligned!
  // };
  // [[group(0), binding(0)]]
  // var<storage> a : S;

  Structure("S",
            {Member("a", ty.atomic(ty.i32()), {MemberSize(5)}),
             Member(Source{{12, 34}}, "b", ty.f32(), {MemberAlign(2)})},
            {StructBlock()});

  Global("a", ty.type_name("S"), ast::StorageClass::kStorage,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), R"()");
}

// Detect bad alignment of uniform buffer struct due to forced bad alignment
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_UnalignedMember_ForcedAlign) {
  // struct Inner {
  //   [[align(8)]]
  //   scalar : i32;
  // };
  //
  // [[block]]
  // struct Outer {
  //   scalar0 : f32;
  //   inner : Inner; // Error: not 16-byte aligned for uniform
  //   scalar1 : i32;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;

  Structure("Inner", {Member("scalar", ty.i32(), {MemberAlign(8)})});

  Structure("Outer",
            {
                Member("scalar0", ty.f32()),
                Member(Source{{12, 34}}, "inner", ty.type_name("Inner")),
                Member("scalar1", ty.i32()),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), R"()");
}

// Detect overlapping into uniform buffer struct memory
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_OverlapStructMemory) {
  // clang-format off
  // 
  // struct Inner {
  //   [[align(8)]]
  //   scalar : i32;
  // };
  //
  // [[block]]
  // struct Outer {
  //   inner : Inner; // Okay: even though Inner is 8-byte aligned as we're at byte 0, so aligned at 16 bytes
  //   scalar : i32; // Error, this member overlaps padding of previous member
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;
  //
  // clang-format on

  Structure("Inner", {Member("scalar", ty.i32(), {MemberAlign(8)})});

  Structure("Outer",
            {
                Member(Source{{12, 34}}, "inner", ty.type_name("Inner")),
                Member(Source{{56, 78}}, "scalar", ty.i32()),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), R"()");
}

// Make sure that this doesn't fail validation because vec3's align is 16, but
// size is 12. 's' should be at offset 12, which is okay here.
TEST_F(ResolverStorageClassLayoutValidationTest, UniformBuffer_NoOverlap) {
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

// Detect array stride is not a multiple of required alignment for uniform
// buffers
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_InvalidArrayStride) {
  // type Inner = [[stride(8)]] array<f32, 10>; // make stride 16 to compile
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
                Member("inner", ty.type_name("Inner")),
                Member("scalar", ty.i32()),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), R"()");
}

// Detect invalid alignment of array member for uniform buffers due to prev
// member's size
TEST_F(ResolverStorageClassLayoutValidationTest,
       UniformBuffer_UnalignedMember_PrevMemberSize) {
  // type Inner = [[stride(16)]] array<f32, 10>;
  //
  // [[block]]
  // struct Outer {
  //   scalar0 : f32; // add [[size(16)]] to compile
  //   inner : Inner;
  // };
  //
  // [[group(0), binding(0)]]
  // var<uniform> a : Outer;

  Alias("Inner", ty.array(ty.f32(), 10, 16));

  Structure("Outer",
            {
                Member("scalar", ty.f32()),
                Member("inner", ty.type_name("Inner")),
            },
            {StructBlock()});

  Global("a", ty.type_name("Outer"), ast::StorageClass::kUniform,
         GroupAndBinding(0, 0));

  ASSERT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), R"()");
}

}  // namespace
}  // namespace resolver
}  // namespace tint
