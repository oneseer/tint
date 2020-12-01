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

#include "src/transform/first_index_offset_transform.h"

#include <memory>
#include <string>
#include <utility>

#include "gtest/gtest.h"
#include "src/ast/block_statement.h"
#include "src/ast/builtin.h"
#include "src/ast/builtin_decoration.h"
#include "src/ast/call_expression.h"
#include "src/ast/call_statement.h"
#include "src/ast/decorated_variable.h"
#include "src/ast/function.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/module.h"
#include "src/ast/return_statement.h"
#include "src/ast/storage_class.h"
#include "src/ast/type/u32_type.h"
#include "src/ast/variable.h"
#include "src/ast/variable_decoration.h"
#include "src/context.h"
#include "src/source.h"
#include "src/transform/manager.h"

namespace tint {
namespace transform {
namespace {

class FirstIndexOffsetTransformTest : public testing::Test {
 public:
  FirstIndexOffsetTransformTest() {
    mod_ = std::make_unique<ast::Module>();
    manager_ = std::make_unique<Manager>(&ctx_, mod_.get());
  }

  void AddTransformer(uint32_t binding, uint32_t set) {
    manager_->append(std::make_unique<FirstIndexOffsetTransform>(
        &ctx_, mod_.get(), binding, set));
  }

  void AddBuiltinInput(const std::string& name, ast::Builtin builtin) {
    auto* u32_type = GetU32Type();
    auto* var =
        create<ast::Variable>(name, ast::StorageClass::kInput, u32_type);
    auto* dec_var = create<ast::DecoratedVariable>(var);
    ast::VariableDecorationList decs;
    decs.push_back(create<ast::BuiltinDecoration>(builtin, Source{}));
    dec_var->set_decorations(std::move(decs));
    mod_->AddGlobalVariable(dec_var);
  }

  ast::Function* AddFunction(const std::string& name,
                             ast::VariableList params = {}) {
    auto* func = create<ast::Function>(name, std::move(params), GetU32Type(),
                                       create<ast::BlockStatement>());
    mod_->AddFunction(func);
    return func;
  }

  ast::type::Type* GetU32Type() { return create<ast::type::U32>(); }

  ast::Module* mod() { return mod_.get(); }
  Manager* manager() { return manager_.get(); }

  /// Creates a new `ast::Node` owned by the Module. When the Module is
  /// destructed, the `ast::Node` will also be destructed.
  /// @param args the arguments to pass to the type constructor
  /// @returns the node pointer
  template <typename T, typename... ARGS>
  T* create(ARGS&&... args) {
    return mod_->create<T>(std::forward<ARGS>(args)...);
  }

  Context ctx_;
  std::unique_ptr<ast::Module> mod_;
  std::unique_ptr<Manager> manager_;
};

TEST_F(FirstIndexOffsetTransformTest, Error_AlreadyTransformed) {
  AddBuiltinInput("vert_idx", ast::Builtin::kVertexIdx);
  AddTransformer(0, 0);
  AddTransformer(1, 1);
  EXPECT_FALSE(manager()->Run());
  EXPECT_EQ(manager()->error(),
            "First index offset transform has already been applied.");
}

TEST_F(FirstIndexOffsetTransformTest, EmptyModule) {
  AddTransformer(0, 0);
  EXPECT_TRUE(manager()->Run());
  EXPECT_EQ("Module{\n}\n", mod()->to_str());
}

TEST_F(FirstIndexOffsetTransformTest, BasicModuleVertexIndex) {
  AddBuiltinInput("vert_idx", ast::Builtin::kVertexIdx);
  ast::Function* func = AddFunction("test");
  func->body()->append(create<ast::ReturnStatement>(
      create<ast::IdentifierExpression>("vert_idx")));
  AddTransformer(1, 2);
  EXPECT_TRUE(manager()->Run());
  EXPECT_EQ(R"(Module{
  TintFirstIndexOffsetData Struct{
    [[block]]
    StructMember{[[ offset 0 ]] _tint_first_vertex_index: __u32}
    StructMember{[[ offset 4 ]] _tint_first_instance_index: __u32}
  }
  DecoratedVariable{
    Decorations{
      BuiltinDecoration{vertex_idx}
    }
    _tint_first_index_offset_vert_idx
    in
    __u32
  }
  DecoratedVariable{
    Decorations{
      BindingDecoration{1}
      SetDecoration{2}
    }
    _tint_first_index_data
    uniform
    __struct_TintFirstIndexOffsetData
  }
  Function test -> __u32
  ()
  {
    VariableDeclStatement{
      VariableConst{
        vert_idx
        none
        __u32
        {
          Binary[__u32]{
            Identifier[__ptr_in__u32]{_tint_first_index_offset_vert_idx}
            add
            MemberAccessor[__ptr_uniform__u32]{
              Identifier[__ptr_uniform__struct_TintFirstIndexOffsetData]{_tint_first_index_data}
              Identifier[not set]{_tint_first_vertex_index}
            }
          }
        }
      }
    }
    Return{
      {
        Identifier[__u32]{vert_idx}
      }
    }
  }
}
)",
            mod()->to_str());
}

TEST_F(FirstIndexOffsetTransformTest, BasicModuleInstanceIndex) {
  AddBuiltinInput("inst_idx", ast::Builtin::kInstanceIdx);
  AddTransformer(1, 7);
  EXPECT_TRUE(manager()->Run());
  EXPECT_EQ(R"(Module{
  TintFirstIndexOffsetData Struct{
    [[block]]
    StructMember{[[ offset 0 ]] _tint_first_vertex_index: __u32}
    StructMember{[[ offset 4 ]] _tint_first_instance_index: __u32}
  }
  DecoratedVariable{
    Decorations{
      BuiltinDecoration{instance_idx}
    }
    _tint_first_index_offset_inst_idx
    in
    __u32
  }
  DecoratedVariable{
    Decorations{
      BindingDecoration{1}
      SetDecoration{7}
    }
    _tint_first_index_data
    uniform
    __struct_TintFirstIndexOffsetData
  }
}
)",
            mod()->to_str());
}

TEST_F(FirstIndexOffsetTransformTest, ShadowedBuiltin) {
  AddBuiltinInput("vert_idx", ast::Builtin::kVertexIdx);
  ast::Function* func = AddFunction(
      "test", {create<ast::Variable>("vert_idx", ast::StorageClass::kNone,
                                     GetU32Type())});
  func->body()->append(create<ast::ReturnStatement>(
      create<ast::IdentifierExpression>("vert_idx")));
  AddTransformer(2, 1);
  EXPECT_TRUE(manager()->Run());
  EXPECT_EQ(R"(Module{
  TintFirstIndexOffsetData Struct{
    [[block]]
    StructMember{[[ offset 0 ]] _tint_first_vertex_index: __u32}
    StructMember{[[ offset 4 ]] _tint_first_instance_index: __u32}
  }
  DecoratedVariable{
    Decorations{
      BuiltinDecoration{vertex_idx}
    }
    _tint_first_index_offset_vert_idx
    in
    __u32
  }
  DecoratedVariable{
    Decorations{
      BindingDecoration{2}
      SetDecoration{1}
    }
    _tint_first_index_data
    uniform
    __struct_TintFirstIndexOffsetData
  }
  Function test -> __u32
  (
    Variable{
      vert_idx
      none
      __u32
    }
  )
  {
    Return{
      {
        Identifier[__ptr_none__u32]{vert_idx}
      }
    }
  }
}
)",
            mod()->to_str());
}

TEST_F(FirstIndexOffsetTransformTest, NestedCalls) {
  AddBuiltinInput("vert_idx", ast::Builtin::kVertexIdx);
  ast::Function* func1 = AddFunction("func1");
  func1->body()->append(create<ast::ReturnStatement>(
      create<ast::IdentifierExpression>("vert_idx")));
  ast::Function* func2 = AddFunction("func2");
  func2->body()->append(
      create<ast::ReturnStatement>(create<ast::CallExpression>(
          create<ast::IdentifierExpression>("func1"), ast::ExpressionList{})));
  AddTransformer(2, 2);
  EXPECT_TRUE(manager()->Run());
  EXPECT_EQ(R"(Module{
  TintFirstIndexOffsetData Struct{
    [[block]]
    StructMember{[[ offset 0 ]] _tint_first_vertex_index: __u32}
    StructMember{[[ offset 4 ]] _tint_first_instance_index: __u32}
  }
  DecoratedVariable{
    Decorations{
      BuiltinDecoration{vertex_idx}
    }
    _tint_first_index_offset_vert_idx
    in
    __u32
  }
  DecoratedVariable{
    Decorations{
      BindingDecoration{2}
      SetDecoration{2}
    }
    _tint_first_index_data
    uniform
    __struct_TintFirstIndexOffsetData
  }
  Function func1 -> __u32
  ()
  {
    VariableDeclStatement{
      VariableConst{
        vert_idx
        none
        __u32
        {
          Binary[__u32]{
            Identifier[__ptr_in__u32]{_tint_first_index_offset_vert_idx}
            add
            MemberAccessor[__ptr_uniform__u32]{
              Identifier[__ptr_uniform__struct_TintFirstIndexOffsetData]{_tint_first_index_data}
              Identifier[not set]{_tint_first_vertex_index}
            }
          }
        }
      }
    }
    Return{
      {
        Identifier[__u32]{vert_idx}
      }
    }
  }
  Function func2 -> __u32
  ()
  {
    Return{
      {
        Call[__u32]{
          Identifier[__u32]{func1}
          (
          )
        }
      }
    }
  }
}
)",
            mod()->to_str());
}

}  // namespace
}  // namespace transform
}  // namespace tint
