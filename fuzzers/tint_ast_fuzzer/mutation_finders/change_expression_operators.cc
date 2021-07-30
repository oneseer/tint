<<<<<<< HEAD   (5209a8 tools: Add roll-release)
=======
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

#include "fuzzers/tint_ast_fuzzer/mutation_finders/change_expression_operators.h"

#include <memory>

#include "fuzzers/tint_ast_fuzzer/mutations/change_expression_operator.h"
#include "fuzzers/tint_ast_fuzzer/util.h"

#include "src/sem/expression.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationList MutationFinderChangeExpressionOperators::FindMutations(
    const tint::Program& program,
    const NodeIdMap& node_id_map,
    ProbabilityContext* probability_context) const {
  MutationList result;

  // Iterate through all ast nodes and for each valid binary expression node,
  // try to replace the node's binary expression operator with a new one of
  // the same type category.
  for (const auto* node : program.ASTNodes().Objects()) {
    const auto* ast_binary_expression = tint::As<ast::BinaryExpression>(node);

    // Transformation applies only when the node represents a valid binary
    // expression.
    if (!ast_binary_expression) {
      continue;
    }

    // Get the left hand side and right hand side of the binary expression.
    const auto* left_expression_node = ast_binary_expression->lhs();
    const auto* right_expression_node = ast_binary_expression->rhs();

    if (!left_expression_node || !right_expression_node) {
      continue;
    }

    // Get the semantic node for both left hand side and right hand side node.
    const auto* lhs_sem_node =
        tint::As<sem::Expression>(program.Sem().Get(left_expression_node));
    const auto* rhs_sem_node =
        tint::As<sem::Expression>(program.Sem().Get(right_expression_node));

    std::vector<ast::BinaryOp> valid_operators =
        MutationChangeExpressionOperator::GetValidBinaryOperators(
            *lhs_sem_node, *rhs_sem_node, ast_binary_expression->op());

    // Check the number of valid operators are not zero.
    if (!valid_operators.size()) {
      continue;
    }
    ast::BinaryOp replacement_binary_op =
        valid_operators[probability_context->GetRandomIndex(valid_operators)];

    result.push_back(std::make_unique<MutationChangeExpressionOperator>(
        node_id_map.GetId(ast_binary_expression), replacement_binary_op));
  }

  return result;
}

uint32_t MutationFinderChangeExpressionOperators::GetChanceOfApplyingMutation(
    ProbabilityContext* probability_context) const {
  return probability_context->GetChanceOfChangingExpressionOperators();
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
>>>>>>> CHANGE (ba9140 Implement change expression operator)
