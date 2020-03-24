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

#include "src/reader/spirv/type_converter.h"

#include <sstream>
#include <string>

#include "gmock/gmock.h"
#include "spirv/unified1/spirv.h"

namespace tint {
namespace reader {
namespace spirv {
namespace {

class SpvParserTest_TypeConverter : public ::testing::Test {
 public:
  SpvParserTest_TypeConverter()
      : success_(true), fail_stream_(&success_, &errors_) {}

  std::string error() const { return errors_.str(); }

 protected:
  bool success_ = true;
  std::stringstream errors_;
  FailStream fail_stream_;
};

TEST_F(SpvParserTest_TypeConverter, InvalidId) {
  TypeConverter tc(fail_stream_);
  const auto result = tc.Convert(100);
  EXPECT_EQ(result, nullptr);
  EXPECT_FALSE(success_);
  EXPECT_THAT(error(), ::testing::Eq("unknown SPIR-V type id: 100"));
}

}  // namespace
}  // namespace spirv
}  // namespace reader
}  // namespace tint
