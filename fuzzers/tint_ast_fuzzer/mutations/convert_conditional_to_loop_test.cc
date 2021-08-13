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
      var a = 1;
      if(true) {
        var b = 1;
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

  //  writer::wgsl::Options options;
  //  auto result = writer::wgsl::Generate(&program, options);
  //  ASSERT_TRUE(result.success) << result.error;
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
