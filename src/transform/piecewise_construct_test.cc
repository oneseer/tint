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

#include "src/transform/piecewise_construct.h"

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using PiecewiseConstructTest = TransformTest;

TEST_F(PiecewiseConstructTest, Basic) {
  auto* src = R"(
struct S {
  a : f32;
  b : i32;
  c : u32;
};

[[stage(vertex)]]
fn main() -> void {
  var v : S = S(1.0, 2, 3u);
}
)";

  auto* expect = R"(
struct S {
  a : f32;
  b : i32;
  c : u32;
};

[[stage(vertex)]]
fn main() -> void {
  var tint_symbol_1 : S;
  tint_symbol_1.a = 1.0;
  tint_symbol_1.b = 2;
  tint_symbol_1.c = 3u;
  var v : S = tint_symbol_1;
}
)";

  auto got = Run<PiecewiseConstruct>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(PiecewiseConstructTest, Nested) {
  auto* src = R"(
struct S1 {
  a : f32;
  b : i32;
};

struct S2 {
  a : f32;
  b : S1;
  c : i32;
  d : S1;
};

struct S3 {
  a : S1;
  b : S2;
  c : S1;
};

[[stage(vertex)]]
fn main() -> void {
  var v : S3 = S3(S1(1.0, 2), S2(3.0, S1(4.0, 5), 6, S1(7.0, 8)), S1(9.0, 10));
})";

  auto* expect = R"(
struct S1 {
  a : f32;
  b : i32;
};

struct S2 {
  a : f32;
  b : S1;
  c : i32;
  d : S1;
};

struct S3 {
  a : S1;
  b : S2;
  c : S1;
};

[[stage(vertex)]]
fn main() -> void {
  var tint_symbol_1 : S1;
  tint_symbol_1.a = 1.0;
  tint_symbol_1.b = 2;
  var tint_symbol_5 : S1;
  tint_symbol_5.a = 4.0;
  tint_symbol_5.b = 5;
  var tint_symbol_6 : S1;
  tint_symbol_6.a = 7.0;
  tint_symbol_6.b = 8;
  var tint_symbol_7 : S2;
  tint_symbol_7.a = 3.0;
  tint_symbol_7.b = tint_symbol_5;
  tint_symbol_7.c = 6;
  tint_symbol_7.d = tint_symbol_6;
  var tint_symbol_11 : S1;
  tint_symbol_11.a = 9.0;
  tint_symbol_11.b = 10;
  var tint_symbol_12 : S3;
  tint_symbol_12.a = tint_symbol_1;
  tint_symbol_12.b = tint_symbol_7;
  tint_symbol_12.c = tint_symbol_11;
  var v : S3 = tint_symbol_12;
}
)";

  auto got = Run<PiecewiseConstruct>(src);

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
