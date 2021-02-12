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

#include "src/debug.h"

#include "gmock/gmock.h"
#include "gtest/gtest-spi.h"
#include "gtest/gtest.h"

namespace tint {
namespace {

using ::testing::HasSubstr;

TEST(DebugTest, Unreachable) {
#ifndef NDEBUG
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wused-but-marked-unused"
#pragma clang diagnostic ignored "-Wcovered-switch-default"

  EXPECT_DEATH_IF_SUPPORTED(
      {
        diag::List diagnostics;
        TINT_UNREACHABLE(diagnostics);
      },
      R"(debug_test.cc:\d+ internal compiler error: TINT_UNREACHABLE)");

#pragma clang diagnostic pop
#else

  EXPECT_FATAL_FAILURE(
      {
        diag::List diagnostics;
        TINT_UNREACHABLE(diagnostics);
      },
      "internal compiler error");

#endif  // NDEBUG
}

}  // namespace
}  // namespace tint
