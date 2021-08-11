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

#include "fuzzers/tint_ast_fuzzer/mutations/change_binary_expression_operator.h"

#include <unordered_set>
#include <utility>
#include <vector>

#include "fuzzers/tint_ast_fuzzer/util.h"
#include "src/program_builder.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationChangeBinaryExpressionOperator::MutationChangeBinaryExpressionOperator(
    protobufs::MutationChangeBinaryExpressionOperator message)
    : message_(std::move(message)) {}

MutationChangeBinaryExpressionOperator::MutationChangeBinaryExpressionOperator(
    uint32_t expression_id,
    ast::BinaryOp new_binary_op) {
  message_.set_expression_id(expression_id);
  message_.set_new_binary_op(static_cast<uint32_t>(new_binary_op));
}

bool MutationChangeBinaryExpressionOperator::IsApplicable(
    const tint::Program& program,
    const NodeIdMap& node_id_map) const {
  const auto* expression_ast_node = tint::As<ast::BinaryExpression>(
      node_id_map.GetNode(message_.expression_id()));

  if (!expression_ast_node) {
    // The `expression id` is invalid or it does not refer to a
    // binary expression type.
    return false;
  }

  const auto* expression_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(expression_ast_node));

  if (!expression_sem_node) {
    // Semantic information for the expression ast node is not present
    // or the semantic node is not a valid expression type node.
    return false;
  }

  // Map index to its corresponding binary operator type.
  auto new_binary_operator =
      static_cast<ast::BinaryOp>(message_.new_binary_op());

  // Get the semantic node for both left hand side and right hand side node.
  const auto* lhs_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(expression_ast_node->lhs()));
  const auto* rhs_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(expression_ast_node->rhs()));

  if (!lhs_sem_node || !rhs_sem_node) {
    // The semantic nodes for either lhs or rhs is not present or either of
    // them are not of the correct expression type.
    return false;
  }

  // Get all valid binary operators that can be used to swap the original
  // operator.
  std::vector<ast::BinaryOp> valid_ops = GetValidBinaryOperators(
      *lhs_sem_node, *rhs_sem_node, expression_ast_node->op());

  // The transformation is not applicable if the new operator is not one of
  // the valid operators allowed for the given binary expression.
  if (std::find(valid_ops.begin(), valid_ops.end(), new_binary_operator) ==
      valid_ops.end()) {
    return false;
  }

  return true;
}

void MutationChangeBinaryExpressionOperator::Apply(
    const NodeIdMap& node_id_map,
    tint::CloneContext* clone_context,
    NodeIdMap* /* unused */) const {
  auto const* expression_node = tint::As<ast::BinaryExpression>(
      node_id_map.GetNode(message_.expression_id()));

  // Create a new binary expression with the new binary operator and replaced
  // the original expression in clone context.
  auto* cloned_replacement_node =
      clone_context->dst->create<ast::BinaryExpression>(
          static_cast<ast::BinaryOp>(message_.new_binary_op()),
          clone_context->Clone(expression_node->lhs()),
          clone_context->Clone(expression_node->rhs()));
  clone_context->Replace(expression_node, cloned_replacement_node);
}

protobufs::Mutation MutationChangeBinaryExpressionOperator::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_change_binary_expression_operator() = message_;
  return mutation;
}

std::vector<ast::BinaryOp>
MutationChangeBinaryExpressionOperator::GetValidBinaryOperators(
    const sem::Expression& lhs_sem_node,
    const sem::Expression& rhs_sem_node,
    ast::BinaryOp original_op) {
  // Get the types from the semantic nodes of lhs and rhs expressions.
  const sem::Type* lhs_type = lhs_sem_node.Type()->UnwrapRef();
  const sem::Type* rhs_type = rhs_sem_node.Type()->UnwrapRef();

  // The left hand side expression of binary expression is one of the following
  // types:
  // - boolean
  // - signed 32-bit integer
  // - unsigned 32-bit integer
  // - 32-bit float
  // - vector of booleans
  // - vector of signed 32-bit integers
  // - vector of unsigned 32-bit integers
  // - vector of 32-bit floats
  // - Matrix of 32-bit floats

  // lhs is of float matrix type.
  if (lhs_type->is_float_matrix()) {
    // If the left hand side type is matrix, operators can only be +, - and *.
    switch (original_op) {
      // When binary operator is *, rhs expression are either vector of float
      // 32, 32 bit float or float matrix, and the binary expression represents
      // linear algebra matrix-column-vector product, component-wise scaling,
      // or matrix product. Unless both sides are matrix types and have the same
      // column and row dimension (i.e. matNxN), only * operator is supported
      // and no other binary operator is available for transformation.
      case ast::BinaryOp::kMultiply: {
        // If both sides are matrix with NxN dimension where N denotes the
        // dimension from 2 to 4, + and - operators are supported.
        if (rhs_type->is_float_matrix() &&
            (rhs_type->As<sem::Matrix>()->rows() ==
             rhs_type->As<sem::Matrix>()->columns())) {
          return {ast::BinaryOp::kAdd, ast::BinaryOp::kSubtract};
        }
        return {};
      }
      // If the binary expression is matrix subtraction, matrix addition
      // is supported, if row and column have the same dimension, matrix
      // multiplication is also supported.
      case ast::BinaryOp::kSubtract: {
        if (lhs_type->As<sem::Matrix>()->rows() ==
            lhs_type->As<sem::Matrix>()->columns()) {
          return {ast::BinaryOp::kAdd, ast::BinaryOp::kMultiply};
        }
        return {ast::BinaryOp::kAdd};
      }
      // If the binary expression is matrix addition, matrix subtraction
      // is supported, if row and column have the same dimension, matrix
      // multiplication is also supported.
      case ast::BinaryOp::kAdd: {
        if (lhs_type->As<sem::Matrix>()->rows() ==
            lhs_type->As<sem::Matrix>()->columns()) {
          return {ast::BinaryOp::kSubtract, ast::BinaryOp::kMultiply};
        }
        return {ast::BinaryOp::kSubtract};
      }
      default:
        return {};
    }
  }

  // Binary expression is a mixed scalar expression, that is, of format:
  //
  // V(expr) `op` expr
  // or
  // expr `op` V(expr)
  //
  // where expr is one of float32, int32 or uint32 and V is vecN<expr>.

  // A binary expression (excluding the case where one side of the binary
  // expression is a matrix) is considered a mixed scalar expression iff
  // rhs and lhs do not have the same type.

  // The expression is a mixed expression.
  if (lhs_type != rhs_type) {
    // Mixed expression with float type do not support modulo operator.
    // Note that modulo is one of the permitted operator. One has to be
    // careful about modulo or division by zero and this might need to
    // be adjusted for semantic preserving transformations.
    std::unordered_set<ast::BinaryOp> valid_mixed_expression_ops{
        ast::BinaryOp::kAdd, ast::BinaryOp::kSubtract, ast::BinaryOp::kMultiply,
        ast::BinaryOp::kDivide, ast::BinaryOp::kModulo};
    valid_mixed_expression_ops.erase(original_op);
    if (lhs_type->is_float_scalar() || rhs_type->is_float_scalar()) {
      valid_mixed_expression_ops.erase(ast::BinaryOp::kModulo);
    }
    // rhs is unsigned scalar or vector and lhs is signed integer with the same
    // scalar/vector type, bitshiftings are additionally supported.
    if ((lhs_type->is_signed_integer_scalar() &&
         rhs_type->is_unsigned_integer_scalar()) ||
        (lhs_type->is_signed_integer_vector() &&
         rhs_type->is_unsigned_integer_scalar())) {
      valid_mixed_expression_ops.insert(ast::BinaryOp::kShiftLeft);
      valid_mixed_expression_ops.insert(ast::BinaryOp::kShiftRight);
    }
    return std::vector<ast::BinaryOp>(valid_mixed_expression_ops.begin(),
                                      valid_mixed_expression_ops.end());
  }

  // The expression is not mixed expression, i.e. rhs and lhs have the
  // same type.

  // Lhs type is either boolean or vector of booleans.
  if (lhs_type->is_bool_scalar_or_vector()) {
    // Set of valid operators applicable to both boolean scalar and boolean
    // vector.
    std::unordered_set<ast::BinaryOp> valid_ops{
        ast::BinaryOp::kOr, ast::BinaryOp::kAnd, ast::BinaryOp::kEqual,
        ast::BinaryOp::kNotEqual};

    // Boolean scalar has two additional binary operators that can be applied.
    if (!lhs_type->is_bool_vector()) {
      valid_ops.insert(ast::BinaryOp::kLogicalAnd);
      valid_ops.insert(ast::BinaryOp::kLogicalOr);
    }
    valid_ops.erase(original_op);
    return std::vector<ast::BinaryOp>(valid_ops.begin(), valid_ops.end());
  }

  std::unordered_set<ast::BinaryOp> valid_ops{ast::BinaryOp::kAdd,
                                              ast::BinaryOp::kSubtract,
                                              ast::BinaryOp::kMultiply,
                                              ast::BinaryOp::kDivide,
                                              ast::BinaryOp::kModulo,
                                              ast::BinaryOp::kEqual,
                                              ast::BinaryOp::kNotEqual,
                                              ast::BinaryOp::kLessThan,
                                              ast::BinaryOp::kLessThanEqual,
                                              ast::BinaryOp::kGreaterThan,
                                              ast::BinaryOp::kGreaterThanEqual};

  // If lhs is neither float scalar nor float vector,
  // lhs type is either int32, vector<int32>, uint32,
  // or vector<uint32>, and then in addition support
  // bitwise binary operators.
  if (!lhs_type->is_float_scalar_or_vector()) {
    valid_ops.insert(ast::BinaryOp::kAnd);
    valid_ops.insert(ast::BinaryOp::kOr);
    valid_ops.insert(ast::BinaryOp::kXor);

    // If rhs type is unsigned integer, bitshiting
    // operators are additionally applicable.
    if (rhs_type->is_unsigned_scalar_or_vector()) {
      valid_ops.insert(ast::BinaryOp::kShiftLeft);
      valid_ops.insert(ast::BinaryOp::kShiftRight);
    }
  }
  valid_ops.erase(original_op);
  return std::vector<ast::BinaryOp>(valid_ops.begin(), valid_ops.end());
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
