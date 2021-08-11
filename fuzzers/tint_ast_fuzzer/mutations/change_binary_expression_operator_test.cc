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
      var m1 = mat2x3<f32>(vec3<f32>(1.,0.,1.), vec3<f32>(0.,1.,0.));
      var m2 = mat2x3<f32>(vec3<f32>(1.,1.,1.), vec3<f32>(2.,2.,2.));
      var matrix_add = m1 + m2;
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
  var m1 = mat2x3<f32>(vec3<f32>(1.0, 0.0, 1.0), vec3<f32>(0.0, 1.0, 0.0));
  var m2 = mat2x3<f32>(vec3<f32>(1.0, 1.0, 1.0), vec3<f32>(2.0, 2.0, 2.0));
  var matrix_add = (m1 - m2);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Matrix_Applicable2) {
  std::string content = R"(
    fn main() {
      let m1 = mat2x2<f32>(vec2<f32>(1.,0.), vec2<f32>(0.,1.));
      let m2 = mat2x2<f32>(vec2<f32>(1.,1.), vec2<f32>(2.,2.));
      let matrix_mul = m1 * m2;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* matrix_mul_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(matrix_mul_var, nullptr);

  const auto* matrix_mul_expr =
      matrix_mul_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(matrix_mul_expr, nullptr);

  // The matrix have the same row and column dimensions, so the operator
  // can be changed to addition.
  auto matrix_mul_id = node_id_map.GetId(matrix_mul_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeBinaryExpressionOperator(
                                     matrix_mul_id, ast::BinaryOp::kAdd),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let m1 = mat2x2<f32>(vec2<f32>(1.0, 0.0), vec2<f32>(0.0, 1.0));
  let m2 = mat2x2<f32>(vec2<f32>(1.0, 1.0), vec2<f32>(2.0, 2.0));
  let matrix_mul = (m1 + m2);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Matrix_Applicable3) {
  std::string content = R"(
    fn main() {
      let m1 = mat2x2<f32>(vec2<f32>(1.,0.), vec2<f32>(0.,1.));
      let m2 = mat2x2<f32>(vec2<f32>(1.,1.), vec2<f32>(2.,2.));
      let matrix_mul = m1 - m2;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* matrix_mul_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(matrix_mul_var, nullptr);

  const auto* matrix_mul_expr =
      matrix_mul_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(matrix_mul_expr, nullptr);

  // The matrix have the same row and column dimensions, so the operator
  // can be changed to multiplication.
  auto matrix_mul_id = node_id_map.GetId(matrix_mul_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeBinaryExpressionOperator(
                                     matrix_mul_id, ast::BinaryOp::kMultiply),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let m1 = mat2x2<f32>(vec2<f32>(1.0, 0.0), vec2<f32>(0.0, 1.0));
  let m2 = mat2x2<f32>(vec2<f32>(1.0, 1.0), vec2<f32>(2.0, 2.0));
  let matrix_mul = (m1 * m2);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Mixed_Expression_Applicable1) {
  std::string content = R"(
    fn main() {
      let i1 : i32 = 4;
      let vec1 : vec3<i32> = vec3<i32>(2, 3, 0);

      let e1 = i1 + vec1;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* scalar_vec_addition_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(scalar_vec_addition_var, nullptr);

  const auto* scalar_vec_addition_expr =
      scalar_vec_addition_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(scalar_vec_addition_expr, nullptr);

  auto scalar_vec_addition_id = node_id_map.GetId(scalar_vec_addition_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeBinaryExpressionOperator(
                             scalar_vec_addition_id, ast::BinaryOp::kModulo),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let i1 : i32 = 4;
  let vec1 : vec3<i32> = vec3<i32>(2, 3, 0);
  let e1 = (i1 % vec1);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Mixed_Expression_Applicable2) {
  std::string content = R"(
    fn main() {
      var i1 : i32 = 4;
      var vec1 : vec3<i32> = vec3<i32>(2, 3, 0);
      var e2 = vec1 * i1;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* vec_scalar_multiplication_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(vec_scalar_multiplication_var, nullptr);

  const auto* vec_scalar_multiplication_expr =
      vec_scalar_multiplication_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(vec_scalar_multiplication_expr, nullptr);

  // Change binary operator for |e2| from multiply to subtract.
  auto vec_scalar_multiplication_id =
      node_id_map.GetId(vec_scalar_multiplication_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(vec_scalar_multiplication_id,
                                             ast::BinaryOp::kSubtract),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  var i1 : i32 = 4;
  var vec1 : vec3<i32> = vec3<i32>(2, 3, 0);
  var e2 = (vec1 - i1);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Comparison_Applicable) {
  std::string content = R"(
    fn main() {
      let uint1 : u32 = 2u;
      let uint2 : u32 = 3u;
      let uint_ne = uint1 != uint2;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* uint_ne_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(uint_ne_var, nullptr);

  const auto* uint_ne_expr =
      uint_ne_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(uint_ne_expr, nullptr);

  auto uint_ne_id = node_id_map.GetId(uint_ne_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeBinaryExpressionOperator(
                                     uint_ne_id, ast::BinaryOp::kLessThan),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let uint1 : u32 = 2u;
  let uint2 : u32 = 3u;
  let uint_ne = (uint1 < uint2);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Comparison_Applicable2) {
  std::string content = R"(
    fn main() {
      let float1 : f32 = 1.100000024;
      let float2 : f32 = 1.100000024;

      let float_equal = float1 == float2;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* float_eq_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(float_eq_var, nullptr);

  const auto* float_eq_expr =
      float_eq_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(float_eq_expr, nullptr);

  auto float_eq_id = node_id_map.GetId(float_eq_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeBinaryExpressionOperator(
                             float_eq_id, ast::BinaryOp::kGreaterThanEqual),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let float1 : f32 = 1.100000024;
  let float2 : f32 = 1.100000024;
  let float_equal = (float1 >= float2);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Logical_Applicable1) {
  std::string content = R"(
    fn main() {
      let fvec_eq : vec4<bool> = vec4<f32>(2.0, 4.0, 6.0, 8.0) == vec4<f32>(1.0, 2.0, 3.0, 4.0);
      let fvec_ne : vec4<bool> = vec4<f32>(2.0, 4.0, 6.0, 8.0) != vec4<f32>(1.0, 2.0, 3.0, 4.0);
      let bool_logical_and = fvec_eq | fvec_ne;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* bool_logical_and_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(bool_logical_and_var, nullptr);

  const auto* bool_logical_and_expr =
      bool_logical_and_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(bool_logical_and_expr, nullptr);

  auto bool_logical_and_id = node_id_map.GetId(bool_logical_and_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeBinaryExpressionOperator(
                                     bool_logical_and_id, ast::BinaryOp::kAnd),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let fvec_eq : vec4<bool> = (vec4<f32>(2.0, 4.0, 6.0, 8.0) == vec4<f32>(1.0, 2.0, 3.0, 4.0));
  let fvec_ne : vec4<bool> = (vec4<f32>(2.0, 4.0, 6.0, 8.0) != vec4<f32>(1.0, 2.0, 3.0, 4.0));
  let bool_logical_and = (fvec_eq & fvec_ne);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Logical_Applicable2) {
  std::string content = R"(
    fn main() {
      let uint1 : u32 = 2u;
      let uint2 : u32 = 3u;
      var uint_smaller = (uint1 < uint2);
      var uint_greater = (uint1 > uint2);
      var bool_or = (uint_smaller || uint_greater);
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* bool_or_var =
      main_fn_statements[4]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(bool_or_var, nullptr);

  const auto* bool_or_expr =
      bool_or_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(bool_or_var, nullptr);

  auto bool_or_id = node_id_map.GetId(bool_or_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(bool_or_id, ast::BinaryOp::kOr),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let uint1 : u32 = 2u;
  let uint2 : u32 = 3u;
  var uint_smaller = (uint1 < uint2);
  var uint_greater = (uint1 > uint2);
  var bool_or = (uint_smaller | uint_greater);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Bitshift_Applicable1) {
  std::string content = R"(
    fn main() {
      let uint_add = 1u + 5u;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* uint_add_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(uint_add_var, nullptr);

  const auto* uint_add_expr =
      uint_add_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(uint_add_expr, nullptr);

  auto uint_add_id = node_id_map.GetId(uint_add_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeBinaryExpressionOperator(
                                     uint_add_id, ast::BinaryOp::kShiftLeft),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let uint_add = (1u << 5u);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Bitshift_Applicable2) {
  std::string content = R"(
    fn main() {
      var uvec2 = (vec2<u32>(1u, 2u) + vec2<u32>(1u, 1u));
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* uvec2_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(uvec2_var, nullptr);

  const auto* uvec2_expr =
      uvec2_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(uvec2_expr, nullptr);

  auto uvec2_id = node_id_map.GetId(uvec2_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeBinaryExpressionOperator(
                                     uvec2_id, ast::BinaryOp::kShiftRight),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  var uvec2 = (vec2<u32>(1u, 2u) >> vec2<u32>(1u, 1u));
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Bitshift_Applicable3) {
  std::string content = R"(
    fn main() {
      let uint_shift = 1u << 5u;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* uint_shift_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(uint_shift_var, nullptr);

  const auto* uint_shift_expr =
      uint_shift_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(uint_shift_expr, nullptr);

  auto uint_shift_id = node_id_map.GetId(uint_shift_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeBinaryExpressionOperator(
                                     uint_shift_id, ast::BinaryOp::kShiftRight),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let uint_shift = (1u >> 5u);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Bitwise_Applicable1) {
  std::string content = R"(
    fn main() {
      var a = 3 & 3;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kXor),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  var a = (3 ^ 3);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Bitwise_Applicable2) {
  std::string content = R"(
    fn main() {
      var a = 3 % 3;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kAnd),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  var a = (3 & 3);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Arithmetic_Applicable1) {
  std::string content = R"(
    fn main() {
      let a = 5 + 6;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kSubtract),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let a = (5 - 6);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Arithmetic_Applicable2) {
  std::string content = R"(
    fn main() {
      let a = 5u - 2u;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kMultiply),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let a = (5u * 2u);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Arithmetic_Applicable3) {
  std::string content = R"(
    fn main() {
      let a = (1.0 != 2.0);
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kDivide),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let a = (1.0 / 2.0);
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Arithmetic_Applicable4) {
  std::string content = R"(
    fn main() {
      let a = (vec2<f32>(1.0, 2.0) + vec2<f32>(2.0, 2.0));
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kModulo),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(fn main() {
  let a = (vec2<f32>(1.0, 2.0) % vec2<f32>(2.0, 2.0));
}
)";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, NotApplicable1) {
  std::string content = R"(
    fn main() {
      let m1 = mat2x3<f32>(vec3<f32>(1.,0.,1.), vec3<f32>(0.,1.,0.));
      let m2 = mat3x2<f32>(vec2<f32>(1.,1.), vec2<f32>(2.,2.), vec2<f32>(2.,2.));
      let matrix_add = m1 * m2;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);

  // No more operators can be changed for matrix multiplication.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kAdd),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(ChangeExpressionOperatorTest, NotApplicable2) {
  std::string content = R"(
    fn main() {
      let a : f32 = 1.5 + 2.0;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);

  // Bitshifting cannot be performed on float types.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kShiftRight),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(ChangeExpressionOperatorTest, NotApplicable3) {
  std::string content = R"(
    fn main() {
      let a = (vec3<i32>(5, 6, 7) - 1);
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);

  // Mixed type expressions are not comparable.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kEqual),
      node_id_map, &program, &node_id_map, nullptr));
}

TEST(ChangeExpressionOperatorTest, NotApplicable4) {
  std::string content = R"(
    fn main() {
      let a = (true != false);
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* a_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(a_var, nullptr);

  const auto* a_expr = a_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(a_expr, nullptr);

  auto a_id = node_id_map.GetId(a_expr);

  // Cannot perform arithmetic operations on booleans.
  ASSERT_FALSE(MaybeApplyMutation(
      program,
      MutationChangeBinaryExpressionOperator(a_id, ast::BinaryOp::kAdd),
      node_id_map, &program, &node_id_map, nullptr));
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
