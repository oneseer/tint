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

#include "gtest/gtest.h"
#include "src/resolver/resolver_test_helper.h"
#include "src/sem/expression.h"

namespace tint {
namespace resolver {
namespace {

using ResolverDependencyGraphValidationTest = ResolverTest;

////////////////////////////////////////////////////////////////////////////////
// Used-before-declarated tests
////////////////////////////////////////////////////////////////////////////////
namespace used_before_decl_tests {

TEST_F(ResolverDependencyGraphValidationTest, FuncCallBeforeDecl) {
  // fn A() { B(); }
  // fn B() {}

  Func("A", {}, ty.void_(), {CallStmt(Call(Source{{12, 34}}, "B"))});
  Func(Source{{56, 78}}, "B", {}, ty.void_(), {Return()});

  EXPECT_FALSE(r()->Resolve());

  EXPECT_EQ(r()->error(),
            R"(12:34 error: function 'B' used before it has been declared
56:78 note: function 'B' declared here)");
}

TEST_F(ResolverDependencyGraphValidationTest, TypeConstructedBeforeDecl) {
  // fn F() {
  //   { _ = T(); }
  // }
  // type T = i32;

  Func("F", {}, ty.void_(),
       {Block(Ignore(Construct(ty.type_name(Source{{12, 34}}, "T"))))});
  Alias(Source{{56, 78}}, "T", ty.i32());

  EXPECT_FALSE(r()->Resolve());

  EXPECT_EQ(r()->error(),
            R"(12:34 error: alias 'T' used before it has been declared
56:78 note: alias 'T' declared here)");
}

TEST_F(ResolverDependencyGraphValidationTest, TypeUsedByLocalBeforeDecl) {
  // fn F() {
  //   { var v : T; }
  // }
  // type T = i32;

  Func("F", {}, ty.void_(),
       {Block(Decl(Var("v", ty.type_name(Source{{12, 34}}, "T"))))});
  Alias(Source{{56, 78}}, "T", ty.i32());

  EXPECT_FALSE(r()->Resolve());

  EXPECT_EQ(r()->error(),
            R"(12:34 error: alias 'T' used before it has been declared
56:78 note: alias 'T' declared here)");
}

TEST_F(ResolverDependencyGraphValidationTest, TypeUsedByParamBeforeDecl) {
  // fn F(p : T) {}
  // type T = i32;

  Func("F", {Param("p", ty.type_name(Source{{12, 34}}, "T"))}, ty.void_(), {});
  Alias(Source{{56, 78}}, "T", ty.i32());

  EXPECT_FALSE(r()->Resolve());

  EXPECT_EQ(r()->error(),
            R"(12:34 error: alias 'T' used before it has been declared
56:78 note: alias 'T' declared here)");
}

TEST_F(ResolverDependencyGraphValidationTest, TypeUsedAsReturnTypeBeforeDecl) {
  // fn F() -> T {}
  // type T = i32;

  Func("F", {}, ty.type_name(Source{{12, 34}}, "T"), {});
  Alias(Source{{56, 78}}, "T", ty.i32());

  EXPECT_FALSE(r()->Resolve());

  EXPECT_EQ(r()->error(),
            R"(12:34 error: alias 'T' used before it has been declared
56:78 note: alias 'T' declared here)");
}

TEST_F(ResolverDependencyGraphValidationTest, TypeByStructMemberBeforeDecl) {
  // struct S { m : T };
  // type T = i32;

  Structure("S", {Member("m", ty.type_name(Source{{12, 34}}, "T"))});
  Alias(Source{{56, 78}}, "T", ty.i32());

  EXPECT_FALSE(r()->Resolve());

  EXPECT_EQ(r()->error(),
            R"(12:34 error: alias 'T' used before it has been declared
56:78 note: alias 'T' declared here)");
}

TEST_F(ResolverDependencyGraphValidationTest, VarUsedBeforeDecl) {
  // fn F() {
  //   { G = 3.14f; }
  // }
  // var G: f32 = 2.1;

  Func("F", ast::VariableList{}, ty.void_(),
       {Block(Assign(Expr(Source{{12, 34}}, "G"), 3.14f))});

  Global(Source{{56, 78}}, "G", ty.f32(), ast::StorageClass::kPrivate,
         Expr(2.1f));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(12:34 error: var 'G' used before it has been declared
56:78 note: var 'G' declared here)");
}

}  // namespace used_before_decl_tests

////////////////////////////////////////////////////////////////////////////////
// Not-declared tests
////////////////////////////////////////////////////////////////////////////////
namespace undeclared_tests {

TEST_F(ResolverDependencyGraphValidationTest, Alias_UnknownType) {
  // type T = UNKNOWN;

  Alias("T", ty.type_name(Source{{12, 34}}, "UNKNOWN"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: unknown type: 'UNKNOWN'");
}

TEST_F(ResolverDependencyGraphValidationTest, Struct_Member_UnknownType) {
  // struct S {
  //   a: UNKNOWN;
  // };

  Structure("S", {Member("a", ty.type_name(Source{{12, 34}}, "UNKNOWN"))});

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "12:34 error: unknown type: 'UNKNOWN'");
}

TEST_F(ResolverDependencyGraphValidationTest, GlobalVar_UnknownType) {
  // var<private> V : UNKNOWN;

  Global(Source{{12, 34}}, "V", ty.type_name(Source{{56, 78}}, "UNKNOWN"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "56:78 error: unknown type: 'UNKNOWN'");
}

TEST_F(ResolverDependencyGraphValidationTest, GlobalLet_UnknownType) {
  // let V : UNKNOWN = 1;

  GlobalConst(Source{{12, 34}}, "V", ty.type_name(Source{{56, 78}}, "UNKNOWN"),
              Expr(1));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(), "56:78 error: unknown type: 'UNKNOWN'");
}

}  // namespace undeclared_tests

////////////////////////////////////////////////////////////////////////////////
// Recursive dependency tests
////////////////////////////////////////////////////////////////////////////////
namespace recursive_tests {

TEST_F(ResolverDependencyGraphValidationTest, RecursiveCall_Direct) {
  // fn main() { main(); }

  Func(Source{{12, 34}}, "main", {}, ty.void_(),
       {CallStmt(Call(Source{{56, 78}}, "main"))});

  EXPECT_FALSE(r()->Resolve());

  EXPECT_EQ(r()->error(),
            R"(12:34 error: cyclic dependency found: 'main' -> 'main'
56:78 note: function 'main' calls function 'main' here)");
}

TEST_F(ResolverDependencyGraphValidationTest, RecursiveCall_Indirect) {
  // 1: fn a() { b(); }
  // 2: fn e() { }
  // 3: fn d() { e(); b(); }
  // 4: fn c() { d(); }
  // 5: fn b() { c(); }

  Func(Source{{1, 1}}, "a", {}, ty.void_(),
       {CallStmt(Call(Source{{1, 10}}, "b"))});
  Func(Source{{2, 1}}, "e", {}, ty.void_(), {});
  Func(Source{{3, 1}}, "d", {}, ty.void_(),
       {
           CallStmt(Call(Source{{3, 10}}, "e")),
           CallStmt(Call(Source{{3, 10}}, "b")),
       });
  Func(Source{{4, 1}}, "c", {}, ty.void_(),
       {CallStmt(Call(Source{{4, 10}}, "d"))});
  Func(Source{{5, 1}}, "b", {}, ty.void_(),
       {CallStmt(Call(Source{{5, 10}}, "c"))});

  EXPECT_FALSE(r()->Resolve());

  EXPECT_EQ(r()->error(),
            R"(5:1 error: cyclic dependency found: 'b' -> 'c' -> 'd' -> 'b'
5:10 note: function 'b' calls function 'c' here
4:10 note: function 'c' calls function 'd' here
3:10 note: function 'd' calls function 'b' here)");
}

TEST_F(ResolverDependencyGraphValidationTest,
       Alias_RecursiveDependency_Direct) {
  // type T = T;

  Alias(Source{{12, 34}}, "T", ty.type_name(Source{{56, 78}}, "T"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(12:34 error: cyclic dependency found: 'T' -> 'T'
56:78 note: alias 'T' references alias 'T' here)");
}

TEST_F(ResolverDependencyGraphValidationTest,
       Alias_RecursiveDependency_Indirect) {
  // 1: type Y = Z;
  // 2: type X = Y;
  // 3: type Z = X;

  Alias(Source{{1, 1}}, "Y", ty.type_name(Source{{1, 10}}, "Z"));
  Alias(Source{{2, 1}}, "X", ty.type_name(Source{{2, 10}}, "Y"));
  Alias(Source{{3, 1}}, "Z", ty.type_name(Source{{3, 10}}, "X"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(1:1 error: cyclic dependency found: 'Y' -> 'Z' -> 'X' -> 'Y'
1:10 note: alias 'Y' references alias 'Z' here
3:10 note: alias 'Z' references alias 'X' here
2:10 note: alias 'X' references alias 'Y' here)");
}

TEST_F(ResolverDependencyGraphValidationTest,
       Struct_RecursiveDependency_Direct) {
  // struct S {
  //   a: S;
  // };

  Structure(Source{{12, 34}}, "S",
            {Member("a", ty.type_name(Source{{56, 78}}, "S"))});

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(12:34 error: cyclic dependency found: 'S' -> 'S'
56:78 note: struct 'S' references struct 'S' here)");
}

TEST_F(ResolverDependencyGraphValidationTest,
       Struct_RecursiveDependency_Indirect) {
  // 1: struct Y { z: Z; };
  // 2: struct X { y: Y; };
  // 3: struct Z { x: X; };

  Structure(Source{{1, 1}}, "Y",
            {Member("z", ty.type_name(Source{{1, 10}}, "Z"))});
  Structure(Source{{2, 1}}, "X",
            {Member("y", ty.type_name(Source{{2, 10}}, "Y"))});
  Structure(Source{{3, 1}}, "Z",
            {Member("x", ty.type_name(Source{{3, 10}}, "X"))});

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(1:1 error: cyclic dependency found: 'Y' -> 'Z' -> 'X' -> 'Y'
1:10 note: struct 'Y' references struct 'Z' here
3:10 note: struct 'Z' references struct 'X' here
2:10 note: struct 'X' references struct 'Y' here)");
}

TEST_F(ResolverDependencyGraphValidationTest,
       GlobalVar_RecursiveDependency_Direct) {
  // var<private> V : i32 = V;

  Global(Source{{12, 34}}, "V", ty.i32(), Expr(Source{{56, 78}}, "V"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(12:34 error: cyclic dependency found: 'V' -> 'V'
56:78 note: var 'V' references var 'V' here)");
}

TEST_F(ResolverDependencyGraphValidationTest,
       GlobalLet_RecursiveDependency_Direct) {
  // let V : i32 = V;

  GlobalConst(Source{{12, 34}}, "V", ty.i32(), Expr(Source{{56, 78}}, "V"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(12:34 error: cyclic dependency found: 'V' -> 'V'
56:78 note: let 'V' references let 'V' here)");
}

TEST_F(ResolverDependencyGraphValidationTest,
       GlobalVar_RecursiveDependency_Indirect) {
  // 1: var<private> Y : i32 = Z;
  // 2: var<private> X : i32 = Y;
  // 3: var<private> Z : i32 = X;

  Global(Source{{1, 1}}, "Y", ty.i32(), Expr(Source{{1, 10}}, "Z"));
  Global(Source{{2, 1}}, "X", ty.i32(), Expr(Source{{2, 10}}, "Y"));
  Global(Source{{3, 1}}, "Z", ty.i32(), Expr(Source{{3, 10}}, "X"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(1:1 error: cyclic dependency found: 'Y' -> 'Z' -> 'X' -> 'Y'
1:10 note: var 'Y' references var 'Z' here
3:10 note: var 'Z' references var 'X' here
2:10 note: var 'X' references var 'Y' here)");
}

TEST_F(ResolverDependencyGraphValidationTest,
       GlobalLet_RecursiveDependency_Indirect) {
  // 1: let Y : i32 = Z;
  // 2: let X : i32 = Y;
  // 3: let Z : i32 = X;

  GlobalConst(Source{{1, 1}}, "Y", ty.i32(), Expr(Source{{1, 10}}, "Z"));
  GlobalConst(Source{{2, 1}}, "X", ty.i32(), Expr(Source{{2, 10}}, "Y"));
  GlobalConst(Source{{3, 1}}, "Z", ty.i32(), Expr(Source{{3, 10}}, "X"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(1:1 error: cyclic dependency found: 'Y' -> 'Z' -> 'X' -> 'Y'
1:10 note: let 'Y' references let 'Z' here
3:10 note: let 'Z' references let 'X' here
2:10 note: let 'X' references let 'Y' here)");
}

TEST_F(ResolverDependencyGraphValidationTest, Mixed_RecursiveDependencies) {
  // 1: fn F() -> R { return Z; }
  // 2: type A = S;
  // 3: struct S { a : A };
  // 4: var Z = L;
  // 5: type R = A;
  // 6: let L : S = Z;

  Func(Source{{1, 1}}, "F", {}, ty.type_name(Source{{1, 5}}, "R"),
       {Return(Expr(Source{{1, 10}}, "Z"))});
  Alias(Source{{2, 1}}, "A", ty.type_name(Source{{2, 10}}, "S"));
  Structure(Source{{3, 1}}, "S",
            {Member("a", ty.type_name(Source{{3, 10}}, "A"))});
  Global(Source{{4, 1}}, "Z", nullptr, Expr(Source{{4, 10}}, "L"));
  Alias(Source{{5, 1}}, "R", ty.type_name(Source{{5, 10}}, "A"));
  GlobalConst(Source{{6, 1}}, "L", ty.type_name(Source{{5, 5}}, "S"),
              Expr(Source{{5, 10}}, "Z"));

  EXPECT_FALSE(r()->Resolve());
  EXPECT_EQ(r()->error(),
            R"(3:1 error: cyclic dependency found: 'S' -> 'A' -> 'S'
3:10 note: struct 'S' references alias 'A' here
2:10 note: alias 'A' references struct 'S' here
4:1 error: cyclic dependency found: 'Z' -> 'L' -> 'Z'
4:10 note: var 'Z' references let 'L' here
5:10 note: let 'L' references var 'Z' here)");
}

}  // namespace recursive_tests

////////////////////////////////////////////////////////////////////////////////
// Redeclaration tests
////////////////////////////////////////////////////////////////////////////////
namespace redeclaration_tests {

enum class DeclKind {
  GlobalVar,
  GlobalLet,
  Alias,
  Struct,
  Function,
  LocalVar,
  LocalLet,
};

inline std::ostream& operator<<(std::ostream& out, const DeclKind& k) {
  switch (k) {
    case DeclKind::GlobalVar:
      return out << "global var";
    case DeclKind::GlobalLet:
      return out << "global let";
    case DeclKind::Alias:
      return out << "alias";
    case DeclKind::Struct:
      return out << "struct";
    case DeclKind::Function:
      return out << "function";
    case DeclKind::LocalVar:
      return out << "local var";
    case DeclKind::LocalLet:
      return out << "local let";
  }
  return out << "<unknown>";
}

DeclKind kAllDeclKinds[] = {
    DeclKind::GlobalVar, DeclKind::GlobalLet, DeclKind::Alias,
    DeclKind::Struct,    DeclKind::Function,  DeclKind::LocalVar,
    DeclKind::LocalLet,
};

using ResolverDependencyRedeclarationTest =
    ResolverTestWithParam<std::tuple<DeclKind, DeclKind>>;

TEST_P(ResolverDependencyRedeclarationTest, Test) {
  const auto symbol = Sym("SYMBOL");

  std::vector<const ast::Statement*> func_stmts;
  struct DeclInfo {
    std::string kind;
    bool is_global;
  };
  auto declare = [&](Source source, DeclKind k) -> DeclInfo {
    switch (k) {
      case DeclKind::GlobalVar:
        Global(source, symbol, ty.i32());
        return {"var", true};
      case DeclKind::GlobalLet:
        GlobalConst(source, symbol, ty.i32(), Expr(1));
        return {"let", true};
      case DeclKind::Alias:
        Alias(source, symbol, ty.i32());
        return {"alias", true};
      case DeclKind::Struct:
        Structure(source, symbol, {Member("m", ty.i32())});
        return {"struct", true};
      case DeclKind::Function:
        Func(source, symbol, {}, ty.void_(), {});
        return {"function", true};
      case DeclKind::LocalVar:
        func_stmts.emplace_back(Decl(Var(source, symbol, ty.i32())));
        return {"var", false};
      case DeclKind::LocalLet:
        func_stmts.emplace_back(Decl(Const(source, symbol, ty.i32(), Expr(1))));
        return {"let", false};
    }
    return {"<unknown>", false};
  };

  auto a = declare(Source{{12, 34}}, std::get<0>(GetParam()));
  auto b = declare(Source{{56, 78}}, std::get<1>(GetParam()));

  if (func_stmts.size()) {
    Func("func", {}, ty.void_(), {Block(func_stmts)});
  }

  if (a.is_global == b.is_global) {
    EXPECT_FALSE(r()->Resolve());
    EXPECT_EQ(r()->error(),
              R"(56:78 error: redeclaration of 'SYMBOL'
12:34 note: 'SYMBOL' previously declared here)");
  } else {
    EXPECT_TRUE(r()->Resolve()) << r()->error();
  }
}

INSTANTIATE_TEST_SUITE_P(ResolverTest,
                         ResolverDependencyRedeclarationTest,
                         testing::Combine(testing::ValuesIn(kAllDeclKinds),
                                          testing::ValuesIn(kAllDeclKinds)));

}  // namespace redeclaration_tests

}  // namespace
}  // namespace resolver
}  // namespace tint
