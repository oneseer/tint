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

#ifndef FUZZERS_TINT_AST_FUZZER_MUTATIONS_REPLACE_IDENTIFIER_H_
#define FUZZERS_TINT_AST_FUZZER_MUTATIONS_REPLACE_IDENTIFIER_H_

#include "fuzzers/tint_ast_fuzzer/mutation.h"

#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

class MutationReplaceIdentifier : public Mutation {
 public:
  explicit MutationReplaceIdentifier(
      protobufs::MutationReplaceIdentifier message);

  MutationReplaceIdentifier(uint32_t use_id, uint32_t replacement_id);

  bool IsApplicable(const tint::Program& program,
                    const NodeIdMap& node_id_map) const override;
  void Apply(const NodeIdMap& node_id_map, tint::CloneContext* clone_context,
             NodeIdMap* new_node_id_map) const override;
  protobufs::Mutation ToMessage() const override;

  static bool CanReplaceVariableUse(const sem::VariableUser* user,
                                    const sem::Variable* replacement);

 private:
  protobufs::MutationReplaceIdentifier message_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_MUTATIONS_REPLACE_IDENTIFIER_H_
