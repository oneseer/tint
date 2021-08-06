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
#include "fuzzers/tint_ast_fuzzer/mutations/wrap_if_conditional.h"
#include "fuzzers/tint_ast_fuzzer/mutator.h"
#include "fuzzers/tint_ast_fuzzer/probability_context.h"

#include "fuzzers/tint_ast_fuzzer/node_id_map.h"

#include "src/ast/call_statement.h"
#include "src/ast/continue_statement.h"
#include "src/ast/fallthrough_statement.h"
#include "src/program_builder.h"
#include "src/reader/wgsl/parser.h"
#include "src/writer/wgsl/generator.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {
namespace {

TEST(WrapIfConditionalTest, VariableDeclNotApplicable) {
  std::string content = R"(
    fn main() {
      var a: i32;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto statement_id = node_id_map.GetId(
      main_fn_statements[0]->As<ast::VariableDeclStatement>());
  ASSERT_NE(statement_id, 0);

  // The statement is a variable declaration statement and cannot be wrapped
  // in if statement.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), statement_id, true),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(WrapIfConditionalTest, ReturnNotApplicable) {
  std::string content = R"(
    fn main() {
      var a = 1;
      return;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto statement_id =
      node_id_map.GetId(main_fn_statements[1]->As<ast::ReturnStatement>());
  ASSERT_NE(statement_id, 0);

  // The statement is a return statement and cannot be wrapped
  // in if statement.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), statement_id, false),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(WrapIfConditionalTest, CaseNotApplicable) {
  std::string content = R"(
    fn main() -> bool {
      var a : i32 = 1;
      switch (a) {
        case 1 : {return true;}
        case 2 : {return false;}
        default: {return false;}
      }
      return true;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto case_node1 = main_fn_statements[1]
                        ->As<ast::SwitchStatement>()
                        ->body()[0]
                        ->As<ast::CaseStatement>();
  ASSERT_NE(case_node1, nullptr);

  auto case1_id = node_id_map.GetId(case_node1);
  ASSERT_NE(case1_id, 0);
  // The statement is a case statement and cannot be wrapped
  // in if statement.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), case1_id, false),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(WrapIfConditionalTest, FallthroughNotApplicable) {
  std::string content = R"(
    fn main() -> i32 {
      var a : i32 = 1;
      switch (a) {
        case 1 : {
          a = (a + 1);
          fallthrough;
        }
        case 2 : {
          a = 3;
        }
        default: {
          a = 3;
        }
      }
      return a;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto node = main_fn_statements[1]
                  ->As<ast::SwitchStatement>()
                  ->body()[0]
                  ->As<ast::CaseStatement>()
                  ->body()
                  ->statements()[1]
                  ->As<ast::FallthroughStatement>();
  ASSERT_NE(node, nullptr);

  auto node_id = node_id_map.GetId(node);
  ASSERT_NE(node_id, 0);
  // The statement is a fallthrough statement and cannot be wrapped
  // in if statement alone.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), node_id, false),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(WrapIfConditionalTest, BreakNotApplicable) {
  std::string content = R"(
    fn main() {
      var a : i32 = 0;
      loop {
          continuing {
            a = a + 1;
            if (a >= 4) { break; }
          }
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto break_node = main_fn_statements[1]
                        ->As<ast::LoopStatement>()
                        ->continuing()
                        ->statements()[1]
                        ->As<ast::IfStatement>()
                        ->body()
                        ->statements()[0]
                        ->As<ast::BreakStatement>();
  ASSERT_NE(break_node, nullptr);

  auto break_id = node_id_map.GetId(break_node);
  ASSERT_NE(break_id, 0);
  // The statement is a break statement and cannot be wrapped
  // in if statement.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), break_id, false),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(WrapIfConditionalTest, ElseNotApplicable) {
  std::string content = R"(
    fn main() {
      var a : i32 = 0;
      if(a == 0) {
        a = 1;
      } else {
        a = 0;
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto else_node = main_fn_statements[1]
                       ->As<ast::IfStatement>()
                       ->else_statements()[0]
                       ->As<ast::ElseStatement>();
  ASSERT_NE(else_node, nullptr);

  auto else_id = node_id_map.GetId(else_node);
  ASSERT_NE(else_id, 0);
  // The statement is an else statement and cannot be wrapped
  // in if statement.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), else_id, false),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(WrapIfConditionalTest, ContinueNotApplicable) {
  std::string content = R"(
    fn main() {
      var a : i32 = 1;
      for(var i: i32 = 0; i < 4; i = i + 1) {
        if(a == 0) {
          continue;
        }
        a = a + 2;
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto node = main_fn_statements[1]
                  ->As<ast::ForLoopStatement>()
                  ->body()
                  ->statements()[0]
                  ->As<ast::IfStatement>()
                  ->body()
                  ->statements()[0]
                  ->As<ast::ContinueStatement>();

  auto statement_id = node_id_map.GetId(node);
  ASSERT_NE(statement_id, 0);

  // The statement is a continue statement and cannot be wrapped
  // in if statement.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), statement_id, false),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(WrapIfConditionalTest, Applicable1) {
  std::string content = R"(
    fn main() {
      var a : i32 = 0;
      a = 5;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto statement_id =
      node_id_map.GetId(main_fn_statements[1]->As<ast::AssignmentStatement>());
  ASSERT_NE(statement_id, 0);

  // Assignment statement can be wrapped inside another if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), statement_id, true),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;
  std::string expected_shader = R"(fn main() {
  var a : i32 = 0;
  if (true) {
    a = 5;
  }
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(WrapIfConditionalTest, Applicable2) {
  std::string content = R"(
    fn main() {
      var a : i32 = 0;
      if(true) {
        a = 1;
      } else {
        a = 0;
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
      node_id_map.GetId(main_fn_statements[1]->As<ast::IfStatement>());
  ASSERT_NE(statement_id, 0);

  // If statement should be able to be wrapped in if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), statement_id, false),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  const auto& new_main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto new_statement_id = node_id_map.GetId(new_main_fn_statements[1]
                                                ->As<ast::IfStatement>()
                                                ->body()
                                                ->statements()[0]
                                                ->As<ast::IfStatement>());

  // The if statement that are being wrapped in the new shader should have the
  // same id as the original if loop statement.
  ASSERT_EQ(statement_id, new_statement_id);

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  var a : i32 = 0;
  if (false) {
    if (true) {
      a = 1;
    } else {
      a = 0;
    }
  }
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(WrapIfConditionalTest, Applicable3) {
  std::string content = R"(
    fn main() {
      var a : i32 = 1;
      for(var i : i32 = 0; i < 4; i = i + 1) {
        if (a == 0) {
          continue;
        }
        a = (a + 2);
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
      node_id_map.GetId(main_fn_statements[1]->As<ast::ForLoopStatement>());
  ASSERT_NE(statement_id, 0);

  // For loop statement can be wrapped inside another if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), statement_id, true),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  const auto& new_main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto new_statement_id = node_id_map.GetId(new_main_fn_statements[1]
                                                ->As<ast::IfStatement>()
                                                ->body()
                                                ->statements()[0]
                                                ->As<ast::ForLoopStatement>());

  // The for loop statement in the new shader should have the same id as the
  // original for loop statement.
  ASSERT_EQ(statement_id, new_statement_id);

  std::string expected_shader = R"(fn main() {
  var a : i32 = 1;
  if (true) {
    for(var i : i32 = 0; (i < 4); i = (i + 1)) {
      if ((a == 0)) {
        continue;
      }
      a = (a + 2);
    }
  }
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(WrapIfConditionalTest, Applicable4) {
  std::string content = R"(
    fn main() -> bool {
      var a : i32 = 1;
      switch (a) {
        case 1 : {return true;}
        case 2 : {return false;}
        default: {return false;}
      }
      return true;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto statement_id =
      node_id_map.GetId(main_fn_statements[1]->As<ast::SwitchStatement>());
  ASSERT_NE(statement_id, 0);

  // Assignment statement can be wrapped inside another if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), statement_id, true),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;
  std::string expected_shader = R"(fn main() -> bool {
  var a : i32 = 1;
  if (true) {
    switch(a) {
      case 1: {
        return true;
      }
      case 2: {
        return false;
      }
      default: {
        return false;
      }
    }
  }
  return true;
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(WrapIfConditionalTest, Applicable5) {
  std::string content = R"(
    fn main() {
      var a : i32 = 0;
      loop {
          continuing {
            a = a + 1;
            if (a >= 4) { break; }
          }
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
      node_id_map.GetId(main_fn_statements[1]->As<ast::LoopStatement>());
  ASSERT_NE(statement_id, 0);

  // Assignment statement can be wrapped inside another if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(),
                                node_id_map.TakeFreshId(), statement_id, false),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  var a : i32 = 0;
  if (false) {
    loop {

      continuing {
        a = (a + 1);
        if ((a >= 4)) {
          break;
        }
      }
    }
  }
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(WrapIfConditionalTest, BlockApplicable) {
  std::string content = R"(
    fn main() {
      var a = 1;
      if(true) {
        a = 2;
      }
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto statement_id = node_id_map.GetId(main_fn_statements[1]
                                            ->As<ast::IfStatement>()
                                            ->body()
                                            ->As<ast::BlockStatement>());
  ASSERT_NE(statement_id, 0);

  auto wrapper_id = node_id_map.TakeFreshId();
  auto body_id = node_id_map.TakeFreshId();

  // Pure block statement that is a body of statement types like if
  // statement should not be wrapped within an if statement.
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationWrapIfConditional(wrapper_id, node_id_map.TakeFreshId(), body_id,
                                statement_id, false),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  const auto& new_main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  auto outer_block_id = node_id_map.GetId(
      new_main_fn_statements[1]->As<ast::IfStatement>()->body());

  // The outer block statement should be assigned with |wrapper_id|.
  ASSERT_EQ(wrapper_id, outer_block_id);

  auto if_wrapper_id = node_id_map.GetId(new_main_fn_statements[1]
                                             ->As<ast::IfStatement>()
                                             ->body()
                                             ->statements()[0]
                                             ->As<ast::IfStatement>());

  // The inner if statement should be assigned with |body_id|.
  ASSERT_EQ(if_wrapper_id, body_id);

  auto inner_block_id = node_id_map.GetId(new_main_fn_statements[1]
                                              ->As<ast::IfStatement>()
                                              ->body()
                                              ->statements()[0]
                                              ->As<ast::IfStatement>()
                                              ->body());

  // The inner block statement is a clone of the original statement.
  // It should has the same id as id of the original statement.
  ASSERT_EQ(inner_block_id, statement_id);

  std::string expected_shader = R"(fn main() {
  var a = 1;
  if (true) {
    if (false) {
      a = 2;
    }
  }
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
