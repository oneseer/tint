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

#include "src/ast/translation_unit.h"

#include <sstream>
#include <utility>

#include "gmock/gmock.h"
#include "src/ast/function.h"
#include "src/ast/test_helper.h"
#include "src/ast/variable.h"
#include "src/type/alias_type.h"
#include "src/type/f32_type.h"
#include "src/type/struct_type.h"

namespace tint {
namespace ast {
namespace {

using TranslationUnitTest = TestHelper;

TEST_F(TranslationUnitTest, Creation) {
  EXPECT_EQ(Program(std::move(*builder)).AST().Functions().size(), 0u);
}

TEST_F(TranslationUnitTest, ToStrEmitsPreambleAndPostamble) {
  const auto str = Program(std::move(*builder)).AST().to_str();
  auto* const expected = "Module{\n}\n";
  EXPECT_EQ(str, expected);
}

TEST_F(TranslationUnitTest, LookupFunction) {
  auto* func = Func("main", VariableList{}, ty.f32, StatementList{},
                    ast::FunctionDecorationList{});
  builder->AST().Functions().Add(func);
  Program program(std::move(*builder));
  EXPECT_EQ(func,
            program.AST().Functions().Find(program.Symbols().Get("main")));
}

TEST_F(TranslationUnitTest, LookupFunctionMissing) {
  Program program(std::move(*builder));
  EXPECT_EQ(nullptr,
            program.AST().Functions().Find(program.Symbols().Get("Missing")));
}

TEST_F(TranslationUnitTest, IsValid_Empty) {
  Program program(std::move(*builder));
  EXPECT_TRUE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_GlobalVariable) {
  auto* var = Var("var", StorageClass::kInput, ty.f32);
  builder->AST().AddGlobalVariable(var);
  Program program(std::move(*builder));
  EXPECT_TRUE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Null_GlobalVariable) {
  builder->AST().AddGlobalVariable(nullptr);
  Program program(std::move(*builder));
  EXPECT_FALSE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Invalid_GlobalVariable) {
  auto* var = Var("var", StorageClass::kInput, nullptr);
  builder->AST().AddGlobalVariable(var);
  Program program(std::move(*builder));
  EXPECT_FALSE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Alias) {
  auto* alias = ty.alias("alias", ty.f32);
  builder->AST().AddConstructedType(alias);
  Program program(std::move(*builder));
  EXPECT_TRUE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Null_Alias) {
  builder->AST().AddConstructedType(nullptr);
  Program program(std::move(*builder));
  EXPECT_FALSE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Struct) {
  auto* st = ty.struct_("name", {});
  auto* alias = ty.alias("name", st);
  builder->AST().AddConstructedType(alias);
  Program program(std::move(*builder));
  EXPECT_TRUE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Struct_EmptyName) {
  auto* st = ty.struct_("", {});
  auto* alias = ty.alias("name", st);
  builder->AST().AddConstructedType(alias);
  Program program(std::move(*builder));
  EXPECT_FALSE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Function) {
  auto* func = Func("main", VariableList(), ty.f32, StatementList{},
                    ast::FunctionDecorationList{});

  builder->AST().Functions().Add(func);
  Program program(std::move(*builder));
  EXPECT_TRUE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Null_Function) {
  builder->AST().Functions().Add(nullptr);
  Program program(std::move(*builder));
  EXPECT_FALSE(program.AST().IsValid());
}

TEST_F(TranslationUnitTest, IsValid_Invalid_Function) {
  auto* func = Func("main", VariableList{}, nullptr, StatementList{},
                    ast::FunctionDecorationList{});

  builder->AST().Functions().Add(func);
  Program program(std::move(*builder));
  EXPECT_FALSE(program.AST().IsValid());
}

}  // namespace
}  // namespace ast
}  // namespace tint
