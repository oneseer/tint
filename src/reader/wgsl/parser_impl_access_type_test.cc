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
#include "src/ast/access_control.h"
#include "src/reader/wgsl/parser_impl.h"
#include "src/reader/wgsl/parser_impl_test_helper.h"

namespace tint {
namespace reader {
namespace wgsl {
namespace {

TEST_F(ParserImplTest, AccessType_Invalid) {
  auto* p = parser("1234");
  auto t = p->access_type();
  EXPECT_EQ(t, ast::AccessControl::kNone);
}

TEST_F(ParserImplTest, AccesType_Read) {
  auto* p = parser("read");
  auto t = p->access_type();
  EXPECT_EQ(t, ast::AccessControl::kReadOnly);
}

TEST_F(ParserImplTest, AccessType_Write) {
  auto* p = parser("write");
  auto t = p->access_type();
  EXPECT_EQ(t, ast::AccessControl::kWriteOnly);
}

TEST_F(ParserImplTest, AccessType_ReadWrite) {
  auto* p = parser("read_write");
  auto t = p->access_type();
  EXPECT_EQ(t, ast::AccessControl::kReadWrite);
}

}  // namespace
}  // namespace wgsl
}  // namespace reader
}  // namespace tint
