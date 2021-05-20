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

#include "src/sem/texture_type.h"

#include "src/sem/test_helper.h"

namespace tint {
namespace sem {
namespace {

using TextureTypeTest = TestHelper;

TEST_F(TextureTypeTest, dim) {
  // Check that the dim() query returns the right dimensionality.

  // 2d
  Texture t_2d(ast::TextureDimension::k2d);
  EXPECT_EQ(ast::TextureDimension::k2d, t_2d.dim());

  // Cube
  Texture t_cube(ast::TextureDimension::kCube);
  EXPECT_EQ(ast::TextureDimension::kCube, t_cube.dim());
}

}  // namespace
}  // namespace sem
}  // namespace tint
