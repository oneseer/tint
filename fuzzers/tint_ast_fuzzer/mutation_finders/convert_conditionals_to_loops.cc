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

#include "fuzzers/tint_ast_fuzzer/mutation_finders/convert_conditionals_to_loops.h"

#include <memory>

#include "fuzzers/tint_ast_fuzzer/mutations/convert_conditional_to_loop.h"
#include "fuzzers/tint_ast_fuzzer/util.h"

#include "src/sem/expression.h"
#include "src/sem/statement.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationList MutationFinderConvertConditionalsToLoops::FindMutations(
    const tint::Program& program,
    NodeIdMap* node_id_map,
    ProbabilityContext* /*unused*/) const {
  MutationList result;

  // Iterate through all ast nodes and for each if statement, try to
  // convert it to an equivalent for loop statement.
  for (const auto* node : program.ASTNodes().Objects()) {
    const auto* statement_ast_node = tint::As<ast::IfStatement>(node);

    // Transformation applies only when the node represents a valid if
    // statement.
    if (!statement_ast_node) {
      continue;
    }

    result.push_back(std::make_unique<MutationConvertConditionalToLoop>(
        node_id_map->GetId(statement_ast_node), node_id_map->TakeFreshId(),
        node_id_map->TakeFreshId(), node_id_map->TakeFreshId(),
        node_id_map->TakeFreshId(), node_id_map->TakeFreshId(),
        node_id_map->TakeFreshId(), node_id_map->TakeFreshId(),
        node_id_map->TakeFreshId(), node_id_map->TakeFreshId()));
  }

  return result;
}

uint32_t MutationFinderConvertConditionalsToLoops::GetChanceOfApplyingMutation(
    ProbabilityContext* probability_context) const {
  return probability_context->GetChanceOfConvertingConditionalsToLoops();
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
