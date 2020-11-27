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

#include "src/ast/set_decoration.h"

#include "src/ast/binding_decoration.h"
#include "src/ast/builtin_decoration.h"
#include "src/ast/constant_id_decoration.h"
#include "src/ast/location_decoration.h"
#include "src/ast/test_helper.h"

namespace tint {
namespace ast {
namespace {

using SetDecorationTest = TestHelper;

TEST_F(SetDecorationTest, Creation) {
  SetDecoration d{2, Source{}};
  EXPECT_EQ(2u, d.value());
}

TEST_F(SetDecorationTest, Is) {
  SetDecoration set{2, Source{}};
  Decoration* d = &set;
  EXPECT_FALSE(d->Is<ast::BindingDecoration>());
  EXPECT_FALSE(d->Is<ast::BuiltinDecoration>());
  EXPECT_FALSE(d->Is<ast::ConstantIdDecoration>());
  EXPECT_FALSE(d->Is<ast::LocationDecoration>());
  EXPECT_TRUE(d->Is<ast::SetDecoration>());
}

TEST_F(SetDecorationTest, ToStr) {
  SetDecoration d{2, Source{}};
  std::ostringstream out;
  d.to_str(out, 0);
  EXPECT_EQ(out.str(), R"(SetDecoration{2}
)");
}

}  // namespace
}  // namespace ast
}  // namespace tint
