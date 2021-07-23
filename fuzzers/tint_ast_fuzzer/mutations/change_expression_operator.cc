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
namespace fuzzers {
namespace ast_fuzzer {

MutationChangeExpressionOperator::MutationChangeExpressionOperator(
    protobufs::MutationChangeExpressionOperator message)
    : message_(std::move(message)) {}

MutationChangeExpressionOperator::MutationChangeExpressionOperator(
    uint32_t expression_id,
    ast::BinaryOp new_binary_op) {
  message_.set_expression_id(expression_id);
  message_.set_new_binary_op(new_binary_op);
}

bool MutationChangeExpressionOperator::IsApplicable(
    const tint::Program& program,
    const NodeIdMap& node_id_map) const {
  const auto* expression_ast_node = tint::As<ast::BinaryExpression>(
      node_id_map.GetNode(message_.expression_id()));

  if (!expression_ast_node) {
    // The `expression id` is invalid or it does not refer to a
    // binary expression type.
    return false;
  }

  // The new operator may not be of type divide and modulo.
  if (message_.new_binary_op() == ast::BinaryOp::kDivide ||
      message_.new_binary_op() == ast::BinaryOp::kModulo) {
    // The new binary operator must not be divide or modulo.
    return false;
  }

  // The new operator must have the same type as the original binary operator.
  // Check for arithmetic type.
  if (expression_ast_node->IsArithmetic() &&
      !MutationChangeExpressionOperator::IsValidArithmeticType(
          message_.new_binary_op())) {
    return false;
  }

  // Check for comparison type.
  if (expression_ast_node->IsComparison() &&
      !MutationChangeExpressionOperator::IsValidComparisonType(
          message_.new_binary_op())) {
    return false;
  }

  // Check for bit shifting type.
  if (expression_ast_node->IsBitshift() &&
      !MutationChangeExpressionOperator::IsValidBitshiftType(
          message_.new_binary_op())) {
    return false;
  }

  // Check for bitwise type.
  if (expression_ast_node->IsBitwise() &&
      !MutationChangeExpressionOperator::IsValidBitwiseType(
          message_.new_binary_op())) {
    return false;
  }

  return true;
}

void MutationChangeExpressionOperator::Apply(const NodeIdMap& node_id_map,
                                             tint::CloneContext* clone_context,
                                             NodeIdMap* new_node_id_map) const {
  auto const* expression_node = node_id_map.GetNode(message_.expression_id());

  // Create a new binary expression with the new binary operator and replaced
  // the original expression in clone context.
  auto* cloned_replacement_node =
      clone_context->dst->create<ast::BinaryExpression>(
          message_.new_binary_op(), expression_node->lhs(),
          expression_node->rhs());
  clone_context.Replace(expression_node, cloned_replacement_node);
}

protobufs::Mutation MutationChangeExpressionOperator::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_change_expression_operator() = message_;
  return mutation;
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
