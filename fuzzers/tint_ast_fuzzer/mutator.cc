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

#include "fuzzers/tint_ast_fuzzer/mutator.h"

#include <cassert>
#include <unordered_map>
#include <vector>

#include "fuzzers/tint_ast_fuzzer/mutation_finders/replace_identifiers.h"
#include "fuzzers/tint_ast_fuzzer/node_id_map.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {
namespace {

template <typename T, typename... Args>
void MaybeAddFinder(bool enable_all_mutations, RandomNumberGenerator* rng,
               MutationFinderList* finders, Args&&... args) {
  if (enable_all_mutations || rng->RandomBool()) {
    finders->push_back(std::make_unique<T>(std::forward<Args>(args)...));
  }
}

MutationFinderList CreateMutationFinders(
    RandomNumberGenerator* rng, bool enable_all_mutations) {
  MutationFinderList result;
  do {
    MaybeAddFinder<MutationFinderReplaceIdentifiers>(enable_all_mutations, rng,
                                                     &result);
  } while (result.empty());
  return result;
}

}  // namespace

tint::Program Mutate(tint::Program program,
                     ProbabilityContext* probability_context,
                     bool enable_all_mutations, uint32_t max_applied_mutations,
                     protobufs::MutationSequence* mutation_sequence) {
  assert(max_applied_mutations != 0 &&
         "Maximum number of mutations is invalid");
  const uint32_t kMaxFailureToApply = 10;

  assert(program.IsValid() && "Initial program is invalid");
  auto finders = CreateMutationFinders(
      probability_context->GetRng(), enable_all_mutations);
  NodeIdMap node_id_map(program);

  uint32_t applied_mutations = 0;
  uint32_t failure_to_apply = 0;
  while (program.IsValid() && applied_mutations < max_applied_mutations &&
         failure_to_apply < kMaxFailureToApply) {
    const auto& mutation_finder =
        finders[probability_context->GetRandomIndex(finders)];
    auto mutations = mutation_finder->FindMutations(program, node_id_map, probability_context);

    const auto old_applied_mutations = applied_mutations;
    for (const auto& mutation : mutations) {
      if (!probability_context->GetRng()->ChoosePercentage(
              mutation_finder->GetChanceOfApplyingMutation(probability_context))) {
        continue;
      }

      if (!mutation->IsApplicable(program, node_id_map)) {
        continue;
      }

      tint::ProgramBuilder mutated;
      tint::CloneContext clone_context(&mutated, &program);
      NodeIdMap new_node_id_map;
      clone_context.ReplaceAll(
          [&node_id_map, &new_node_id_map, &clone_context](ast::Node* node) {
            auto* cloned = tint::As<ast::Node>(node->Clone(&clone_context));
            new_node_id_map.Add(cloned, node_id_map.GetId(node));
            return cloned;
          });

      mutation->Apply(node_id_map, &clone_context, &new_node_id_map);
      applied_mutations++;
      if (mutation_sequence) {
        *mutation_sequence->add_mutation() = mutation->ToMessage();
      }

      clone_context.Clone();
      program = tint::Program(std::move(mutated));
      node_id_map = std::move(new_node_id_map);

      if (!program.IsValid()) {
        break;
      }
    }

    if (old_applied_mutations == applied_mutations) {
      failure_to_apply++;
    } else {
      failure_to_apply = 0;
    }
  }

  return program;
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
