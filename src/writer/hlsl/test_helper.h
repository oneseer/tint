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

#ifndef SRC_WRITER_HLSL_TEST_HELPER_H_
#define SRC_WRITER_HLSL_TEST_HELPER_H_

#include <sstream>
#include <string>

#include "src/test_helper.h"
#include "src/writer/hlsl/generator_impl.h"

namespace tint {
namespace writer {
namespace hlsl {

/// Helper class for testing
class TestHelper : public test::ASTHelper, public testing::Test {
 public:
  /// @returns the result string
  std::string result() const { return out_.str(); }

  /// @returns the pre result string
  std::string pre_result() const { return pre_.str(); }

  /// The generator
  GeneratorImpl gen{&mod};

  /// The output stream
  std::ostringstream out;

  /// The pre-out stream
  std::ostringstream pre;
};

}  // namespace hlsl
}  // namespace writer
}  // namespace tint

#endif  // SRC_WRITER_HLSL_TEST_HELPER_H_
