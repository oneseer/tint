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

#include <iostream>

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "src/debug.h"

namespace {

void TintInternalCompilerErrorReporter(const tint::diag::List& diagnostics) {
  auto printer = tint::diag::Printer::create(stderr, true);
  tint::diag::Formatter{}.format(diagnostics, printer.get());
  [] { FAIL() << "Internal Compiler Error"; }();

  bool internal_compiler_error = false;
  assert(internal_compiler_error);
  (void)internal_compiler_error;
}

}  // namespace

// Entry point for tint unit tests
int main(int argc, char** argv) {
  testing::InitGoogleMock(&argc, argv);

  tint::SetInternalCompilerErrorReporter(&TintInternalCompilerErrorReporter);

  return RUN_ALL_TESTS();
}
