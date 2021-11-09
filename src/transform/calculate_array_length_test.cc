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

#include "src/transform/calculate_array_length.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "src/transform/extrinsic_buffer_size_from_uniform.h"
#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using CalculateArrayLengthTest = TransformTest;

TEST_F(CalculateArrayLengthTest, Basic) {
  auto* src = R"(
[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

[[group(0), binding(0)]] var<storage, read> sb : SB;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var len : u32 = arrayLength(&sb.arr);
}
)";

  auto* expect = R"(
[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

[[internal(intrinsic_buffer_size)]]
fn tint_symbol_1([[internal(disable_validation__ignore_constructible_function_parameter)]] buffer : SB, result : ptr<function, u32>)

[[group(0), binding(0)]] var<storage, read> sb : SB;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol : u32 = 0u;
  tint_symbol_1(sb, &(tint_symbol));
  let tint_symbol_2 : u32 = ((tint_symbol - 4u) / 4u);
  var len : u32 = tint_symbol_2;
}
)";

  auto got = Run<CalculateArrayLength>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CalculateArrayLengthTest, InSameBlock) {
  auto* src = R"(
[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

[[group(0), binding(0)]] var<storage, read> sb : SB;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var a : u32 = arrayLength(&sb.arr);
  var b : u32 = arrayLength(&sb.arr);
  var c : u32 = arrayLength(&sb.arr);
}
)";

  auto* expect = R"(
[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

[[internal(intrinsic_buffer_size)]]
fn tint_symbol_1([[internal(disable_validation__ignore_constructible_function_parameter)]] buffer : SB, result : ptr<function, u32>)

[[group(0), binding(0)]] var<storage, read> sb : SB;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol : u32 = 0u;
  tint_symbol_1(sb, &(tint_symbol));
  let tint_symbol_2 : u32 = ((tint_symbol - 4u) / 4u);
  var a : u32 = tint_symbol_2;
  var b : u32 = tint_symbol_2;
  var c : u32 = tint_symbol_2;
}
)";

  auto got = Run<CalculateArrayLength>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CalculateArrayLengthTest, WithStride) {
  auto* src = R"(
[[block]]
struct SB {
  x : i32;
  y : f32;
  arr : [[stride(64)]] array<i32>;
};

[[group(0), binding(0)]] var<storage, read> sb : SB;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var len : u32 = arrayLength(&sb.arr);
}
)";

  auto* expect = R"(
[[block]]
struct SB {
  x : i32;
  y : f32;
  arr : [[stride(64)]] array<i32>;
};

[[internal(intrinsic_buffer_size)]]
fn tint_symbol_1([[internal(disable_validation__ignore_constructible_function_parameter)]] buffer : SB, result : ptr<function, u32>)

[[group(0), binding(0)]] var<storage, read> sb : SB;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol : u32 = 0u;
  tint_symbol_1(sb, &(tint_symbol));
  let tint_symbol_2 : u32 = ((tint_symbol - 8u) / 64u);
  var len : u32 = tint_symbol_2;
}
)";

  auto got = Run<CalculateArrayLength>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CalculateArrayLengthTest, Nested) {
  auto* src = R"(
[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

[[group(0), binding(0)]] var<storage, read> sb : SB;

[[stage(compute), workgroup_size(1)]]
fn main() {
  if (true) {
    var len : u32 = arrayLength(&sb.arr);
  } else {
    if (true) {
      var len : u32 = arrayLength(&sb.arr);
    }
  }
}
)";

  auto* expect = R"(
[[block]]
struct SB {
  x : i32;
  arr : array<i32>;
};

[[internal(intrinsic_buffer_size)]]
fn tint_symbol_1([[internal(disable_validation__ignore_constructible_function_parameter)]] buffer : SB, result : ptr<function, u32>)

[[group(0), binding(0)]] var<storage, read> sb : SB;

[[stage(compute), workgroup_size(1)]]
fn main() {
  if (true) {
    var tint_symbol : u32 = 0u;
    tint_symbol_1(sb, &(tint_symbol));
    let tint_symbol_2 : u32 = ((tint_symbol - 4u) / 4u);
    var len : u32 = tint_symbol_2;
  } else {
    if (true) {
      var tint_symbol_3 : u32 = 0u;
      tint_symbol_1(sb, &(tint_symbol_3));
      let tint_symbol_4 : u32 = ((tint_symbol_3 - 4u) / 4u);
      var len : u32 = tint_symbol_4;
    }
  }
}
)";

  auto got = Run<CalculateArrayLength>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CalculateArrayLengthTest, MultipleStorageBuffers) {
  auto* src = R"(
[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var len1 : u32 = arrayLength(&(sb1.arr1));
  var len2 : u32 = arrayLength(&(sb2.arr2));
  var x : u32 = (len1 + len2);
}
)";

  auto* expect = R"(
[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[internal(intrinsic_buffer_size)]]
fn tint_symbol_1([[internal(disable_validation__ignore_constructible_function_parameter)]] buffer : SB1, result : ptr<function, u32>)

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[internal(intrinsic_buffer_size)]]
fn tint_symbol_4([[internal(disable_validation__ignore_constructible_function_parameter)]] buffer : SB2, result : ptr<function, u32>)

[[group(0), binding(0)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol : u32 = 0u;
  tint_symbol_1(sb1, &(tint_symbol));
  let tint_symbol_2 : u32 = ((tint_symbol - 4u) / 4u);
  var tint_symbol_3 : u32 = 0u;
  tint_symbol_4(sb2, &(tint_symbol_3));
  let tint_symbol_5 : u32 = ((tint_symbol_3 - 16u) / 16u);
  var len1 : u32 = tint_symbol_2;
  var len2 : u32 = tint_symbol_5;
  var x : u32 = (len1 + len2);
}
)";

  auto got = Run<CalculateArrayLength>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(CalculateArrayLengthTest, ExtrinsicBufferSize) {
  auto* src = R"(
[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var len1 : u32 = arrayLength(&(sb1.arr1));
  var len2 : u32 = arrayLength(&(sb2.arr2));
  var x : u32 = (len1 + len2);
}
)";

  auto* expect = R"(
[[block]]
struct tint_symbol {
  extrinsic_buffer_size : array<vec4<u32>, 1u>;
};

[[group(7), binding(2)]] var<uniform> tint_symbol_1 : tint_symbol;

[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[internal(intrinsic_buffer_size)]]
fn tint_symbol_5([[internal(disable_validation__ignore_constructible_function_parameter)]] buffer : SB2, result : ptr<function, u32>)

[[group(0), binding(0), internal(buffer_size_from_uniform)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol_2 : u32 = tint_symbol_1.extrinsic_buffer_size[0u][0u];
  let tint_symbol_3 : u32 = ((tint_symbol_2 - 4u) / 4u);
  var tint_symbol_4 : u32 = 0u;
  tint_symbol_5(sb2, &(tint_symbol_4));
  let tint_symbol_6 : u32 = ((tint_symbol_4 - 16u) / 16u);
  var len1 : u32 = tint_symbol_3;
  var len2 : u32 = tint_symbol_6;
  var x : u32 = (len1 + len2);
}
)";

  ExtrinsicBufferSizeFromUniform::Config config;
  sem::BindingPoint ubo_binding{7, 2};
  config.bindpoint_to_ubo_and_size_index.emplace(
      tint::sem::BindingPoint{0, 0},
      ExtrinsicBufferSizeFromUniform::UBOAndSizeIndex{ubo_binding, 0});
  DataMap inputs;
  inputs.Add<ExtrinsicBufferSizeFromUniform::Config>(std::move(config));

  auto got = Run<ExtrinsicBufferSizeFromUniform, CalculateArrayLength>(
      src, std::move(inputs));

  EXPECT_EQ(expect, str(got));
  EXPECT_EQ(got.data.Get<transform::CalculateArrayLength::Result>()
                ->used_extrinsic_buffer_size_indices.at(ubo_binding),
            std::vector<uint32_t>({0}));
}

TEST_F(CalculateArrayLengthTest, ExtrinsicBufferSizeNonzeroIndex) {
  auto* src = R"(
[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var len1 : u32 = arrayLength(&(sb1.arr1));
  var len2 : u32 = arrayLength(&(sb2.arr2));
  var x : u32 = (len1 + len2);
}
)";

  auto* expect = R"(
[[block]]
struct tint_symbol {
  extrinsic_buffer_size : array<vec4<u32>, 2u>;
};

[[group(7), binding(2)]] var<uniform> tint_symbol_1 : tint_symbol;

[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[internal(intrinsic_buffer_size)]]
fn tint_symbol_5([[internal(disable_validation__ignore_constructible_function_parameter)]] buffer : SB2, result : ptr<function, u32>)

[[group(0), binding(0), internal(buffer_size_from_uniform)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol_2 : u32 = tint_symbol_1.extrinsic_buffer_size[1u][3u];
  let tint_symbol_3 : u32 = ((tint_symbol_2 - 4u) / 4u);
  var tint_symbol_4 : u32 = 0u;
  tint_symbol_5(sb2, &(tint_symbol_4));
  let tint_symbol_6 : u32 = ((tint_symbol_4 - 16u) / 16u);
  var len1 : u32 = tint_symbol_3;
  var len2 : u32 = tint_symbol_6;
  var x : u32 = (len1 + len2);
}
)";

  ExtrinsicBufferSizeFromUniform::Config config;
  sem::BindingPoint ubo_binding{7, 2};
  config.bindpoint_to_ubo_and_size_index.emplace(
      tint::sem::BindingPoint{0, 0},
      ExtrinsicBufferSizeFromUniform::UBOAndSizeIndex{ubo_binding, 7});
  DataMap inputs;
  inputs.Add<ExtrinsicBufferSizeFromUniform::Config>(std::move(config));

  auto got = Run<ExtrinsicBufferSizeFromUniform, CalculateArrayLength>(
      src, std::move(inputs));

  EXPECT_EQ(expect, str(got));
  EXPECT_EQ(got.data.Get<transform::CalculateArrayLength::Result>()
                ->used_extrinsic_buffer_size_indices.at(ubo_binding),
            std::vector<uint32_t>({7}));
}

TEST_F(CalculateArrayLengthTest, ExtrinsicBufferSizeMultipleBindings) {
  auto* src = R"(
[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var len1 : u32 = arrayLength(&(sb1.arr1));
  var len2 : u32 = arrayLength(&(sb2.arr2));
  var x : u32 = (len1 + len2);
}
)";

  auto* expect = R"(
[[block]]
struct tint_symbol {
  extrinsic_buffer_size : array<vec4<u32>, 2u>;
};

[[group(7), binding(2)]] var<uniform> tint_symbol_1 : tint_symbol;

[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0), internal(buffer_size_from_uniform)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1), internal(buffer_size_from_uniform)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol_2 : u32 = tint_symbol_1.extrinsic_buffer_size[0u][2u];
  let tint_symbol_3 : u32 = ((tint_symbol_2 - 4u) / 4u);
  var tint_symbol_4 : u32 = tint_symbol_1.extrinsic_buffer_size[1u][3u];
  let tint_symbol_5 : u32 = ((tint_symbol_4 - 16u) / 16u);
  var len1 : u32 = tint_symbol_3;
  var len2 : u32 = tint_symbol_5;
  var x : u32 = (len1 + len2);
}
)";

  ExtrinsicBufferSizeFromUniform::Config config;
  sem::BindingPoint ubo_binding{7, 2};
  config.bindpoint_to_ubo_and_size_index.emplace(
      tint::sem::BindingPoint{0, 0},
      ExtrinsicBufferSizeFromUniform::UBOAndSizeIndex{ubo_binding, 2});
  config.bindpoint_to_ubo_and_size_index.emplace(
      tint::sem::BindingPoint{0, 1},
      ExtrinsicBufferSizeFromUniform::UBOAndSizeIndex{ubo_binding, 7});
  DataMap inputs;
  inputs.Add<ExtrinsicBufferSizeFromUniform::Config>(std::move(config));

  auto got = Run<ExtrinsicBufferSizeFromUniform, CalculateArrayLength>(
      src, std::move(inputs));

  EXPECT_EQ(expect, str(got));

  auto used_indices = got.data.Get<transform::CalculateArrayLength::Result>()
                          ->used_extrinsic_buffer_size_indices.at(ubo_binding);
  std::sort(used_indices.begin(), used_indices.end());
  EXPECT_EQ(used_indices, std::vector<uint32_t>({2, 7}));
}

TEST_F(CalculateArrayLengthTest, ExtrinsicBufferSizeMultipleUBOs) {
  auto* src = R"(
[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var len1 : u32 = arrayLength(&(sb1.arr1));
  var len2 : u32 = arrayLength(&(sb2.arr2));
  var x : u32 = (len1 + len2);
}
)";

  auto* expect = R"(
[[block]]
struct tint_symbol {
  extrinsic_buffer_size : array<vec4<u32>, 1u>;
};

[[group(7), binding(2)]] var<uniform> tint_symbol_1 : tint_symbol;

[[block]]
struct tint_symbol_4 {
  extrinsic_buffer_size : array<vec4<u32>, 1u>;
};

[[group(4), binding(3)]] var<uniform> tint_symbol_5 : tint_symbol_4;

[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0), internal(buffer_size_from_uniform)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1), internal(buffer_size_from_uniform)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol_2 : u32 = tint_symbol_1.extrinsic_buffer_size[0u][0u];
  let tint_symbol_3 : u32 = ((tint_symbol_2 - 4u) / 4u);
  var tint_symbol_6 : u32 = tint_symbol_5.extrinsic_buffer_size[0u][0u];
  let tint_symbol_7 : u32 = ((tint_symbol_6 - 16u) / 16u);
  var len1 : u32 = tint_symbol_3;
  var len2 : u32 = tint_symbol_7;
  var x : u32 = (len1 + len2);
}
)";

  ExtrinsicBufferSizeFromUniform::Config config;
  sem::BindingPoint ubo_binding0{7, 2};
  config.bindpoint_to_ubo_and_size_index.emplace(
      tint::sem::BindingPoint{0, 0},
      ExtrinsicBufferSizeFromUniform::UBOAndSizeIndex{ubo_binding0, 0});
  sem::BindingPoint ubo_binding1{4, 3};
  config.bindpoint_to_ubo_and_size_index.emplace(
      tint::sem::BindingPoint{0, 1},
      ExtrinsicBufferSizeFromUniform::UBOAndSizeIndex{ubo_binding1, 0});
  DataMap inputs;
  inputs.Add<ExtrinsicBufferSizeFromUniform::Config>(std::move(config));

  auto got = Run<ExtrinsicBufferSizeFromUniform, CalculateArrayLength>(
      src, std::move(inputs));

  EXPECT_EQ(expect, str(got));
  EXPECT_EQ(got.data.Get<transform::CalculateArrayLength::Result>()
                ->used_extrinsic_buffer_size_indices.at(ubo_binding0),
            std::vector<uint32_t>({0}));
  EXPECT_EQ(got.data.Get<transform::CalculateArrayLength::Result>()
                ->used_extrinsic_buffer_size_indices.at(ubo_binding1),
            std::vector<uint32_t>({0}));
}

TEST_F(CalculateArrayLengthTest, ExtrinsicBufferSizeUnusedBinding) {
  auto* src = R"(
[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var len1 : u32 = arrayLength(&(sb1.arr1));
}
)";

  auto* expect = R"(
[[block]]
struct tint_symbol {
  extrinsic_buffer_size : array<vec4<u32>, 1u>;
};

[[group(7), binding(2)]] var<uniform> tint_symbol_1 : tint_symbol;

[[block]]
struct SB1 {
  x : i32;
  arr1 : array<i32>;
};

[[block]]
struct SB2 {
  x : i32;
  arr2 : array<vec4<f32>>;
};

[[group(0), binding(0), internal(buffer_size_from_uniform)]] var<storage, read> sb1 : SB1;

[[group(0), binding(1), internal(buffer_size_from_uniform)]] var<storage, read> sb2 : SB2;

[[stage(compute), workgroup_size(1)]]
fn main() {
  var tint_symbol_2 : u32 = tint_symbol_1.extrinsic_buffer_size[0u][2u];
  let tint_symbol_3 : u32 = ((tint_symbol_2 - 4u) / 4u);
  var len1 : u32 = tint_symbol_3;
}
)";

  ExtrinsicBufferSizeFromUniform::Config config;
  sem::BindingPoint ubo_binding{7, 2};
  config.bindpoint_to_ubo_and_size_index.emplace(
      tint::sem::BindingPoint{0, 0},
      ExtrinsicBufferSizeFromUniform::UBOAndSizeIndex{ubo_binding, 2});
  config.bindpoint_to_ubo_and_size_index.emplace(
      tint::sem::BindingPoint{0, 1},
      ExtrinsicBufferSizeFromUniform::UBOAndSizeIndex{ubo_binding, 7});
  DataMap inputs;
  inputs.Add<ExtrinsicBufferSizeFromUniform::Config>(std::move(config));

  auto got = Run<ExtrinsicBufferSizeFromUniform, CalculateArrayLength>(
      src, std::move(inputs));

  EXPECT_EQ(expect, str(got));
  EXPECT_EQ(got.data.Get<transform::CalculateArrayLength::Result>()
                ->used_extrinsic_buffer_size_indices.at(ubo_binding),
            std::vector<uint32_t>({2}));
}

}  // namespace
}  // namespace transform
}  // namespace tint
