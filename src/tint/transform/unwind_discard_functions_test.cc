// Copyright 2022 The Tint Authors.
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

#include "src/tint/transform/unwind_discard_functions.h"
#include "src/tint/transform/promote_side_effects_to_decl.h"
#include "src/tint/transform/test_helper.h"

namespace tint {
namespace transform {
namespace {

using UnwindDiscardFunctionsTest = TransformTest;

TEST_F(UnwindDiscardFunctionsTest, EmptyModule) {
  auto* src = "";
  auto* expect = src;

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, SingleDiscardFunc) {
  auto* src = R"(
fn f() {
  discard;
}
)";
  auto* expect = R"(
var<private> tint_discard : bool;

fn f() {
  tint_discard = true;
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, MultipleDiscardFuncs) {
  auto* src = R"(
fn f() {
  discard;
}

fn g() {
  discard;
}
)";
  auto* expect = R"(
var<private> tint_discard : bool;

fn f() {
  tint_discard = true;
}

fn g() {
  tint_discard = true;
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, Call_VoidReturn) {
  auto* src = R"(
fn f() {
  discard;
}

fn g() {
  f();
}
)";
  auto* expect = R"(
var<private> tint_discard : bool;

fn f() {
  tint_discard = true;
}

fn g() {
  f();
  if (tint_discard) {
    return;
  }
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, Call_NonVoidReturn) {
  auto* src = R"(
struct S {
  x : i32;
  y : i32;
};

fn f() -> S {
  if (true) {
	discard;
  }
  var s : S;
  return s;
}

fn g() -> S {
  let marker1 = 0;
  f();
  let marker2 = 0;
  return S();
}
)";
  auto* expect = R"(
struct S {
  x : i32;
  y : i32;
}

var<private> tint_discard : bool;

fn f() -> S {
  if (true) {
    tint_discard = true;
  }
  var s : S;
  return s;
}

fn g() -> S {
  let marker1 = 0;
  f();
  if (tint_discard) {
    return S();
  }
  let marker2 = 0;
  return S();
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, If) {
  auto* src = R"(
fn f() -> i32 {
  if (true) {
	discard;
  }
  return 42;
}

fn g() {
  if (f() == 42) {
    let marker1 = 0;
  }
}
)";
  auto* expect = R"(
var<private> tint_discard : bool;

fn f() -> i32 {
  if (true) {
    tint_discard = true;
  }
  return 42;
}

fn g() {
  let tint_symbol = f();
  if (tint_discard) {
    return;
  }
  if ((tint_symbol == 42)) {
    let marker1 = 0;
  }
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, ElseIf) {
  auto* src = R"(
fn f() -> i32 {
  if (true) {
	discard;
  }
  return 42;
}

fn g() {
  if (true) {
    let marker1 = 0;
  } else if (f() == 42) {
    let marker2 = 0;
  } else if (true) {
    let marker3 = 0;
  }
}
)";
  auto* expect = R"(
var<private> tint_discard : bool;

fn f() -> i32 {
  if (true) {
    tint_discard = true;
  }
  return 42;
}

fn g() {
  if (true) {
    let marker1 = 0;
  } else {
    let tint_symbol = f();
    if (tint_discard) {
      return;
    }
    if ((tint_symbol == 42)) {
      let marker2 = 0;
    } else if (true) {
      let marker3 = 0;
    }
  }
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, ForLoop_Init) {
  auto* src = R"(
fn f() -> i32 {
  if (true) {
	discard;
  }
  return 42;
}

fn g() {
  let marker1 = 0;
  for (let i = f(); ; ) {
    let marker2 = 0;
    break;
  }
}
)";
  auto* expect = R"(
var<private> tint_discard : bool;

fn f() -> i32 {
  if (true) {
    tint_discard = true;
  }
  return 42;
}

fn g() {
  let marker1 = 0;
  var tint_symbol = f();
  if (tint_discard) {
    return;
  }
  for(let i = tint_symbol; ; ) {
    let marker2 = 0;
    break;
  }
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, Switch) {
  auto* src = R"(
fn f() -> i32 {
  if (true) {
	discard;
  }
  return 42;
}

fn g() {
  switch (f()) {
    case 0: {
      let marker1 = 0;
    }
    case 1: {
      let marker2 = 0;
    }
    case 42: {
      let marker3 = 0;
    }
  }
}
)";
  auto* expect = R"(test:10:3 error: switch statement must have a default clause
  switch (f()) {
  ^^^^^^
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, Return) {
  auto* src = R"(
struct S {
  x : i32;
  y : i32;
};

fn f() -> S {
  if (true) {
	discard;
  }
  var s : S;
  return s;
}

fn g() -> S {
  let marker1 = 0;
  return f();
}
)";
  auto* expect = R"(
struct S {
  x : i32;
  y : i32;
}

var<private> tint_discard : bool;

fn f() -> S {
  if (true) {
    tint_discard = true;
  }
  var s : S;
  return s;
}

fn g() -> S {
  let marker1 = 0;
  var tint_symbol = f();
  if (tint_discard) {
    return S();
  }
  return tint_symbol;
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

TEST_F(UnwindDiscardFunctionsTest, VariableDecl) {
  auto* src = R"(
fn f() -> i32 {
  if (true) {
	discard;
  }
  return 42;
}

fn g() {
  var a = f();
  let marker1 = 0;
}
)";
  auto* expect = R"(
var<private> tint_discard : bool;

fn f() -> i32 {
  if (true) {
    tint_discard = true;
  }
  return 42;
}

fn g() {
  var a = f();
  if (tint_discard) {
    return;
  }
  let marker1 = 0;
}
)";

  DataMap data;
  auto got = Run<PromoteSideEffectsToDecl, UnwindDiscardFunctions>(src, data);

  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
