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

#include "fuzzers/tint_ast_fuzzer/mutations/change_unary_expression_operator.h"

#include <utility>

#include "fuzzers/tint_ast_fuzzer/util.h"
#include "src/program_builder.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationChangeUnaryExpressionOperator::MutationChangeUnaryExpressionOperator(
    protobufs::MutationChangeUnaryExpressionOperator message)
    : message_(std::move(message)) {}

MutationChangeUnaryExpressionOperator::MutationChangeUnaryExpressionOperator(
    uint32_t expression_id,
    ast::UnaryOp new_unary_op) {
  message_.set_expression_id(expression_id);
  message_.set_new_unary_op(static_cast<uint32_t>(new_unary_op));
}

bool MutationChangeUnaryExpressionOperator::IsApplicable(
    const tint::Program& program,
    const NodeIdMap& node_id_map) const {
  const auto* unary_expr_ast_node = tint::As<ast::UnaryOpExpression>(
      node_id_map.GetNode(message_.expression_id()));

  if (!unary_expr_ast_node) {
    // The `expression id` is invalid or it does not refer to a
    // unary expression type.
    return false;
  }

  const auto* unary_expr_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(unary_expr_ast_node));

  if (!unary_expr_sem_node) {
    // Semantic information for the expression ast node is not present
    // or the semantic node is not a valid expression type node.
    return false;
  }

  // Map index to its corresponding binary operator type.
  ast::UnaryOp new_unary_operator =
      static_cast<ast::UnaryOp>(message_.new_unary_op());

  // Get the expression part from the unary expression.
  const auto* expression_node = unary_expr_ast_node->expr();

  if (!expression_node) {
    return false;
  }

  // Get the semantic node of the expression.
  const auto* expression_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(expression_node));

  // Semantic node for the expression is not present.
  if (!expression_sem_node) {
    return false;
  }

  // Get type information from semantic node.
  const sem::Type* expr_type = expression_sem_node->Type();

  // Get all valid binary operators that can be used to swap the original
  // operator.
  std::vector<ast::UnaryOp> valid_ops = GetValidUnaryOperators(*expr_type);

  // The transformation is not applicable if the new operator is not one of
  // the valid operators allowed for the given unary expression.
  if (std::find(valid_ops.begin(), valid_ops.end(), new_unary_operator) ==
      valid_ops.end()) {
    return false;
  }

  return true;
}

void MutationChangeUnaryExpressionOperator::Apply(
    const NodeIdMap& node_id_map,
    tint::CloneContext* clone_context,
    NodeIdMap* /*unused*/) const {
  const auto* unary_expression_node = tint::As<ast::UnaryOpExpression>(
      node_id_map.GetNode(message_.expression_id()));

  ast::UnaryOp new_unary_operator =
      static_cast<ast::UnaryOp>(message_.new_unary_op());

  const ast::Expression* expr_node =
      tint::As<ast::Expression>(unary_expression_node);

  ast::UnaryOpExpression* cloned_replacement_node;
  // If the new operator is the same as the original one, apply
  // it again on top of the original expression.
  if (new_unary_operator == unary_expression_node->op()) {
    cloned_replacement_node =
        clone_context->dst->create<ast::UnaryOpExpression>(
            static_cast<ast::UnaryOp>(message_.new_unary_op()),
            clone_context->Clone(const_cast<ast::Expression*>(expr_node)));
  } else {
    cloned_replacement_node =
        clone_context->dst->create<ast::UnaryOpExpression>(
            static_cast<ast::UnaryOp>(message_.new_unary_op()),
            clone_context->Clone(unary_expression_node->expr()));
  }

  clone_context->Replace(unary_expression_node, cloned_replacement_node);
}

protobufs::Mutation MutationChangeUnaryExpressionOperator::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_change_unary_expression_operator() = message_;
  return mutation;
}

std::vector<ast::UnaryOp>
MutationChangeUnaryExpressionOperator::GetValidUnaryOperators(
    const sem::Type& expr_type) {
  // Only logical negation (not) is allowed for a unary expression
  // with boolean scalar or boolean vector type.
  if (expr_type.is_bool_scalar_or_vector()) {
    return {ast::UnaryOp::kNot};
  }

  // Only negation and complement operator is allowed for integer
  // scalar or vector type unary expression.
  if (expr_type.is_integer_scalar_or_vector()) {
    return {ast::UnaryOp::kNegation, ast::UnaryOp::kComplement};
  }

  // Only negation operator is allowed for float scalar or
  // vector type unary expression.
  if (expr_type.is_float_scalar_or_vector()) {
    return {ast::UnaryOp::kNegation};
  }

  // Only not operator is allowed for unsigned integer
  // scalar or vector type unary expression.
  return {ast::UnaryOp::kComplement};
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
