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

  /// - `use_id` must be a valid id of an ast::IdentifierExpression, that
  ///   references a variable.
  /// - `replacement_id` must be a valid id of an ast::Variable.
  /// - The identifier expression may not reference the variable of a
  ///   `replacement_id`.
  /// - The variable with `replacement_id` must be in scope of an identifier
  ///   expression with `use_id`.
  /// - The identifier expression and the variable must have the same type.
  bool IsApplicable(const tint::Program& program,
                    const NodeIdMap& node_id_map) const override;

  /// Replaces the use of an identifier expression with `use_id` with a newly
  /// created identifier expression, that references a variable with
  /// `replacement_id`. The newly created identifier expression will have the
  /// same id as the old one (i.e. `use_id`).
  void Apply(const NodeIdMap& node_id_map,
             tint::CloneContext* clone_context,
             NodeIdMap* new_node_id_map) const override;

  protobufs::Mutation ToMessage() const override;

 private:
  protobufs::MutationReplaceIdentifier message_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_MUTATIONS_REPLACE_IDENTIFIER_H_
