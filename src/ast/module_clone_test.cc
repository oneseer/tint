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

#include "src/ast/case_statement.h"

#include "gtest/gtest.h"
#include "src/ast/builder.h"
#include "src/ast/discard_statement.h"
#include "src/ast/function.h"
#include "src/ast/if_statement.h"
#include "src/ast/module.h"
#include "src/ast/sint_literal.h"
#include "src/ast/struct_block_decoration.h"
#include "src/ast/struct_member_offset_decoration.h"
#include "src/ast/type/i32_type.h"
#include "src/ast/type/struct_type.h"
#include "src/ast/type/u32_type.h"
#include "src/ast/uint_literal.h"

namespace tint {
namespace ast {
namespace {

class CloneTest : public testing::Test {
 public:
};

class ModuleBuilder : public ast::Builder {
 public:
  ModuleBuilder(tint::Context* ctx, tint::ast::Module* mod)
      : Builder(ctx, mod), file_(__FILE__, "") {}

  Module* BuildModule() {
    CreateFunction();
    CreateFunction();
    CreateFunction();
    return mod;
  }

 private:
#define CREATE_SOURCE() \
  Source{Source::Range{Source::Location{__LINE__, 0}}, &file_}

  Function* CreateFunction() {
    VariableList params;
    params.emplace_back(create<ast::Variable>(
        CreateName(), ast::StorageClass::kStorageBuffer, CreateType()));
    params.emplace_back(create<ast::Variable>(
        CreateName(), ast::StorageClass::kImage, CreateType()));
    params.emplace_back(create<ast::Variable>(
        CreateName(), ast::StorageClass::kUniformConstant, CreateType()));
    auto* body = create<ast::BlockStatement>();
    return create<ast::Function>(CREATE_SOURCE(), CreateName(), params, ty.f32,
                                 body);
  }

  std::string CreateName() {
    constexpr const char* words_a[] = {
        "jumping",   "swimming", "flying", "running", "sleeping", "hopping",
        "staring",   "crazy",    "dopy",   "loving",  "falling",  "shedding",
        "screaming", "fighting", "lying",  "flaming"};
    constexpr const char* words_b[] = {
        "fish",  "frog", "goat",  "ant",   "bug",    "snail", "bird", "eagle",
        "snake", "cat",  "mouse", "raven", "badger", "lion",  "eel",  "hippo"};
    return words_a[RandomNumber(15)] + std::string("_") +
           words_b[RandomNumber(15)];
  }

  type::Type* CreateType() {
    switch (RandomNumber(4)) {
      case 0:
        return ty.f32;
      case 1:
        return ty.u32;
      case 2:
        return ty.i32;
      case 3:
        return CreateStructType();
    }
  }

  type::StructType* CreateStructType() {
    return create<type::StructType>(CreateName(), CreateStruct());
  }

  Struct* CreateStruct() {
    StructMemberList members;
    members.emplace_back(CreateStructMember());
    members.emplace_back(CreateStructMember());
    members.emplace_back(CreateStructMember());
    auto* s = create<Struct>(CREATE_SOURCE(), members);
    s->set_decorations(CreateStructDecorationList());
  }

  StructMember* CreateStructMember() {
    return create<StructMember>(CREATE_SOURCE(), CreateName(), CreateType(),
                                CreateStructMemberDecorationList());
  }

  StructDecorationList CreateStructDecorationList() {
    return {create<StructBlockDecoration>(CREATE_SOURCE())};
  }

  StructMemberDecorationList CreateStructMemberDecorationList() {
    return {create<StructMemberOffsetDecoration>(RandomNumber(100),
                                                 CREATE_SOURCE())};
  }

  size_t RandomNumber(size_t limit) { return rng_counter_++ % limit; }
  int rng_counter_ = 0;
  Source::File file_;
};

TEST_F(CloneTest, Clone) {}

}  // namespace
}  // namespace ast
}  // namespace tint
