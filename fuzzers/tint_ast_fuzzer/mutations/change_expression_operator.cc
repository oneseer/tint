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
  message_.set_new_binary_op(static_cast<uint32_t>(new_binary_op));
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

  const auto* expression_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(expression_ast_node));

  if (!expression_sem_node) {
    // Semantic information for the expression ast node is not present
    // or the semantic node is not a valid expression type node.
    return false;
  }

  // Map index to its corresponding binary operator type.
  ast::BinaryOp new_binary_operator =
      static_cast<ast::BinaryOp>(message_.new_binary_op());

  // Get the left hand side and right hand side of the binary expression.
  const auto* left_expression_node = expression_ast_node->lhs();
  const auto* right_expression_node = expression_ast_node->rhs();

  if (!left_expression_node || !right_expression_node) {
    return false;
  }

  // Get the semantic node for both left hand side and right hand side node.
  const auto* lhs_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(left_expression_node));
  const auto* rhs_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(right_expression_node));

  if (!lhs_sem_node || !rhs_sem_node) {
    // The semantic nodes for either lhs or rhs is not present or either of
    // them are not of the correct expression type.
    return false;
  }

  // Get all valid binary operators that can be used to swap the original
  // operator.
  std::vector<ast::BinaryOp> valid_ops =
      util::GetValidBinaryOperators<ast::BinaryOp>(*lhs_sem_node, *rhs_sem_node,
                                                   expression_ast_node->op());

  // The transformation is not applicable if the new operator is not one of
  // the valid operators allowed for the given binary expression.
  if (std::find(valid_ops.begin(), valid_ops.end(), new_binary_operator) ==
      valid_ops.end()) {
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
          static_cast<ast::BinaryOp>(message_.new_binary_op()),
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
