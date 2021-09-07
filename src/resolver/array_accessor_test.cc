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

#include "gmock/gmock.h"
#include "src/resolver/resolver_test_helper.h"
#include "src/sem/reference_type.h"

namespace tint {
namespace resolver {
namespace {

using ResolverArrayAccessorTest = ResolverTest;

TEST_F(ResolverArrayAccessorTest, Matrix_Dynamic_F32) {
  Global("my_var", ty.mat2x3<f32>(), ast::StorageClass::kPrivate);
  auto* acc = IndexAccessor("my_var", Expr(Source{{12, 34}}, 1.0f));
  WrapInFunction(acc);

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            "12:34 error: index must be of type 'i32' or 'u32', found: 'f32'");
}

TEST_F(ResolverArrayAccessorTest, Matrix_Dynamic_Ref) {
  Global("my_var", ty.mat2x3<f32>(), ast::StorageClass::kPrivate);
  auto* idx = Var("idx", ty.i32(), Construct(ty.i32()));
  auto* acc = IndexAccessor("my_var", idx);
  WrapInFunction(Decl(idx), acc);

  EXPECT_TRUE(r()->Resolve()) << r()->error();
}

TEST_F(ResolverArrayAccessorTest, Matrix_BothDimensions_Dynamic_Ref) {
  Global("my_var", ty.mat4x4<f32>(), ast::StorageClass::kPrivate);
  auto* idx = Var("idx", ty.u32(), Expr(3u));
  auto* idy = Var("idy", ty.u32(), Expr(2u));
  auto* acc = IndexAccessor(IndexAccessor("my_var", idx), idy);
  WrapInFunction(Decl(idx), Decl(idy), acc);

  EXPECT_TRUE(r()->Resolve()) << r()->error();
}

TEST_F(ResolverArrayAccessorTest, Matrix_Dynamic) {
  GlobalConst("my_const", ty.mat2x3<f32>(), Construct(ty.mat2x3<f32>()));
  auto* idx = Var("idx", ty.i32(), Construct(ty.i32()));
  auto* acc = IndexAccessor("my_const", Expr(Source{{12, 34}}, idx));
  WrapInFunction(Decl(idx), acc);

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            "12:34 error: index must be signed or unsigned integer literal");
}

TEST_F(ResolverArrayAccessorTest, Matrix_XDimension_Dynamic) {
  GlobalConst("my_var", ty.mat4x4<f32>(), Construct(ty.mat4x4<f32>()));
  auto* idx = Var("idx", ty.u32(), Expr(3u));
  auto* acc = IndexAccessor("my_var", Expr(Source{{12, 34}}, idx));
  WrapInFunction(Decl(idx), acc);

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            "12:34 error: index must be signed or unsigned integer literal");
}

TEST_F(ResolverArrayAccessorTest, Matrix_BothDimension_Dynamic) {
  GlobalConst("my_var", ty.mat4x4<f32>(), Construct(ty.mat4x4<f32>()));
  auto* idx = Var("idy", ty.u32(), Expr(2u));
  auto* acc =
      IndexAccessor(IndexAccessor("my_var", Expr(Source{{12, 34}}, idx)), 1);
  WrapInFunction(Decl(idx), acc);

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            "12:34 error: index must be signed or unsigned integer literal");
}

TEST_F(ResolverArrayAccessorTest, Matrix) {
  Global("my_var", ty.mat2x3<f32>(), ast::StorageClass::kPrivate);

  auto* acc = IndexAccessor("my_var", 1);
  WrapInFunction(acc);

  EXPECT_TRUE(r()->Resolve()) << r()->error();

  ASSERT_NE(TypeOf(acc), nullptr);
  ASSERT_TRUE(TypeOf(acc)->Is<sem::Reference>());

  auto* ref = TypeOf(acc)->As<sem::Reference>();
  ASSERT_TRUE(ref->StoreType()->Is<sem::Vector>());
  EXPECT_EQ(ref->StoreType()->As<sem::Vector>()->Width(), 3u);
}

TEST_F(ResolverArrayAccessorTest, Matrix_BothDimensions) {
  Global("my_var", ty.mat2x3<f32>(), ast::StorageClass::kPrivate);

  auto* acc = IndexAccessor(IndexAccessor("my_var", 1), 2);
  WrapInFunction(acc);

  EXPECT_TRUE(r()->Resolve()) << r()->error();

  ASSERT_NE(TypeOf(acc), nullptr);
  ASSERT_TRUE(TypeOf(acc)->Is<sem::Reference>());

  auto* ref = TypeOf(acc)->As<sem::Reference>();
  EXPECT_TRUE(ref->StoreType()->Is<sem::F32>());
}

TEST_F(ResolverArrayAccessorTest, Vector_F32) {
  Global("my_var", ty.vec3<f32>(), ast::StorageClass::kPrivate);
  auto* acc = IndexAccessor("my_var", Expr(Source{{12, 34}}, 2.0f));
  WrapInFunction(acc);

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            "12:34 error: index must be of type 'i32' or 'u32', found: 'f32'");
}

TEST_F(ResolverArrayAccessorTest, Vector_Dynamic_Ref) {
  Global("my_var", ty.vec3<f32>(), ast::StorageClass::kPrivate);
  auto* idx = Var("idx", ty.i32(), Expr(2));
  auto* acc = IndexAccessor("my_var", idx);
  WrapInFunction(Decl(idx), acc);

  EXPECT_TRUE(r()->Resolve());
}

TEST_F(ResolverArrayAccessorTest, Vector_Dynamic) {
  GlobalConst("my_var", ty.vec3<f32>(), Construct(ty.vec3<f32>()));
  auto* idx = Var("idx", ty.i32(), Expr(2));
  auto* acc = IndexAccessor("my_var", Expr(Source{{12, 34}}, idx));
  WrapInFunction(Decl(idx), acc);

  EXPECT_TRUE(r()->Resolve());
}

TEST_F(ResolverArrayAccessorTest, Vector) {
  Global("my_var", ty.vec3<f32>(), ast::StorageClass::kPrivate);

  auto* acc = IndexAccessor("my_var", 2);
  WrapInFunction(acc);

  EXPECT_TRUE(r()->Resolve()) << r()->error();

  ASSERT_NE(TypeOf(acc), nullptr);
  ASSERT_TRUE(TypeOf(acc)->Is<sem::Reference>());

  auto* ref = TypeOf(acc)->As<sem::Reference>();
  EXPECT_TRUE(ref->StoreType()->Is<sem::F32>());
}

TEST_F(ResolverArrayAccessorTest, Array) {
  auto* idx = Expr(2);
  Global("my_var", ty.array<f32, 3>(), ast::StorageClass::kPrivate);

  auto* acc = IndexAccessor("my_var", idx);
  WrapInFunction(acc);

  EXPECT_TRUE(r()->Resolve()) << r()->error();

  ASSERT_NE(TypeOf(acc), nullptr);
  ASSERT_TRUE(TypeOf(acc)->Is<sem::Reference>());

  auto* ref = TypeOf(acc)->As<sem::Reference>();
  EXPECT_TRUE(ref->StoreType()->Is<sem::F32>());
}

TEST_F(ResolverArrayAccessorTest, Alias_Array) {
  auto* aary = Alias("myarrty", ty.array<f32, 3>());

  Global("my_var", ty.Of(aary), ast::StorageClass::kPrivate);

  auto* acc = IndexAccessor("my_var", 2);
  WrapInFunction(acc);

  EXPECT_TRUE(r()->Resolve()) << r()->error();

  ASSERT_NE(TypeOf(acc), nullptr);
  ASSERT_TRUE(TypeOf(acc)->Is<sem::Reference>());

  auto* ref = TypeOf(acc)->As<sem::Reference>();
  EXPECT_TRUE(ref->StoreType()->Is<sem::F32>());
}

TEST_F(ResolverArrayAccessorTest, Array_Constant) {
  GlobalConst("my_var", ty.array<f32, 3>(), array<f32, 3>());

  auto* acc = IndexAccessor("my_var", 2);
  WrapInFunction(acc);

  EXPECT_TRUE(r()->Resolve()) << r()->error();

  ASSERT_NE(TypeOf(acc), nullptr);
  EXPECT_TRUE(TypeOf(acc)->Is<sem::F32>()) << TypeOf(acc)->type_name();
}

TEST_F(ResolverArrayAccessorTest, Array_Dynamic_I32) {
  // let a : array<f32, 3> = 0;
  // var idx : i32 = 0;
  // var f : f32 = a[idx];
  auto* a = Const("a", ty.array<f32, 3>(), array<f32, 3>());
  auto* idx = Var("idx", ty.i32(), Construct(ty.i32()));
  auto* f = Var("f", ty.f32(), IndexAccessor("a", Expr(Source{{12, 34}}, idx)));
  Func("my_func", ast::VariableList{}, ty.void_(),
       {
           Decl(a),
           Decl(idx),
           Decl(f),
       },
       ast::DecorationList{});

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            "12:34 error: index must be signed or unsigned integer literal");
}

TEST_F(ResolverArrayAccessorTest, Array_Literal_F32) {
  // let a : array<f32, 3>;
  // var f : f32 = a[2.0f];
  auto* a = Const("a", ty.array<f32, 3>(), array<f32, 3>());
  auto* f =
      Var("a_2", ty.f32(), IndexAccessor("a", Expr(Source{{12, 34}}, 2.0f)));
  Func("my_func", ast::VariableList{}, ty.void_(),
       {
           Decl(a),
           Decl(f),
       },
       ast::DecorationList{});
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            "12:34 error: index must be of type 'i32' or 'u32', found: 'f32'");
}

TEST_F(ResolverArrayAccessorTest, Array_Literal_I32) {
  // let a : array<f32, 3>;
  // var f : f32 = a[2];
  auto* a = Const("a", ty.array<f32, 3>(), array<f32, 3>());
  auto* f = Var("a_2", ty.f32(), IndexAccessor("a", 2));
  Func("my_func", ast::VariableList{}, ty.void_(),
       {
           Decl(a),
           Decl(f),
       },
       ast::DecorationList{});
  EXPECT_TRUE(r()->Resolve()) << r()->error();
}

TEST_F(ResolverArrayAccessorTest, OOB_Array_U32_Literal) {
  // let a = array<f32, 3>;
  // let x = a[3u];
  auto* a = Const("a", nullptr, array<f32, 3>());
  auto* x = Const("x", nullptr, IndexAccessor("a", Expr(Source{{12, 34}}, 3u)));
  WrapInFunction(a, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Array_I32_Literal_TooLarge) {
  // let a = array<f32, 3>;
  // let x = a[3];
  auto* a = Const("a", nullptr, array<f32, 3>());
  auto* x = Const("x", nullptr, IndexAccessor("a", Expr(Source{{12, 34}}, 3)));
  WrapInFunction(a, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Array_I32_Literal_Negative) {
  // let a = array<f32, 3>;
  // let x = a[-1];
  auto* a = Const("a", nullptr, array<f32, 3>());
  auto* x = Const("x", nullptr, IndexAccessor("a", Expr(Source{{12, 34}}, -1)));
  WrapInFunction(a, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (-1) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_RuntimeArray_I32_Literal_Negative) {
  // [[block]]
  // struct S {
  //   a : array<f32>;
  // };
  // [[group(0), binding(0)]] var<storage, read> v : S;
  // {
  //   let x = v.a[-1];
  // }
  auto* s = Structure("S", {Member("a", ty.array<f32>())},
                      {create<ast::StructBlockDecoration>()});
  Global("v", ty.Of(s), ast::StorageClass::kStorage, ast::Access::kRead,
         ast::DecorationList{
             create<ast::BindingDecoration>(0),
             create<ast::GroupDecoration>(0),
         });
  auto* x = Const(
      "x", nullptr,
      IndexAccessor(MemberAccessor("v", "a"), Expr(Source{{12, 34}}, -1)));
  WrapInFunction(x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (-1) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Array_I32_Literal_NegativeWrap) {
  // var a : array<f32, 4000000000u>;
  // let x = a[-2000000000];
  auto* a = Var("a", ty.array(ty.f32(), 4000000000u));
  auto* x = Const("x", nullptr,
                  IndexAccessor("a", Expr(Source{{12, 34}}, -2000000000)));
  WrapInFunction(a, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (-2000000000) is out of bounds");
}

// TODO(jrprice): Enable when we support more constant expressions in accessors.
TEST_F(ResolverArrayAccessorTest, DISABLED_OOB_Array_TypeConstructor) {
  // let a = array<f32, 3>();
  // let x = a[u32(3.0)];
  auto* a = Const("a", nullptr, array<f32, 3>());
  auto* x = Const(
      "x", nullptr,
      IndexAccessor("a", Expr(Construct(Source{{12, 34}}, ty.u32(), 3.f))));
  WrapInFunction(a, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Matrix_U32_Literal) {
  // let m = mat2x3<f32>();
  // let x = m[3u];
  auto* m = Const("m", nullptr, Construct(ty.mat2x3<f32>()));
  auto* x = Const("x", nullptr, IndexAccessor("m", Expr(Source{{12, 34}}, 3u)));
  WrapInFunction(m, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Matrix_I32_Literal_TooLarge) {
  // let m = mat2x3<f32>();
  // let x = m[3];
  auto* m = Const("m", nullptr, Construct(ty.mat2x3<f32>()));
  auto* x = Const("x", nullptr, IndexAccessor("m", Expr(Source{{12, 34}}, 3)));
  WrapInFunction(m, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Matrix_I32_Literal_Negative) {
  // let m = mat2x3<f32>();
  // let x = m[-1];
  auto* m = Const("m", nullptr, Construct(ty.mat2x3<f32>()));
  auto* x = Const("x", nullptr, IndexAccessor("m", Expr(Source{{12, 34}}, -1)));
  WrapInFunction(m, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (-1) is out of bounds");
}

// TODO(jrprice): Enable when we support more constant expressions in accessors.
TEST_F(ResolverArrayAccessorTest, DISABLED_OOB_Matrix_TypeConstructor) {
  // let m = mat2x3<f32>();
  // let x = m[u32(3.0)];
  auto* m = Const("m", nullptr, Construct(ty.mat2x3<f32>()));
  auto* x = Const(
      "x", nullptr,
      IndexAccessor("m", Expr(Construct(Source{{12, 34}}, ty.u32(), 3.f))));
  WrapInFunction(m, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Vector_U32_Literal) {
  // let v = vec3<f32>();
  // let x = v[3u];
  auto* m = Const("v", nullptr, Construct(ty.vec3<f32>()));
  auto* x = Const("x", nullptr, IndexAccessor("v", Expr(Source{{12, 34}}, 3u)));
  WrapInFunction(m, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Vector_I32_Literal_TooLarge) {
  // let v = vec3<f32>();
  // let x = v[3];
  auto* m = Const("v", nullptr, Construct(ty.vec3<f32>()));
  auto* x = Const("x", nullptr, IndexAccessor("v", Expr(Source{{12, 34}}, 3)));
  WrapInFunction(m, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

TEST_F(ResolverArrayAccessorTest, OOB_Vector_I32_Literal_Negative) {
  // let v = vec3<f32>();
  // let x = v[-1];
  auto* m = Const("v", nullptr, Construct(ty.vec3<f32>()));
  auto* x = Const("x", nullptr, IndexAccessor("v", Expr(Source{{12, 34}}, -1)));
  WrapInFunction(m, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (-1) is out of bounds");
}

// TODO(jrprice): Enable when we support more constant expressions in accessors.
TEST_F(ResolverArrayAccessorTest, DISABLED_OOB_Vector_TypeConstructor) {
  // let v = vec3<f32>();
  // let x = v[u32(3.0)];
  auto* m = Const("v", nullptr, Construct(ty.vec3<f32>()));
  auto* x = Const(
      "x", nullptr,
      IndexAccessor("v", Expr(Construct(Source{{12, 34}}, ty.u32(), 3.f))));
  WrapInFunction(m, x);
  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: index (3) is out of bounds");
}

}  // namespace
}  // namespace resolver
}  // namespace tint
