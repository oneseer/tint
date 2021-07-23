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

namespace {
/// Return a list possible indexes for binary expression operators
/// that have the same type as the operator of the given expression
/// @param expr - A `ast::BinaryExpression` instance.
/// @return a list of binary operators allowed for the given binary
/// expression.
std::vector<uint32_t> getValidOps(const ast::BinaryExpression* expr) {
  if (expr->IsArithmetic()) {
    return std::vector<uint32_t>{1, 2, 3, 4, 5};
  } else if (expr->IsComparison()) {
    return std::vector<uint32_t>{6, 7, 8, 9, 10, 11};
  } else if (expr->IsBitwise()) {
    return std::vector<uint32_t>{12, 13, 14};
  }
  // Expr is of bit shifting type.
  return std::vector<uint32_t>{15, 16};
}
}  // namespace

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

    const std::vector<uint32_t>& valid_operator_indexes =
        getValidOps(ast_binary_expression);
    uint32_t replacement_binary_op_index =
        valid_operator_indexes[probability_context->GetRandomIndex(
            valid_operator_indexes)];

    result.push_back(std::make_unique<MutationChangeExpressionOperator>(
        node_id_map.GetId(ast_binary_expression), replacement_binary_op_index));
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
