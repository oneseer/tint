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
#include "fuzzers/tint_ast_fuzzer/mutations/change_unary_expression_operator.h"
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

TEST(ChangeUnaryExpressionOperatorTest, Operator_Not_Applicable) {
  std::string content = R"(
    fn main() {
      let a : f32 = 1.1f;
      let b = vec2<i32>(1, -1);
      let c : u32 = 0;
      let d : vec3<bool> (false, false, true);

      let neg_a = -a;
      let not_b = ~b;
      let not_c = ~c;
      let neg_d = !d;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  // Get variable from statements.
  const auto* neg_a_var =
      main_fn_statements[4]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(neg_a_var, nullptr);

  const auto* not_b_var =
      main_fn_statements[5]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(not_b_var, nullptr);

  const auto* not_c_var =
      main_fn_statements[6]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(not_c_var, nullptr);

  const auto* neg_d_var =
      main_fn_statements[7]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(neg_d_var, nullptr);

  // Get the expression from variable declaration.
  const auto* neg_a_expr =
      neg_a_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(neg_a_expr, nullptr);

  const auto* not_b_expr =
      not_b_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(not_b_expr, nullptr);

  const auto* not_c_expr =
      not_c_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(not_c_expr, nullptr);

  const auto* neg_d_expr =
      neg_d_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(neg_d_expr, nullptr);

  // Assert mutation to be applicable and apply mutation.
  auto neg_a_id = node_id_map.GetId(neg_a_expr);
  // Only negation is allowed for float type.
  ASSERT_FALSE(MaybeApplyMutation(program,
                                  MutationChangeUnaryExpressionOperator(
                                      neg_a_id, ast::UnaryOp::kComplement),
                                  node_id_map, &program, &node_id_map,
                                  nullptr));
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(neg_a_id, ast::UnaryOp::kNot),
      node_id_map, &program, &node_id_map, nullptr));

  auto not_b_id = node_id_map.GetId(not_b_expr);
  // Only complement and negation is allowed for signed integer type.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(not_b_id, ast::UnaryOp::kNot),
      node_id_map, &program, &node_id_map, nullptr));

  auto not_c_id = node_id_map.GetId(not_c_expr);
  // Only complement is allowed for unsigned integer.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(not_c_id, ast::UnaryOp::kNot),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(not_c_id, ast::UnaryOp::kNegation),
      node_id_map, &program, &node_id_map, nullptr));

  auto neg_d_id = node_id_map.GetId(neg_d_expr);
  // Only logical negation (not) is allowed for bool type.
  ASSERT_FALSE(MaybeApplyMutation(program,
                                  MutationChangeUnaryExpressionOperator(
                                      neg_d_id, ast::UnaryOp::kComplement),
                                  node_id_map, &program, &node_id_map,
                                  nullptr));
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(neg_d_id, ast::UnaryOp::kNegation),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(ChangeUnaryExpressionOperatorTest, Bool_Types_Applicable) {
  std::string content = R"(
    fn main() {
      let a = true;
      let b = vec2<bool>(true, false);
      let neg_a = !a;
      let neg_b = !b;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  // Get variable from statements.
  const auto* neg_a_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(neg_a_var, nullptr);

  const auto* neg_b_var =
      main_fn_statements[3]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(neg_b_var, nullptr);

  // Get the expression from variable declaration.
  const auto* neg_a_expr =
      neg_a_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(neg_a_expr, nullptr);

  const auto* neg_b_expr =
      neg_b_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(neg_b_expr, nullptr);

  // Assert mutation to be applicable and apply mutation.
  auto neg_a_id = node_id_map.GetId(neg_a_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(neg_a_id, ast::UnaryOp::kNot),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  auto neg_b_id = node_id_map.GetId(neg_b_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(neg_b_id, ast::UnaryOp::kNot),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(
        fn main() {
          let a = true;
          let b = vec2<bool>(true, false);
          let neg_a = !(!a);
          let neg_b = !(!b);
        }
  )";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeUnaryExpressionOperatorTest, Signed_Integer_Types_Applicable) {
  std::string content = R"(
    fn main() {
      let a : i32 = 5;
      let b : vec3<i32> = vec3<i32>(1, -1, 0);
      let not_a = ~a;
      let not_b = ~b;
      let neg_a = -a;
      let neg_b = -b;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  // Get variable from statements.
  const auto* not_a_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(not_a_var, nullptr);

  const auto* not_b_var =
      main_fn_statements[3]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(not_b_var, nullptr);

  const auto* neg_a_var =
      main_fn_statements[4]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(neg_a_var, nullptr);

  const auto* neg_b_var =
      main_fn_statements[5]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(neg_b_var, nullptr);

  // Get the expression from variable declaration.
  const auto* not_a_expr =
      not_a_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(not_a_expr, nullptr);

  const auto* not_b_expr =
      not_b_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(not_b_expr, nullptr);

  const auto* neg_a_expr =
      neg_a_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(neg_a_expr, nullptr);

  const auto* neg_b_expr =
      neg_b_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(neg_b_expr, nullptr);

  // Assert mutation to be applicable and apply mutation.
  auto not_a_id = node_id_map.GetId(not_a_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeUnaryExpressionOperator(
                                     not_a_id, ast::UnaryOp::kComplement),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  auto not_b_id = node_id_map.GetId(not_b_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeUnaryExpressionOperator(
                                     not_b_id, ast::UnaryOp::kComplement),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  auto neg_a_id = node_id_map.GetId(neg_a_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeUnaryExpressionOperator(
                                     neg_a_id, ast::UnaryOp::kComplement),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  auto neg_b_id = node_id_map.GetId(neg_b_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(neg_b_id, ast::UnaryOp::kNegation),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(
      fn main() {
        let a : i32 = 5;
        let b : vec3<i32> = vec3<i32>(1, -1, 0);
        let not_a = ~(~a);
        let not_b = -b;
        let neg_a = -(-a);
        let neg_b = ~b;
      }
  )";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeUnaryExpressionOperatorTest, Unsigned_Integer_Applicable) {
  std::string content = R"(
    fn main() {
      let a : u32 = 0;
      let b : vec4<u32> = vec4<u32>(1, 2, 3, 4);
      let not_a = ~a;
      let not_b = ~b;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  // Get variable from statements.
  const auto* not_a_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(not_a_var, nullptr);

  const auto* not_b_var =
      main_fn_statements[3]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(not_b_var, nullptr);

  // Get the expression from variable declaration.
  const auto* not_a_expr =
      not_a_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(not_a_expr, nullptr);

  const auto* not_b_expr =
      not_b_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(not_b_expr, nullptr);

  // Assert mutation to be applicable and apply mutation.
  auto not_a_id = node_id_map.GetId(not_a_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeUnaryExpressionOperator(
                                     not_a_id, ast::UnaryOp::kComplement),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  auto not_b_id = node_id_map.GetId(not_b_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeUnaryExpressionOperator(
                                     not_b_id, ast::UnaryOp::kComplement),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(
        fn main() {
          let a : u32 = 0;
          let b : vec4<u32> = vec4<u32>(1, 2, 3, 4);
          let not_a = ~(~a);
          let not_b = ~(~b);
        }
  )";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeUnaryExpressionOperatorTest, Float_Types_Applicable) {
  std::string content = R"(
    fn main() {
      let a : f32 = 1.1f;
      let b = vec2<f32>(-1.1f, 9.0f);
      let neg_a = -a;
      let neg_b = -b;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  // Get variable from statements.
  const auto* neg_a_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(neg_a_var, nullptr);

  const auto* neg_b_var =
      main_fn_statements[3]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(neg_b_var, nullptr);

  // Get the expression from variable declaration.
  const auto* neg_a_expr =
      neg_a_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(neg_a_expr, nullptr);

  const auto* neg_b_expr =
      neg_b_var->constructor()->As<ast::UnaryOpExpression>();
  ASSERT_NE(neg_b_expr, nullptr);

  // Assert mutation to be applicable and apply mutation.
  auto neg_a_id = node_id_map.GetId(neg_a_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(neg_a_id, ast::UnaryOp::kNegation),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  auto neg_b_id = node_id_map.GetId(neg_b_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeUnaryExpressionOperator(neg_b_id, ast::UnaryOp::kNegation),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(
        fn main() {
          let a = true;
          let b = vec2<bool>(true, false);
          let neg_a = -(-a);
          let neg_b = -(-b);
        }
  )";
  ASSERT_EQ(expected_shader, result.wgsl);
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
