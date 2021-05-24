// Copyright 2021 Vasyl Teliman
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

#include "fuzzers/tint_ast_fuzzer/mutation_finders/replace_identifiers.h"

#include "fuzzers/tint_ast_fuzzer/mutations/replace_identifier.h"

#include "src/ast/variable.h"
#include "src/ast/variable_decl_statement.h"
#include "src/sem/block_statement.h"
#include "src/sem/expression.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {
namespace {

template <typename Pred>
std::vector<const sem::Variable*> GetAllVarsInScope(
    const tint::Program& program,
    const sem::Statement* curr_stmt,
    Pred pred) {
  std::vector<const sem::Variable*> result;
  for (const auto* block = curr_stmt->Block(); block; block = block->Block()) {
    for (const auto* stmt : *block->Declaration()) {
      if (stmt == curr_stmt->Declaration()) {
        // We've found the `current_statement`. This is only possible if `block`
        // is the enclosing block of `current_statement` since the AST nodes are
        // not shared. Because of all this, we skip the iteration of the inner
        // loop since the rest of the instructions in the `block` are not
        // visible from the `current_statement`.
        continue;
      }

      if (const auto* var_node = tint::As<ast::VariableDeclStatement>(stmt)) {
        const auto* sem_var = program.Sem().Get(var_node->variable());
        if (pred(sem_var)) {
          result.push_back(sem_var);
        }
      }
    }
  }

  return result;
}

}  // namespace

MutationList MutationFinderReplaceIdentifiers::FindMutations(
    const tint::Program& program,
    const NodeIdMap& node_id_map,
    ProbabilityContext* probability_context) const {
  MutationList result;

  for (const auto* node : program.SemNodes().Objects()) {
    const auto* sem_variable = tint::As<sem::Variable>(node);
    if (!sem_variable) {
      continue;
    }

    for (const auto* user : sem_variable->Users()) {
      auto candidate_variables = GetAllVarsInScope(
          program, user->Stmt(), [user](const sem::Variable* var) {
            return var != user->Variable() &&
                   MutationReplaceIdentifier::CanReplaceVariableUse(user, var);
          });

      if (candidate_variables.empty()) {
        // No suitable replacements has been found.
        continue;
      }

      const auto* replacement =
          candidate_variables[probability_context->GetRandomIndex(
              candidate_variables)];

      result.push_back(std::make_unique<MutationReplaceIdentifier>(
          node_id_map.GetId(user->Declaration()),
          node_id_map.GetId(replacement->Declaration())));
    }
  }

  return result;
}

uint32_t MutationFinderReplaceIdentifiers::GetChanceOfApplyingMutation(
    ProbabilityContext* probability_context) const {
  return probability_context->GetChanceOfReplacingIdentifiers();
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
