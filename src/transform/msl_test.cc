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

#include "src/transform/msl.h"

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using MslTest = TransformTest;

TEST_F(MslTest, HandleModuleScopeVariables_Basic) {
  auto* src = R"(
var<private> p : f32;
var<workgroup> w : f32;

[[stage(compute)]]
fn main() {
  w = p;
}
)";

  auto* expect = R"(
[[stage(compute)]]
fn main() {
  [[internal(disable_validation__function_var_storage_class)]] var<workgroup> tint_symbol_1 : f32;
  let tint_symbol = &(tint_symbol_1);
  [[internal(disable_validation__function_var_storage_class)]] var<private> tint_symbol_3 : f32;
  let tint_symbol_2 = &(tint_symbol_3);
  *(tint_symbol) = *(tint_symbol_2);
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_FunctionCalls) {
  auto* src = R"(
var<private> p : f32;
var<workgroup> w : f32;

fn no_uses() {
}

fn bar(a : f32, b : f32) {
  p = a;
  w = b;
}

fn foo(a : f32) {
  let b : f32 = 2.0;
  bar(a, b);
  no_uses();
}

[[stage(compute)]]
fn main() {
  foo(1.0);
}
)";

  auto* expect = R"(
fn no_uses() {
}

fn bar(a : f32, b : f32, tint_symbol : ptr<private, f32>, tint_symbol_1 : ptr<workgroup, f32>) {
  *(tint_symbol) = a;
  *(tint_symbol_1) = b;
}

fn foo(a : f32, tint_symbol_2 : ptr<private, f32>, tint_symbol_3 : ptr<workgroup, f32>) {
  let b : f32 = 2.0;
  bar(a, b, tint_symbol_2, tint_symbol_3);
  no_uses();
}

[[stage(compute)]]
fn main() {
  [[internal(disable_validation__function_var_storage_class)]] var<private> tint_symbol_5 : f32;
  let tint_symbol_4 = &(tint_symbol_5);
  [[internal(disable_validation__function_var_storage_class)]] var<workgroup> tint_symbol_7 : f32;
  let tint_symbol_6 = &(tint_symbol_7);
  foo(1.0, tint_symbol_4, tint_symbol_6);
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_Constructors) {
  auto* src = R"(
var<private> a : f32 = 1.0;
var<private> b : f32 = f32();

[[stage(compute)]]
fn main() {
  let x : f32 = a + b;
}
)";

  auto* expect = R"(
[[stage(compute)]]
fn main() {
  [[internal(disable_validation__function_var_storage_class)]] var<private> tint_symbol_1 : f32 = 1.0;
  let tint_symbol = &(tint_symbol_1);
  [[internal(disable_validation__function_var_storage_class)]] var<private> tint_symbol_3 : f32 = f32();
  let tint_symbol_2 = &(tint_symbol_3);
  let x : f32 = (*(tint_symbol) + *(tint_symbol_2));
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_Pointers) {
  auto* src = R"(
var<private> p : f32;
var<workgroup> w : f32;

[[stage(compute)]]
fn main() {
  let p_ptr : ptr<private, f32> = &p;
  let w_ptr : ptr<workgroup, f32> = &w;
  let x : f32 = *p_ptr + *w_ptr;
  *p_ptr = x;
}
)";

  auto* expect = R"(
[[stage(compute)]]
fn main() {
  [[internal(disable_validation__function_var_storage_class)]] var<private> tint_symbol_1 : f32;
  let tint_symbol = &(tint_symbol_1);
  [[internal(disable_validation__function_var_storage_class)]] var<workgroup> tint_symbol_3 : f32;
  let tint_symbol_2 = &(tint_symbol_3);
  let p_ptr : ptr<private, f32> = &(*(tint_symbol));
  let w_ptr : ptr<workgroup, f32> = &(*(tint_symbol_2));
  let x : f32 = (*(p_ptr) + *(w_ptr));
  *(p_ptr) = x;
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_UnusedVariables) {
  auto* src = R"(
var<private> p : f32;
var<workgroup> w : f32;

[[stage(compute)]]
fn main() {
}
)";

  auto* expect = R"(
[[stage(compute)]]
fn main() {
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_OtherVariables) {
  auto* src = R"(
[[block]]
struct S {
};

[[group(0), binding(0)]]
var<uniform> u : S;

[[stage(compute)]]
fn main() {
}
)";

  auto* expect = R"(
[[block]]
struct S {
};

[[group(0), binding(0)]] var<uniform> u : S;

[[stage(compute)]]
fn main() {
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_Handles_Basic) {
  auto* src = R"(
[[group(0), binding(0)]] var t : texture_2d<f32>;
[[group(0), binding(1)]] var s : sampler;

[[stage(compute)]]
fn main() {
  let t_ = t;
  let s_ = s;
}
)";

  auto* expect = R"(
[[stage(compute)]]
fn main([[group(0), binding(0), internal(disable_validation__entry_point_parameter)]] tint_symbol_1 : texture_2d<f32>, [[group(0), binding(1), internal(disable_validation__entry_point_parameter)]] tint_symbol_4 : sampler) {
  [[internal(disable_validation__function_var_storage_class)]] var tint_symbol_2 : texture_2d<f32> = tint_symbol_1;
  let tint_symbol = &(tint_symbol_2);
  [[internal(disable_validation__function_var_storage_class)]] var tint_symbol_5 : sampler = tint_symbol_4;
  let tint_symbol_3 = &(tint_symbol_5);
  let t_ = *(tint_symbol);
  let s_ = *(tint_symbol_3);
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_Handles_FunctionCalls) {
  auto* src = R"(
[[group(0), binding(0)]] var t : texture_2d<f32>;
[[group(0), binding(1)]] var s : sampler;

fn no_uses() {
}

fn bar(a : f32, b : f32) {
  let t_ = t;
  let s_ = s;
}

fn foo(a : f32) {
  let b : f32 = 2.0;
  let t_ = t;
  bar(a, b);
  no_uses();
}

[[stage(compute)]]
fn main() {
  foo(1.0);
}
)";

  auto* expect = R"(
fn no_uses() {
}

fn bar(a : f32, b : f32, tint_symbol : ptr<uniform_constant, texture_2d<f32>>, tint_symbol_1 : ptr<uniform_constant, sampler>) {
  let t_ = *(tint_symbol);
  let s_ = *(tint_symbol_1);
}

fn foo(a : f32, tint_symbol_2 : ptr<uniform_constant, texture_2d<f32>>, tint_symbol_3 : ptr<uniform_constant, sampler>) {
  let b : f32 = 2.0;
  let t_ = *(tint_symbol_2);
  bar(a, b, tint_symbol_2, tint_symbol_3);
  no_uses();
}

[[stage(compute)]]
fn main([[group(0), binding(0), internal(disable_validation__entry_point_parameter)]] tint_symbol_5 : texture_2d<f32>, [[group(0), binding(1), internal(disable_validation__entry_point_parameter)]] tint_symbol_8 : sampler) {
  [[internal(disable_validation__function_var_storage_class)]] var tint_symbol_6 : texture_2d<f32> = tint_symbol_5;
  let tint_symbol_4 = &(tint_symbol_6);
  [[internal(disable_validation__function_var_storage_class)]] var tint_symbol_9 : sampler = tint_symbol_8;
  let tint_symbol_7 = &(tint_symbol_9);
  foo(1.0, tint_symbol_4, tint_symbol_7);
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_Handles_Pointers) {
  auto* src = R"(
[[group(0), binding(0)]] var t : texture_2d<f32>;
[[group(0), binding(1)]] var s : sampler;

[[stage(compute)]]
fn main() {
  let t_ptr = &t;
  let s_ptr = &s;
  let t_ = *t_ptr;
  let s_ = *s_ptr;
}
)";

  auto* expect = R"(
[[stage(compute)]]
fn main([[group(0), binding(0), internal(disable_validation__entry_point_parameter)]] tint_symbol_1 : texture_2d<f32>, [[group(0), binding(1), internal(disable_validation__entry_point_parameter)]] tint_symbol_4 : sampler) {
  [[internal(disable_validation__function_var_storage_class)]] var tint_symbol_2 : texture_2d<f32> = tint_symbol_1;
  let tint_symbol = &(tint_symbol_2);
  [[internal(disable_validation__function_var_storage_class)]] var tint_symbol_5 : sampler = tint_symbol_4;
  let tint_symbol_3 = &(tint_symbol_5);
  let t_ptr = &(*(tint_symbol));
  let s_ptr = &(*(tint_symbol_3));
  let t_ = *(t_ptr);
  let s_ = *(s_ptr);
}
)";

  auto got = Run<Msl>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(MslTest, HandleModuleScopeVariables_EmtpyModule) {
  auto* src = "";

  auto got = Run<Msl>(src);

  EXPECT_EQ(src, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
