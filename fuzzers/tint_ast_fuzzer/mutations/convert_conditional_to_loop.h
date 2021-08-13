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

#ifndef FUZZERS_TINT_AST_FUZZER_MUTATIONS_CONVERT_CONDITIONAL_TO_LOOP_H_
#define FUZZERS_TINT_AST_FUZZER_MUTATIONS_CONVERT_CONDITIONAL_TO_LOOP_H_

#include "fuzzers/tint_ast_fuzzer/mutation.h"

#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

/// @see MutationConvertConditionalToLoop::Apply
class MutationConvertConditionalToLoop : public Mutation {
 public:
  /// @brief Constructs an instance of this mutation from a protobuf message.
  /// @param message - protobuf message
  explicit MutationConvertConditionalToLoop(
      protobufs::MutationConvertConditionalToLoop message);

  /// @brief Constructor.
  /// @param use_id - the id of a variable user.
  /// @param replacement_id - the id of a variable to replace the `use_id`.
  MutationConvertConditionalToLoop(uint32_t statement, uint32_t loop_fresh_id,
                                   uint32_t initializer_fresh_id, uint32_t counter_fresh_id,
                                   uint32_t condition_fresh_id);
//  for_header
//  : (variable_statement | assignment_statement | func_call_statement)? SEMICOLON
//  short_circuit_or_expression? SEMICOLON
//  (assignment_statement | func_call_statement)?

//for(var i = 0; i < 1 && a < 5; i = i + 1)

  /// @copybrief Mutation::IsApplicable
  ///
  /// The mutation is applicable iff:
  ///
  /// @copydetails Mutation::IsApplicable
  bool IsApplicable(const tint::Program& program,
                    const NodeIdMap& node_id_map) const override;

  /// @copybrief Mutation::Apply
  ///
  /// to be edited
  ///
  /// @copydetails Mutation::Apply
  void Apply(const NodeIdMap& node_id_map,
             tint::CloneContext* clone_context,
             NodeIdMap* new_node_id_map) const override;

  protobufs::Mutation ToMessage() const override;

 private:
  protobufs::MutationConvertConditionalToLoop message_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_MUTATIONS_CONVERT_CONDITIONAL_TO_LOOP_H_
