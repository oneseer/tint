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
#include "src/writer/spirv/builder.h"
#include "src/writer/spirv/spv_dump.h"

namespace tint {
namespace writer {
namespace spirv {
namespace {

struct TestData {
  ast::type::ImageFormat ast_format;
  SpvImageFormat_ spv_format;
  bool extended_format = false;
};
inline std::ostream& operator<<(std::ostream& out, TestData data) {
  out << data.ast_format;
  return out;
}
using ImageFormatConversionTest = testing::TestWithParam<TestData>;

TEST_P(ImageFormatConversionTest, ImageFormatConversion) {
  auto param = GetParam();

  ast::Module mod;
  Builder b(&mod);

  EXPECT_EQ(b.convert_image_format_to_spv(param.ast_format), param.spv_format);

  if (param.extended_format) {
    EXPECT_EQ(DumpInstructions(b.capabilities()),
              R"(OpCapability StorageImageExtendedFormats
)");
  } else {
    EXPECT_EQ(DumpInstructions(b.capabilities()), "");
  }
}

INSTANTIATE_TEST_SUITE_P(
    BuilderTest,
    ImageFormatConversionTest,
    testing::Values(TestData{ast::type::ImageFormat::kR8Unorm,
                             SpvImageFormat_::SpvImageFormatR8, true},
                    TestData{ast::type::ImageFormat::kR8Snorm,
                             SpvImageFormat_::SpvImageFormatR8Snorm, true},
                    TestData{ast::type::ImageFormat::kR8Uint,
                             SpvImageFormat_::SpvImageFormatR8ui, true},
                    TestData{ast::type::ImageFormat::kR8Sint,
                             SpvImageFormat_::SpvImageFormatR8i, true},
                    TestData{ast::type::ImageFormat::kR16Uint,
                             SpvImageFormat_::SpvImageFormatR16ui, true},
                    TestData{ast::type::ImageFormat::kR16Sint,
                             SpvImageFormat_::SpvImageFormatR16i, true},
                    TestData{ast::type::ImageFormat::kR16Float,
                             SpvImageFormat_::SpvImageFormatR16f, true},
                    TestData{ast::type::ImageFormat::kRg8Unorm,
                             SpvImageFormat_::SpvImageFormatRg8, true},
                    TestData{ast::type::ImageFormat::kRg8Snorm,
                             SpvImageFormat_::SpvImageFormatRg8Snorm, true},
                    TestData{ast::type::ImageFormat::kRg8Uint,
                             SpvImageFormat_::SpvImageFormatRg8ui, true},
                    TestData{ast::type::ImageFormat::kRg8Sint,
                             SpvImageFormat_::SpvImageFormatRg8i, true},
                    TestData{ast::type::ImageFormat::kR32Uint,
                             SpvImageFormat_::SpvImageFormatR32ui},
                    TestData{ast::type::ImageFormat::kR32Sint,
                             SpvImageFormat_::SpvImageFormatR32i},
                    TestData{ast::type::ImageFormat::kR32Float,
                             SpvImageFormat_::SpvImageFormatR32f},
                    TestData{ast::type::ImageFormat::kRg16Uint,
                             SpvImageFormat_::SpvImageFormatRg16ui, true},
                    TestData{ast::type::ImageFormat::kRg16Sint,
                             SpvImageFormat_::SpvImageFormatRg16i, true},
                    TestData{ast::type::ImageFormat::kRg16Float,
                             SpvImageFormat_::SpvImageFormatRg16f, true},
                    TestData{ast::type::ImageFormat::kRgba8Unorm,
                             SpvImageFormat_::SpvImageFormatRgba8},
                    TestData{ast::type::ImageFormat::kRgba8UnormSrgb,
                             SpvImageFormat_::SpvImageFormatUnknown},
                    TestData{ast::type::ImageFormat::kRgba8Snorm,
                             SpvImageFormat_::SpvImageFormatRgba8Snorm},
                    TestData{ast::type::ImageFormat::kRgba8Uint,
                             SpvImageFormat_::SpvImageFormatRgba8ui},
                    TestData{ast::type::ImageFormat::kRgba8Sint,
                             SpvImageFormat_::SpvImageFormatRgba8i},
                    TestData{ast::type::ImageFormat::kBgra8Unorm,
                             SpvImageFormat_::SpvImageFormatUnknown},
                    TestData{ast::type::ImageFormat::kBgra8UnormSrgb,
                             SpvImageFormat_::SpvImageFormatUnknown},
                    TestData{ast::type::ImageFormat::kRgb10A2Unorm,
                             SpvImageFormat_::SpvImageFormatRgb10A2, true},
                    TestData{ast::type::ImageFormat::kRg11B10Float,
                             SpvImageFormat_::SpvImageFormatR11fG11fB10f, true},
                    TestData{ast::type::ImageFormat::kRg32Uint,
                             SpvImageFormat_::SpvImageFormatRg32ui, true},
                    TestData{ast::type::ImageFormat::kRg32Sint,
                             SpvImageFormat_::SpvImageFormatRg32i, true},
                    TestData{ast::type::ImageFormat::kRg32Float,
                             SpvImageFormat_::SpvImageFormatRg32f, true},
                    TestData{ast::type::ImageFormat::kRgba16Uint,
                             SpvImageFormat_::SpvImageFormatRgba16ui},
                    TestData{ast::type::ImageFormat::kRgba16Sint,
                             SpvImageFormat_::SpvImageFormatRgba16i},
                    TestData{ast::type::ImageFormat::kRgba16Float,
                             SpvImageFormat_::SpvImageFormatRgba16f},
                    TestData{ast::type::ImageFormat::kRgba32Uint,
                             SpvImageFormat_::SpvImageFormatRgba32ui},
                    TestData{ast::type::ImageFormat::kRgba32Sint,
                             SpvImageFormat_::SpvImageFormatRgba32i},
                    TestData{ast::type::ImageFormat::kRgba32Float,
                             SpvImageFormat_::SpvImageFormatRgba32f}));

}  // namespace
}  // namespace spirv
}  // namespace writer
}  // namespace tint
