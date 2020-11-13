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

#include <memory>

#include "gtest/gtest.h"
#include "src/ast/binding_decoration.h"
#include "src/ast/builtin_decoration.h"
#include "src/ast/constant_id_decoration.h"
#include "src/ast/context.h"
#include "src/ast/decorated_variable.h"
#include "src/ast/location_decoration.h"
#include "src/ast/set_decoration.h"
#include "src/ast/type/f32_type.h"
#include "src/ast/variable_decoration.h"
#include "src/writer/wgsl/generator_impl.h"

namespace tint {
namespace writer {
namespace wgsl {
namespace {

class WgslGeneratorImplVariableTest : public testing::Test {
 protected:
  template <typename T, typename... ARGS>
  T* create(ARGS&&... args) {
    return ast_.create<T>(std::forward<ARGS>(args)...);
  }

  ast::Context ast_;
  GeneratorImpl g;
};

TEST_F(WgslGeneratorImplVariableTest, Emit) {
  ast::type::F32Type f32;
  ast::Variable v("a", ast::StorageClass::kNone, &f32);

  ASSERT_TRUE(g.EmitVariable(&v)) << g.error();
  EXPECT_EQ(g.result(), R"(var a : f32;
)");
}

TEST_F(WgslGeneratorImplVariableTest, EmitStorageClass) {
  ast::type::F32Type f32;
  ast::Variable v("a", ast::StorageClass::kInput, &f32);

  ASSERT_TRUE(g.EmitVariable(&v)) << g.error();
  EXPECT_EQ(g.result(), R"(var<in> a : f32;
)");
}

TEST_F(WgslGeneratorImplVariableTest, EmitDecorated) {
  ast::type::F32Type f32;

  ast::VariableDecorationList decos;
  decos.push_back(create<ast::LocationDecoration>(2, Source{}));

  ast::DecoratedVariable dv;
  dv.set_name("a");
  dv.set_type(&f32);
  dv.set_decorations(std::move(decos));

  ASSERT_TRUE(g.EmitVariable(&dv)) << g.error();
  EXPECT_EQ(g.result(), R"([[location(2)]] var a : f32;
)");
}

TEST_F(WgslGeneratorImplVariableTest, EmitDecorated_Multiple) {
  ast::type::F32Type f32;

  ast::VariableDecorationList decos;
  decos.push_back(
      create<ast::BuiltinDecoration>(ast::Builtin::kPosition, Source{}));
  decos.push_back(create<ast::BindingDecoration>(0, Source{}));
  decos.push_back(create<ast::SetDecoration>(1, Source{}));
  decos.push_back(create<ast::LocationDecoration>(2, Source{}));
  decos.push_back(create<ast::ConstantIdDecoration>(42, Source{}));

  ast::DecoratedVariable dv;
  dv.set_name("a");
  dv.set_type(&f32);
  dv.set_decorations(std::move(decos));

  ASSERT_TRUE(g.EmitVariable(&dv)) << g.error();
  EXPECT_EQ(
      g.result(),
      R"([[builtin(position), binding(0), set(1), location(2), constant_id(42)]] var a : f32;
)");
}

TEST_F(WgslGeneratorImplVariableTest, EmitConstructor) {
  auto ident = create<ast::IdentifierExpression>("initializer");

  ast::type::F32Type f32;
  ast::Variable v("a", ast::StorageClass::kNone, &f32);
  v.set_constructor(std::move(ident));

  ASSERT_TRUE(g.EmitVariable(&v)) << g.error();
  EXPECT_EQ(g.result(), R"(var a : f32 = initializer;
)");
}

TEST_F(WgslGeneratorImplVariableTest, EmitConst) {
  auto ident = create<ast::IdentifierExpression>("initializer");

  ast::type::F32Type f32;
  ast::Variable v("a", ast::StorageClass::kNone, &f32);
  v.set_constructor(std::move(ident));
  v.set_is_const(true);

  ASSERT_TRUE(g.EmitVariable(&v)) << g.error();
  EXPECT_EQ(g.result(), R"(const a : f32 = initializer;
)");
}

}  // namespace
}  // namespace wgsl
}  // namespace writer
}  // namespace tint
