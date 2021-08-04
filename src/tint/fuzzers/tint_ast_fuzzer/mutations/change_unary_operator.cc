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

#include "src/tint/fuzzers/tint_ast_fuzzer/mutations/change_unary_operator.h"

#include <utility>

#include "src/tint/fuzzers/tint_ast_fuzzer/util.h"
#include "src/tint/sem/reference_type.h"

namespace tint::fuzzers::ast_fuzzer {

MutationChangeUnaryOperator::MutationChangeUnaryOperator(
    protobufs::MutationChangeUnaryOperator message)
    : message_(std::move(message)) {}

MutationChangeUnaryOperator::MutationChangeUnaryOperator(
    uint32_t unary_expression_id,
    ast::UnaryOp new_operator) {
  message_.set_unary_expression_id(unary_expression_id);
  message_.set_new_operator(static_cast<uint32_t>(new_operator));
}

bool MutationChangeUnaryOperator::IsApplicable(
    const tint::Program& program,
    const NodeIdMap& node_id_map) const {
  const auto* unary_expr_ast_node = tint::As<ast::UnaryOpExpression>(
      node_id_map.GetNode(message_.unary_expression_id()));

  if (!unary_expr_ast_node) {
    // The expression id is invalid or does not refer to a unary expression.
    return false;
  }

  // Map index to its corresponding binary operator type.
  auto new_unary_operator = static_cast<ast::UnaryOp>(message_.new_operator());

  // Get the semantic node of the expression, which must be present.
  const auto* unary_expr_sem_node =
      tint::As<sem::Expression>(program.Sem().Get(unary_expr_ast_node));
  assert(unary_expr_sem_node &&
         "Semantic node for unary expression must be available.");

  const auto* type = unary_expr_sem_node->Type();

  const sem::Type* basic_type = type->Is<sem::Reference>()
                                    ? type->As<sem::Reference>()->StoreType()
                                    : type;

  // Only signed integer scalars and vectors have more than one type-compatible
  // unary operator.
  if (!basic_type->is_signed_scalar_or_vector()) {
    return false;
  }

  // The new unary operator must not be the same as the original one.
  if (new_unary_operator == unary_expr_ast_node->op) {
    return false;
  }

  // The new unary operator must be complement or negation.
  if (new_unary_operator != ast::UnaryOp::kComplement &&
      new_unary_operator != ast::UnaryOp::kNegation) {
    return false;
  }

  return true;
}

void MutationChangeUnaryOperator::Apply(const NodeIdMap& node_id_map,
                                        tint::CloneContext* clone_context,
                                        NodeIdMap* new_node_id_map) const {
  const auto* unary_expression_node = tint::As<ast::UnaryOpExpression>(
      node_id_map.GetNode(message_.unary_expression_id()));

  ast::UnaryOpExpression* cloned_replacement =
      clone_context->dst->create<ast::UnaryOpExpression>(
          static_cast<ast::UnaryOp>(message_.new_operator()),
          clone_context->Clone(unary_expression_node->expr));

  clone_context->Replace(unary_expression_node, cloned_replacement);
  new_node_id_map->Add(cloned_replacement, message_.unary_expression_id());
}

protobufs::Mutation MutationChangeUnaryOperator::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_change_unary_operator() = message_;
  return mutation;
}

ast::UnaryOp MutationChangeUnaryOperator::GetAlternativeSignedUnaryOperator(
    const ast::UnaryOp& original_op) {
  if (original_op == ast::UnaryOp::kComplement) {
    return ast::UnaryOp::kNegation;
  }
  assert(original_op == ast::UnaryOp::kNegation &&
         "Unsuitable unary operator.");
  return ast::UnaryOp::kComplement;
}

}  // namespace tint::fuzzers::ast_fuzzer
