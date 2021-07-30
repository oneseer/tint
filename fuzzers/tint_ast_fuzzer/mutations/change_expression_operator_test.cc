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
#include "fuzzers/tint_ast_fuzzer/mutations/change_expression_operator.h"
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

TEST(ChangeExpressionOperatorTest, Arithmetic_Applicable) {
  std::string content = R"(
    fn main() {
      let int_add : i32 = 2 + 1;
      let int_sub : i32 = 5 - 3;
      let uint_mul : u32 = 1 * 2;
      let float_div : f32 = 4.0 / 1.0;

      let ivec_mul : vec2<i32> = vec2<i32>(3, 4) * vec2<i32>(1,2);
      let uvec_add : vec3<u32> = vec3<u32>(3, 4, 6) + vec3<u32>(1, 2, 3);
      let uvec_sub : vec3<u32> = vec3<u32>(3, 4, 6) - vec3<u32>(1, 2, 3);
      let fvec_add : vec4<f32> = vec4<f32>(2.0, 4.0, 6.0, 8.0) + vec4<f32>(1.0, 2.0, 3.0, 4.0);
      let fvec_mul : vec4<f32> = vec4<f32>(2.0, 4.0, 6.0, 8.0) * vec4<f32>(1.0, 2.0, 3.0, 4.0);
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* int_add_var =
      main_fn_statements[0]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(int_add_var, nullptr);

  const auto* int_sub_var =
      main_fn_statements[1]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(int_sub_var, nullptr);

  const auto* uint_mul_var =
      main_fn_statements[2]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(uint_mul_var, nullptr);

  const auto* float_div_var =
      main_fn_statements[3]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(float_div_var, nullptr);

  // Get variable declaration statements for vector type binary expressions.
  const auto* vec_int_mul_var =
      main_fn_statements[4]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(vec_int_mul_var, nullptr);

  const auto* vec_uint_add_var =
      main_fn_statements[5]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(vec_uint_add_var, nullptr);

  const auto* vec_uint_sub_var =
      main_fn_statements[6]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(vec_uint_sub_var, nullptr);

  const auto* vec_float_add_var =
      main_fn_statements[7]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(vec_float_add_var, nullptr);

  const auto* vec_float_mul_var =
      main_fn_statements[8]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(vec_float_mul_var, nullptr);

  // Get the binary expression from statement.
  const auto* int_add_expr =
      int_add_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(int_add_expr, nullptr);

  const auto* int_sub_expr =
      int_sub_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(int_sub_expr, nullptr);

  const auto* uint_mul_expr =
      uint_mul_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(uint_mul_expr, nullptr);

  const auto* float_div_expr =
      float_div_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(float_div_expr, nullptr);

  const auto* vec_int_mul_expr =
      vec_int_mul_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(vec_int_mul_expr, nullptr);

  const auto* vec_uint_add_expr =
      vec_uint_add_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(vec_uint_add_expr, nullptr);

  const auto* vec_uint_sub_expr =
      vec_uint_sub_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(vec_uint_sub_expr, nullptr);

  const auto* vec_float_add_expr =
      vec_float_add_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(vec_float_add_expr, nullptr);

  const auto* vec_float_mul_expr =
      vec_float_mul_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(vec_float_mul_expr, nullptr);

  // Change binary operator for signed integer from add to subtract.
  auto int_add_expr_id = node_id_map.GetId(int_add_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeExpressionOperator(
                                     int_add_expr_id, ast::BinaryOp::kSubtract),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for signed integer from subtract to multiply.
  auto int_sub_expr_id = node_id_map.GetId(int_sub_expr);
  ASSERT_TRUE(MaybeApplyMutation(program,
                                 MutationChangeExpressionOperator(
                                     int_sub_expr_id, ast::BinaryOp::kMultiply),
                                 node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for unsigned integer from multiply to add.
  auto uint_mul_expr_id = node_id_map.GetId(uint_mul_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeExpressionOperator(uint_mul_expr_id, ast::BinaryOp::kAdd),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for float from divide to multiply.
  auto float_div_expr_id = node_id_map.GetId(float_div_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             float_div_expr_id, ast::BinaryOp::kMultiply),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for vector of signed integers from multiply to
  // divide.
  auto vec_int_mul_expr_id = node_id_map.GetId(vec_int_mul_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             vec_int_mul_expr_id, ast::BinaryOp::kDivide),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for vector of unsigned integers from add to modulo.
  auto vec_uint_add_expr_id = node_id_map.GetId(vec_uint_add_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             vec_uint_add_expr_id, ast::BinaryOp::kModulo),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for vector of signed integers from sub to multiply.
  auto vec_uint_sub_expr_id = node_id_map.GetId(vec_uint_sub_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             vec_uint_sub_expr_id, ast::BinaryOp::kMultiply),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for vector of floats from add to subtract.
  auto vec_float_add_expr_id = node_id_map.GetId(vec_float_add_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             vec_float_add_expr_id, ast::BinaryOp::kSubtract),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for vector of floats from multiply to Modulo.
  auto vec_float_mul_expr_id = node_id_map.GetId(vec_float_mul_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             vec_float_mul_expr_id, ast::BinaryOp::kModulo),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(
      fn main() {
        let int_add : i32 = 2 - 1;
        let int_sub : i32 = 5 * 3;
        let uint_mul : u32 = 1 + 2;
        let float_div : f32 = 4.0 * 1.0;

        let ivec_mul : vec2<i32> = vec2<i32>(3, 4) / vec2<i32>(1,2);
        let uvec_add : vec3<u32> = vec3<u32>(3, 4, 6) % vec3<u32>(1, 2, 3);
        let uvec_sub : vec3<u32> = vec3<u32>(3, 4, 6) * vec3<u32>(1, 2, 3);
        let fvec_add : vec4<f32> = vec4<f32>(2.0, 4.0, 6.0, 8.0) - vec4<f32>(1.0, 2.0, 3.0, 4.0);
        let fvec_mul : vec4<f32> = vec4<f32>(2.0, 4.0, 6.0, 8.0) % vec4<f32>(1.0, 2.0, 3.0, 4.0);
      }
    )";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Comparison_And_Bitwise_Applicable) {
  std::string content = R"(
    fn main() {
      let uint1 : u32 = 2;
      let uint2 : u32 = 3;
      let float1 : f32 = 1.1;
      let float2 : f32 = 1.1;

      let int_add = 1 + 5;
      let fvec_greater_or_equal : vec4<f32> = vec4<f32>(2.0, 4.0, 6.0, 8.0) >= vec4<f32>(1.0, 2.0, 3.0, 4.0);
      let fvec_smaller_or_equal : vec4<f32> = vec4<f32>(2.0, 4.0, 6.0, 8.0) <= vec4<f32>(1.0, 2.0, 3.0, 4.0);
      let uint_ne = uint1 != uint2;
      let uint_smaller = uint1 < uint2;
      let uint_greater = uint1 > uint2;
      let float_equal = float1 == float2;

      let bool_or = uint_smaller || uint_greater;
      let bool_logical_and = fvec_greater_or_equal & fvec_smaller_or_equal;
    }
  )";
  Source::File file("test.wgsl", content);
  auto program = reader::wgsl::Parse(&file);
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  NodeIdMap node_id_map(program);

  const auto& main_fn_statements =
      program.AST().Functions()[0]->body()->statements();

  const auto* int_add_var =
      main_fn_statements[4]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(int_add_var, nullptr);

  const auto* uint_ne_var =
      main_fn_statements[7]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(uint_ne_var, nullptr);

  const auto* float_eq_var =
      main_fn_statements[10]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(float_eq_var, nullptr);

  const auto* bool_or_var =
      main_fn_statements[11]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(bool_or_var, nullptr);

  const auto* bool_logical_and_var =
      main_fn_statements[12]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(bool_logical_and_var, nullptr);

  const auto* int_add_expr =
      int_add_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(int_add_expr, nullptr);

  const auto* uint_ne_expr =
      uint_ne_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(uint_ne_expr, nullptr);

  const auto* float_eq_expr =
      float_eq_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(float_eq_expr, nullptr);

  const auto* bool_or_expr =
      bool_or_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(bool_or_var, nullptr);

  const auto* bool_logical_and_expr =
      bool_logical_and_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(bool_logical_and_expr, nullptr);

  // Change binary operator for |bool_logical_and| from logical and to not
  // equal.
  auto bool_logical_and_id = node_id_map.GetId(bool_logical_and_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             bool_logical_and_id, ast::BinaryOp::kNotEqual),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for |bool_or| from or to logical or.
  auto bool_or_id = node_id_map.GetId(bool_or_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeExpressionOperator(bool_or_id, ast::BinaryOp::kLogicalOr),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for |float_equal| from equal to great or equal.
  auto float_eq_id = node_id_map.GetId(float_eq_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             float_eq_id, ast::BinaryOp::kGreaterThanEqual),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for |uint_ne| from not equal to bitshift left.
  auto uint_ne_id = node_id_map.GetId(uint_ne_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeExpressionOperator(uint_ne_id, ast::BinaryOp::kShiftLeft),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for |int_add| from add to bitshift right.
  auto int_add_id = node_id_map.GetId(int_add_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeExpressionOperator(int_add_id, ast::BinaryOp::kShiftRight),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(
        fn main() {
          let uint1 : u32 = 2;
          let uint2 : u32 = 3;
          let float1 : f32 = 1.1;
          let float2 : f32 = 1.1;

          let int_add = 1 >> 5;
          let fvec_greater_or_equal : vec4<f32> = vec4<f32>(2.0, 4.0, 6.0, 8.0) >= vec4<f32>(1.0, 2.0, 3.0, 4.0);
          let fvec_smaller_or_equal : vec4<f32> = vec4<f32>(2.0, 4.0, 6.0, 8.0) <= vec4<f32>(1.0, 2.0, 3.0, 4.0);
          let uint_ne = uint1 << uint2;
          let uint_smaller = uint1 < uint2;
          let uint_greater = uint1 > uint2;
          let float_equal = float1 >= float2;

          let bool_or = uint_smaller | uint_greater;
          let bool_logical_and = fvec_greater_or_equal != fvec_smaller_or_equal;
        }
      )";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Mixed_Expression_Applicable) {
  std::string content = R"(
    fn main() {
      let i1 : i32 = 4;
      let vec1 : vec3<i32> = vec3(2, 3, 0);

      let e1 = i1 + vec1;
      let e2 = vec1 * i1;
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

  const auto* vec_scalar_multiplication_var =
      main_fn_statements[3]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(vec_scalar_multiplication_var, nullptr);

  const auto* scalar_vec_addition_expr =
      scalar_vec_addition_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(scalar_vec_addition_expr, nullptr);

  const auto* vec_scalar_multiplication_expr =
      vec_scalar_multiplication_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(vec_scalar_multiplication_expr, nullptr);

  // Change binary operator for |e1| from add to modulo.
  auto scalar_vec_addition_id = node_id_map.GetId(scalar_vec_addition_expr);
  ASSERT_TRUE(
      MaybeApplyMutation(program,
                         MutationChangeExpressionOperator(
                             scalar_vec_addition_id, ast::BinaryOp::kModulo),
                         node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for |e2| from multiply to subtract.
  auto vec_scalar_multiplication_id =
      node_id_map.GetId(vec_scalar_multiplication_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeExpressionOperator(vec_scalar_multiplication_id,
                                       ast::BinaryOp::kSubtract),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(
        fn main() {
          let i1 : i32 = 4;
          let vec1 : vec3<i32> = vec3(2, 3, 0);

          let e1 = i1 % vec1;
          let e2 = vec1 - i1;
        }
      )";
  ASSERT_EQ(expected_shader, result.wgsl);
}

TEST(ChangeExpressionOperatorTest, Matrix_Applicable) {
  std::string content = R"(
    fn main() {
      let m1 = mat2x3<f32>((1f,2f,3f), (2f,3f,5f));
      let m2 = mat2x3<f32>((2f,2f,2f), (5.1f,5.1f,5.1f));

      let matrix_add = m1 + m2;
      let matrix_sub = m2 - m1;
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

  const auto* matrix_sub_var =
      main_fn_statements[3]->As<ast::VariableDeclStatement>()->variable();
  ASSERT_NE(matrix_sub_var, nullptr);

  const auto* matrix_add_expr =
      matrix_add_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(matrix_add_expr, nullptr);

  const auto* matrix_sub_expr =
      matrix_sub_var->constructor()->As<ast::BinaryExpression>();
  ASSERT_NE(matrix_sub_expr, nullptr);

  // Change binary operator for |matrix_add| from add to subtract.
  auto matrix_add_id = node_id_map.GetId(matrix_add_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeExpressionOperator(matrix_add_id, ast::BinaryOp::kSubtract),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  // Change binary operator for |matrix_sub| from subtract to add.
  auto matrix_sub_id = node_id_map.GetId(matrix_sub_expr);
  ASSERT_TRUE(MaybeApplyMutation(
      program,
      MutationChangeExpressionOperator(matrix_sub_id, ast::BinaryOp::kAdd),
      node_id_map, &program, &node_id_map, nullptr));
  ASSERT_TRUE(program.IsValid()) << program.Diagnostics().str();

  writer::wgsl::Options options;
  auto result = writer::wgsl::Generate(&program, options);
  ASSERT_TRUE(result.success) << result.error;

  std::string expected_shader = R"(
        fn main() {
          let m1 = mat2x3<f32>((1f,2f,3f), (2f,3f,5f));
          let m2 = mat2x3<f32>((2f,2f,2f), (5.1f,5.1f,5.1f));

          let matrix_add = m1 - m2;
          let matrix_sub = m2 + m1;
        }
      )";
  ASSERT_EQ(expected_shader, result.wgsl);
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
