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

#include <string>

#include "gtest/gtest.h"

#include "fuzzers/tint_ast_fuzzer/mt_rng.h"
#include "fuzzers/tint_ast_fuzzer/mutations/convert_conditional_to_loop.h"
#include "fuzzers/tint_ast_fuzzer/mutator.h"
#include "fuzzers/tint_ast_fuzzer/probability_context.h"

#include "fuzzers/tint_ast_fuzzer/node_id_map.h"

#include "src/ast/call_statement.h"
#include "src/program_builder.h"
#include "src/reader/wgsl/parser.h"
#include "src/writer/wgsl/generator.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {
namespace {

TEST(ConvertConditionalToLoopTest, Applicable1) {
  std::string content = R"(
    fn main() {
      var a : i32 = 5;
      if (a == 1) {
        a = a + 1;
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto if_statement_id =
      node_id_map.GetId(main_fn_statements[1]->As<ast::IfStatement>());
  ASSERT_NE(if_statement_id, 0);

  // The statement is a variable declaration statement and cannot be wrapped
  // in if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationConvertConditionalToLoop(
          if_statement_id, node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId()),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  var a : i32 = 5;
  for(var i : i32 = 0; ((i < 1) && (a == 1)); i = (i + 1)) {
    a = (a + 1);
  }
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ConvertConditionalToLoopTest, Applicable2) {
  std::string content = R"(
    fn main() {
      var a : i32 = 4;
      var b : u32 = 1u;
      if (a >= 4 && b < 5u) {
        a = a - 1;
        b = b + 1u;
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto if_statement_id =
      node_id_map.GetId(main_fn_statements[2]->As<ast::IfStatement>());
  ASSERT_NE(if_statement_id, 0);

  // The statement is a variable declaration statement and cannot be wrapped
  // in if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationConvertConditionalToLoop(
          if_statement_id, node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId()),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  var a : i32 = 4;
  var b : u32 = 1u;
  for(var i : i32 = 0; ((i < 1) && ((a >= 4) && (b < 5u))); i = (i + 1)) {
    a = (a - 1);
    b = (b + 1u);
  }
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ConvertConditionalToLoopTest, Applicable3) {
  std::string content = R"(
    fn main() {
      if (true) {
        var a = 1;
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto if_statement_id =
      node_id_map.GetId(main_fn_statements[0]->As<ast::IfStatement>());
  ASSERT_NE(if_statement_id, 0);

  // The statement is a variable declaration statement and cannot be wrapped
  // in if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationConvertConditionalToLoop(
          if_statement_id, node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId()),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  for(var i : i32 = 0; ((i < 1) && true); i = (i + 1)) {
    var a = 1;
  }
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ConvertConditionalToLoopTest, Applicable4) {
  std::string content = R"(
    fn main() -> bool {
      var actual : i32 = 0;
      let expected : i32 = 0;
      let v : vec4<i32> = vec4<i32> (1, 0, -1, 0);
      for(var i = 0; i < 4; i = i + 1) {
        actual = actual + v[i];
      }
      var res = false;
      if(actual == expected) {
        res = true;
      }
      return res;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto statement_id =
      node_id_map.GetId(main_fn_statements[5]->As<ast::IfStatement>());
  ASSERT_NE(statement_id, 0);

  // The statement is not a valid if statement and thus cannot be transformed.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationConvertConditionalToLoop(
          statement_id, node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId()),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() -> bool {
  var actual : i32 = 0;
  let expected : i32 = 0;
  let v : vec4<i32> = vec4<i32>(1, 0, -1, 0);
  for(var i = 0; (i < 4); i = (i + 1)) {
    actual = (actual + v[i]);
  }
  var res = false;
  for(var i : i32 = 0; ((i < 1) && (actual == expected)); i = (i + 1)) {
    res = true;
  }
  return res;
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ConvertConditionalToLoopTest, NotApplicable1) {
  std::string content = R"(
    fn main() {
      var b : bool = true;
      if (b) {
        b = false;
      } else {
        b = true;
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto if_statement_id =
      node_id_map.GetId(main_fn_statements[1]->As<ast::IfStatement>());
  ASSERT_NE(if_statement_id, 0);

  // The if statement cannot be wrapped inside of a for loop statement because
  // it has an else statement part.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationConvertConditionalToLoop(
          if_statement_id, node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId()),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(ConvertConditionalToLoopTest, NotApplicable2) {
  std::string content = R"(
    fn main() {
      var result : f32 = 0.0;
      let v : vec4<f32> = vec4<f32> (1.0, 2.0, 3.0, 4.0);
      for(var i = 0; i < 4; i = i + 1) {
        result = result + v[i];
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto statement_id =
      node_id_map.GetId(main_fn_statements[2]->As<ast::Statement>());
  ASSERT_NE(statement_id, 0);

  // The statement is not a valid if statement and thus cannot be transformed.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationConvertConditionalToLoop(
          statement_id, node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId()),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(ConvertConditionalToLoopTest, NotApplicable3) {
  std::string content = R"(
    fn main() {
      var a : u32 = 0u;
      if (a != 0u) {
        a = 0u;
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto statement_id =
      node_id_map.GetId(main_fn_statements[1]->As<ast::Statement>());
  ASSERT_NE(statement_id, 0);

  // One of the id is not fresh.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationConvertConditionalToLoop(
          statement_id, node_id_map.TakeFreshId(), 1, node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId(),
          node_id_map.TakeFreshId(), node_id_map.TakeFreshId()),
      node_id_map, &program, &node_id_map, nullptr));
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
