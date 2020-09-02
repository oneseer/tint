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

#include "gtest/gtest.h"
#include "src/ast/type/storage_texture_type.h"
#include "src/reader/wgsl/parser_impl.h"
#include "src/reader/wgsl/parser_impl_test_helper.h"

namespace tint {
namespace reader {
namespace wgsl {
namespace {

TEST_F(ParserImplTest, StorageTextureType_Invalid) {
  auto* p = parser("abc");
  ast::type::TextureDimension dim;
  ast::type::StorageAccess access;
  bool t = p->storage_texture_type(&dim, &access);
  ASSERT_FALSE(t);
  EXPECT_FALSE(p->has_error());
}

TEST_F(ParserImplTest, StorageTextureType_Readonly1d) {
  auto* p = parser("texture_ro_1d");
  ast::type::TextureDimension dim;
  ast::type::StorageAccess access;
  bool t = p->storage_texture_type(&dim, &access);
  ASSERT_TRUE(t);
  EXPECT_EQ(dim, ast::type::TextureDimension::k1d);
  EXPECT_EQ(access, ast::type::StorageAccess::kRead);
  EXPECT_FALSE(p->has_error());
}

}  // namespace
}  // namespace wgsl
}  // namespace reader
}  // namespace tint
