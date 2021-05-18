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

#include "src/transform/private_globals_by_param.h"

#include <memory>
#include <utility>
#include <vector>

#include "src/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using PrivateGlobalsByParamTest = TransformTest;

TEST_F(PrivateGlobalsByParamTest, EmptyModule) {
  auto* src = "";
  auto* expect = "";

  auto got = Run<PrivateGlobalsByParam>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(PrivateGlobalsByParamTest, NoFunctions) {
  auto* src = R"(
struct S {
  a : i32;
  b : f32;
  c : u32;
};
)";

  auto* expect = R"(
struct S {
  a : i32;
  b : f32;
  c : u32;
};
)";

  auto got = Run<PrivateGlobalsByParam>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(PrivateGlobalsByParamTest, Basic) {
  auto* src = R"(
var<private> a : i32;
var<private> b : f32;
var<private> c : u32 = 123u;

fn f() {
  a = 1;
  c = u32(b);
}

[[stage(compute)]]
fn main() {
  a = 3;
  f();
  c = 4u;
}
)";

  auto* expect = R"(
struct Globals {
  a : i32;
  b : f32;
  c : u32;
};

fn f(globals : ptr<function, Globals>) {
  (*(globals)).a = 1;
  (*(globals)).c = u32((*(globals)).b);
}

[[stage(compute)]]
fn main() {
  var globals : Globals;
  globals.c = 123u;
  globals.a = 3;
  f(&(globals));
  globals.c = 4u;
}
)";

  auto got = Run<PrivateGlobalsByParam>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(PrivateGlobalsByParamTest, FuncChain) {
  auto* src = R"(
var<private> a : i32;
var<private> b : f32;
var<private> c : u32 = 123u;

fn x(i : i32) {
  a = i;
}

fn y() -> f32 {
  x(a);
  return b;
}

fn z() {
  b = y();
  c = 3u;
}

[[stage(compute)]]
fn main() {
  z();
}
)";

  auto* expect = R"(
struct Globals {
  a : i32;
  b : f32;
  c : u32;
};

fn x(globals : ptr<function, Globals>, i : i32) {
  (*(globals)).a = i;
}

fn y(globals : ptr<function, Globals>) -> f32 {
  x(globals, (*(globals)).a);
  return (*(globals)).b;
}

fn z(globals : ptr<function, Globals>) {
  (*(globals)).b = y(globals);
  (*(globals)).c = 3u;
}

[[stage(compute)]]
fn main() {
  var globals : Globals;
  globals.c = 123u;
  z(&(globals));
}
)";

  auto got = Run<PrivateGlobalsByParam>(src);

  EXPECT_EQ(expect, str(got));
}

TEST_F(PrivateGlobalsByParamTest, DependentTypes) {
  auto* src = R"(
var<private> a : i32;

fn f1() {
  a = 1;
}

type T1 = i32;

struct T2 {
  x : i32;
};

struct T3 { // Not used as a global
  x : i32;
};

var<private> b : T1;

fn f2() {
  b = 2;
}

type T4 = i32; // Not used as a global

fn f3() {
  b = 2;
}

type T5 = T3;
var<private> c : T5;

fn f4() {
  c.x = 4;
}

var<private> d : i32;
)";

  auto* expect = R"(
type T1 = i32;

struct T3 {
  x : i32;
};

type T5 = T3;

struct Globals {
  a : i32;
  b : T1;
  c : T5;
  d : i32;
};

fn f1(globals : ptr<function, Globals>) {
  (*(globals)).a = 1;
}

struct T2 {
  x : i32;
};

fn f2(globals : ptr<function, Globals>) {
  (*(globals)).b = 2;
}

type T4 = i32;

fn f3(globals : ptr<function, Globals>) {
  (*(globals)).b = 2;
}

fn f4(globals : ptr<function, Globals>) {
  (*(globals)).c.x = 4;
}
)";

  auto got = Run<PrivateGlobalsByParam>(src);

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
