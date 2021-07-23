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

#include "fuzzers/tint_ast_fuzzer/mutations/change_expression_operator.h"

#include <unordered_set>
#include <utility>

#include "fuzzers/tint_ast_fuzzer/util.h"
#include "src/program_builder.h"

namespace tint {

namespace {
/// @param op - A `ast::BinaryOp` instance.
/// @return whether the given binary operator is of a valid arithmetic type.
bool IsValidArithmeticType(ast::BinaryOp op) {
  switch (op) {
    case ast::BinaryOp::kAdd:
    case ast::BinaryOp::kSubtract:
    case ast::BinaryOp::kMultiply:
    case ast::BinaryOp::kDivide:
    case ast::BinaryOp::kModulo:
      return true;
    default:
      return false;
  }
}

/// @param op - A `ast::BinaryOp` instance.
/// @return whether the given binary operator is of a valid comparison type.
bool IsValidComparisonType(ast::BinaryOp op) {
  switch (op) {
    case ast::BinaryOp::kEqual:
    case ast::BinaryOp::kNotEqual:
    case ast::BinaryOp::kLessThan:
    case ast::BinaryOp::kLessThanEqual:
    case ast::BinaryOp::kGreaterThan:
    case ast::BinaryOp::kGreaterThanEqual:
      return true;
    default:
      return false;
  }
}

/// @param op - A `ast::BinaryOp` instance.
/// @return whether the given binary operator is of a valid bitwise type.
bool IsValidBitwiseType(ast::BinaryOp op) {
  switch (op) {
    case ast::BinaryOp::kAnd:
    case ast::BinaryOp::kOr:
    case ast::BinaryOp::kXor:
      return true;
    default:
      return false;
  }
}

/// @param op - A `ast::BinaryOp` instance.
/// @return whether the given binary operator is of a valid bitshift type.
bool IsValidBitshiftType(ast::BinaryOp op) {
  switch (op) {
    case ast::BinaryOp::kShiftLeft:
    case ast::BinaryOp::kShiftRight:
      return true;
    default:
      return false;
  }
}
}  // namespace

namespace fuzzers {
namespace ast_fuzzer {

MutationChangeExpressionOperator::MutationChangeExpressionOperator(
    protobufs::MutationChangeExpressionOperator message)
    : message_(std::move(message)) {}

MutationChangeExpressionOperator::MutationChangeExpressionOperator(
    uint32_t expression_id,
    uint32_t binary_op_index) {
  message_.set_expression_id(expression_id);
  message_.set_binary_op_index(binary_op_index);
}

bool MutationChangeExpressionOperator::IsApplicable(
    const tint::Program& /* unused */,
    const NodeIdMap& node_id_map) const {
  const auto* expression_ast_node = tint::As<ast::BinaryExpression>(
      node_id_map.GetNode(message_.expression_id()));

  if (!expression_ast_node) {
    // The `expression id` is invalid or it does not refer to a
    // binary expression type.
    return false;
  }

  // Map index to its corresponding binary operator type.
  ast::BinaryOp binary_op = util::GetBinaryOperatorFromIndex<ast::BinaryOp>(
      message_.binary_op_index());

  // The new operator must have the same type as the original binary operator.
  // Check for arithmetic type.
  if (expression_ast_node->IsArithmetic() &&
      !IsValidArithmeticType(binary_op)) {
    return false;
  }

  // Check for comparison type.
  if (expression_ast_node->IsComparison() &&
      !IsValidComparisonType(binary_op)) {
    return false;
  }

  // Check for bit shifting type.
  if (expression_ast_node->IsBitshift() && !IsValidBitshiftType(binary_op)) {
    return false;
  }

  // Check for bitwise type.
  if (expression_ast_node->IsBitwise() && !IsValidBitwiseType(binary_op)) {
    return false;
  }

  return true;
}

void MutationChangeExpressionOperator::Apply(const NodeIdMap& node_id_map,
                                             tint::CloneContext* clone_context,
                                             NodeIdMap* /* unused */) const {
  auto const* expression_node = tint::As<ast::BinaryExpression>(
      node_id_map.GetNode(message_.expression_id()));

  // Create a new binary expression with the new binary operator and replaced
  // the original expression in clone context.
  auto* cloned_replacement_node =
      clone_context->dst->create<ast::BinaryExpression>(
          util::GetBinaryOperatorFromIndex<ast::BinaryOp>(
              message_.binary_op_index()),
          clone_context->Clone(expression_node->lhs()),
          clone_context->Clone(expression_node->rhs()));
  clone_context->Replace(expression_node, cloned_replacement_node);
}

protobufs::Mutation MutationChangeExpressionOperator::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_change_expression_operator() = message_;
  return mutation;
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
