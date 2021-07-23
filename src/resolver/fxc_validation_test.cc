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

#include "src/resolver/resolver.h"
#include "src/resolver/resolver_test_helper.h"

#include "gmock/gmock.h"

namespace tint {
namespace {

class ResolverFXCValidationTest : public resolver::TestHelper,
                                  public testing::Test {};

TEST_F(ResolverFXCValidationTest, DynamicIndexOfArrayInStruct_Function) {
  // [[block]]
  // struct UBO {
  //   dynamic_idx: i32;
  // };
  // [[group(0), binding(0)]] var<uniform> ubo: UBO;
  // struct S {
  //   data: array<u32, 4>;
  // };
  // fn f() {
  //   var s : S;
  //   s.data[ubo.dynamic_idx] = 0u;
  // }
  auto* UBO = Structure("UBO", {Member("dynamic_idx", ty.i32())},
                        {create<ast::StructBlockDecoration>()});
  Global("ubo", ty.Of(UBO), ast::StorageClass::kUniform,
         ast::DecorationList{Group(0), Binding(0)});
  auto* S = Structure("S", {Member("data", ty.array<u32, 4>())});
  Func("f", {}, ty.void_(),
       {
           Decl(Var("s", ty.Of(S))),
           Assign(IndexAccessor(Source{{12, 34}}, MemberAccessor("s", "data"),
                                MemberAccessor("ubo", "dynamic_idx")),
                  0u),
       });
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(
      r()->error(),
      R"(12:34 error: FXC does not support assigning to a dynamically indexed array member of a private or function storage class structure.
As a workaround consider moving the array out the structure and into a module-scope or function-scope array.
See crbug.com/tint/998 for more information)");
}

TEST_F(ResolverFXCValidationTest, DynamicIndexOfArrayInStruct_Private) {
  // [[block]]
  // struct UBO {
  //   dynamic_idx: i32;
  // };
  // [[group(0), binding(0)]] var<uniform> ubo: UBO;
  // struct S {
  //   data: array<u32, 4>;
  // };
  // var<private> s : S;
  // fn f() {
  //   s.data[ubo.dynamic_idx] = 0u;
  // }
  auto* UBO = Structure("UBO", {Member("dynamic_idx", ty.i32())},
                        {create<ast::StructBlockDecoration>()});
  Global("ubo", ty.Of(UBO), ast::StorageClass::kUniform,
         ast::DecorationList{Group(0), Binding(0)});
  auto* S = Structure("S", {Member("data", ty.array<u32, 4>())});
  Global("s", ty.Of(S), ast::StorageClass::kPrivate);
  Func("f", {}, ty.void_(),
       {
           Assign(IndexAccessor(Source{{12, 34}}, MemberAccessor("s", "data"),
                                MemberAccessor("ubo", "dynamic_idx")),
                  0u),
       });
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(
      r()->error(),
      R"(12:34 error: FXC does not support assigning to a dynamically indexed array member of a private or function storage class structure.
As a workaround consider moving the array out the structure and into a module-scope or function-scope array.
See crbug.com/tint/998 for more information)");
}

TEST_F(ResolverFXCValidationTest, DynamicIndexOfArrayInStruct_Storage) {
  // [[block]]
  // struct UBO {
  //   dynamic_idx: i32;
  // };
  // [[group(0), binding(0)]] var<uniform> ubo: UBO;
  // [[block]]
  // struct SSBO {
  //   data: array<u32, 4>;
  // };
  // [[group(0), binding(1)]] var<storage, read_write> ssbo: SSBO;
  // fn f() {
  //   ssbo.data[ubo.dynamic_idx] = 0u;
  // }
  auto* UBO = Structure("UBO", {Member("dynamic_idx", ty.i32())},
                        {create<ast::StructBlockDecoration>()});
  Global("ubo", ty.Of(UBO), ast::StorageClass::kUniform,
         ast::DecorationList{Group(0), Binding(0)});
  auto* SSBO = Structure("SSBO", {Member("data", ty.array<u32, 4>())},
                         {create<ast::StructBlockDecoration>()});
  Global("ssbo", ty.Of(SSBO), ast::StorageClass::kStorage,
         ast::Access::kReadWrite, ast::DecorationList{Group(0), Binding(1)});
  Func(
      "f", {}, ty.void_(),
      {
          Assign(IndexAccessor(Source{{12, 34}}, MemberAccessor("ssbo", "data"),
                               MemberAccessor("ubo", "dynamic_idx")),
                 0u),
      });
  EXPECT_TRUE(r()->Resolve()) << r()->error();
}

TEST_F(ResolverFXCValidationTest, DynamicIndexOfArrayInStruct_Workgroup) {
  // [[block]]
  // struct UBO {
  //   dynamic_idx: i32;
  // };
  // [[group(0), binding(0)]] var<uniform> ubo: UBO;
  // struct S {
  //   data: array<u32, 4>;
  // };
  // var<workgroup> s : S;
  // fn f() {
  //   s.data[ubo.dynamic_idx] = 0u;
  // }
  auto* UBO = Structure("UBO", {Member("dynamic_idx", ty.i32())},
                        {create<ast::StructBlockDecoration>()});
  Global("ubo", ty.Of(UBO), ast::StorageClass::kUniform,
         ast::DecorationList{Group(0), Binding(0)});
  auto* S = Structure("S", {Member("data", ty.array<u32, 4>())});
  Global("s", ty.Of(S), ast::StorageClass::kWorkgroup);
  Func("f", {}, ty.void_(),
       {
           Assign(IndexAccessor(Source{{12, 34}}, MemberAccessor("s", "data"),
                                MemberAccessor("ubo", "dynamic_idx")),
                  0u),
       });
  EXPECT_TRUE(r()->Resolve()) << r()->error();
}

TEST_F(ResolverFXCValidationTest, DynamicIndexOfArrayInStruct_Uniform) {
  // [[block]]
  // struct UBO {
  //   dynamic_idx: i32;
  // };
  // [[group(0), binding(0)]] var<uniform> ubo: UBO;
  // [[block]]
  // struct S {
  //   data: [[stride(16)]] array<u32, 4>;
  // };
  // [[group(0), binding(0)]] var<uniform> s : S;
  // fn f() {
  //   let x = s.data[ubo.dynamic_idx];
  // }
  auto* UBO = Structure("UBO", {Member("dynamic_idx", ty.i32())},
                        {create<ast::StructBlockDecoration>()});
  Global("ubo", ty.Of(UBO), ast::StorageClass::kUniform,
         ast::DecorationList{Group(0), Binding(0)});
  auto* S = Structure("S", {Member("data", ty.array<u32, 4>(16))},
                      {create<ast::StructBlockDecoration>()});
  Global("s", ty.Of(S), ast::StorageClass::kUniform,
         ast::DecorationList{Group(0), Binding(1)});
  Func("f", {}, ty.void_(),
       {
           Decl(Const(
               "x", nullptr,
               IndexAccessor(Source{{12, 34}}, MemberAccessor("s", "data"),
                             MemberAccessor("ubo", "dynamic_idx")))),
       });
  EXPECT_TRUE(r()->Resolve()) << r()->error();
}

}  // namespace
}  // namespace tint
