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

#include "src/utils/tmpfile.h"

#include <fstream>

#include "gtest/gtest.h"

namespace tint {
namespace {

TEST(TmpFileTest, WriteReadDelete) {
  std::string path;
  {
    TmpFile tmp;
    tmp << "hello world\n";

    path = tmp.Path();

    std::ifstream file(path);
    ASSERT_TRUE(file);
    std::string line;
    std::getline(file, line);
    EXPECT_EQ(line, "hello world");
  }

  std::ifstream file(path);
  ASSERT_FALSE(file);
}

}  // namespace
}  // namespace tint
