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

#include "fuzzers/tint_ast_fuzzer/mutation_finders/change_unary_expression_operators.h"

#include <memory>

#include "fuzzers/tint_ast_fuzzer/mutations/change_unary_expression_operator.h"
#include "fuzzers/tint_ast_fuzzer/util.h"

#include "src/sem/expression.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationList MutationFinderChangeUnaryExpressionOperators::FindMutations(
    const tint::Program& program,
    const NodeIdMap& node_id_map,
    ProbabilityContext* probability_context) const {
  MutationList result;

  // Iterate through all ast nodes and for each valid unary op expression node,
  // try to replace the node's unary operator.
  for (const auto* node : program.ASTNodes().Objects()) {
    const auto* ast_unary_expr = tint::As<ast::UnaryOpExpression>(node);

    // Transformation applies only when the node represents a valid unary
    // expression.
    if (!ast_unary_expr) {
      continue;
    }

    // Get the expression from unary op expression node.
    const auto* expression = ast_unary_expr->expr();

    if (!expression) {
      continue;
    }

    // Get the semantic node for the expression.
    const auto* expr_sem_node =
        tint::As<sem::Expression>(program.Sem().Get(expression));

    // Get the expression type from the semantic node.
    const sem::Type* expr_type = expr_sem_node->Type();

    std::vector<ast::UnaryOp> valid_operators =
        MutationChangeUnaryExpressionOperator::GetValidUnaryOperators(
            *expr_type);

    // Check the number of valid operators are not zero.
    if (!valid_operators.size()) {
      continue;
    }

    ast::UnaryOp replacement_unary_op =
        valid_operators[probability_context->GetRandomIndex(valid_operators)];

    result.push_back(std::make_unique<MutationChangeUnaryExpressionOperator>(
        node_id_map.GetId(ast_unary_expr), replacement_unary_op));
  }

  return result;
}

uint32_t
MutationFinderChangeUnaryExpressionOperators::GetChanceOfApplyingMutation(
    ProbabilityContext* probability_context) const {
  return probability_context->GetChanceOfChangingUnaryExpressionOperators();
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
