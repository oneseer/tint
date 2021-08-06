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

#include "fuzzers/tint_ast_fuzzer/mutation_finders/wrap_if_conditionals.h"

#include <memory>

#include "fuzzers/tint_ast_fuzzer/mutations/wrap_if_conditional.h"
#include "fuzzers/tint_ast_fuzzer/util.h"

#include "src/sem/expression.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationList MutationFinderWrapIfConditionals::FindMutations(
    const tint::Program& program,
    NodeIdMap* node_id_map,
    ProbabilityContext* probability_context) const {
  MutationList result;

  // Iterate through all ast nodes and for each valid statement node
  // with allowed type, try to wrap it in an if statement.
  for (auto* node : program.ASTNodes().Objects()) {
    const auto* statement_node = tint::As<ast::Statement>(node);

    // Transformation applies only when the node represents a
    // valid statement.
    if (!statement_node) {
      continue;
    }

    // Transformation only applies to a subset of statement types
    // that can be wrapped inside of if statement.
    if (!MutationWrapIfConditional::CanBeWrappedWithIf(node)) {
      continue;
    }

    result.push_back(std::make_unique<MutationWrapIfConditional>(
        node_id_map->TakeFreshId(), node_id_map->TakeFreshId(),
        node_id_map->TakeFreshId(), node_id_map->GetId(statement_node),
        probability_context->RandomBool()));
  }

  return result;
}

uint32_t MutationFinderWrapIfConditionals::GetChanceOfApplyingMutation(
    ProbabilityContext* probability_context) const {
  return probability_context->GetChanceOfWrappingIfConditionals();
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
