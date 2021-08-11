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
#include "fuzzers/tint_ast_fuzzer/mutations/change_binary_expression_operator.h"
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

TEST(ChangeExpressionOperatorTest, Matrix_Applicable) {
  std::string content = R"(
    fn main() {
      let m1 = mat2x3<f32>(vec3<f32>(1.,0.,1.), vec3<f32>(0.,1.,0.));
      let m2 = mat2x3<f32>(vec3<f32>(1.,1.,1.), vec3<f32>(2.,2.,2.));
      let matrix_add = m1 + m2;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* matrix_add_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(matrix_add_var, nullptr);

  const auto* matrix_add_expr =
      matrix_add_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(matrix_add_expr, nullptr);

  // Change binary operator for |matrix_add| from add to subtract.
  auto matrix_add_id = node_id_map.GetId(matrix_add_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeBinaryExpressionOperator(
                                     matrix_add_id, ast::BinaryOp::kSubtract),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let m1 = mat2x3<f32>(vec3<f32>(1.,0.,1.), vec3<f32>(0.,1.,0.));
  let m2 = mat2x3<f32>(vec3<f32>(1.,1.,1.), vec3<f32>(2.,2.,2.));
  let matrix_add = (m1 - m2);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
