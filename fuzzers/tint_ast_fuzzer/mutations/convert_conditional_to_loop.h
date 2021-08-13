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
  /// @param statement_id - the id of the if statement to mutate.
  /// @param variable_fresh_id - a fresh id of the variable used in the
  /// variable declaration statement.
  /// @param variable_constructor_fresh_id - a fresh id of the constructor
  /// expression of the variable.
  /// @param variable_stmt_fresh_id - a fresh id of a variable declaration
  /// statement that will be used as the initializer for the for loop.
  /// @param binary_rhs_expr_fresh_id - a fresh id for the right hand side
  /// expression of a binary expression.
  /// @param binary_expr_fresh_id - a fresh id for a binary expression that
  /// will be used as part of the condition of the for loop statement.
  /// @param combined_binary_expr_fresh_id - a fresh id for the combined binary
  /// expression that will combine the created expression and the condition of
  /// the if statement with `AND` binary operator.
  /// @param assign_rhs_expr_fresh_id - A fresh id for the right hand side
  /// expression for an assignment statement.
  /// @param assignment_stmt_fresh_id - A fresh id for the assignment statement
  /// that will be used as the `continuing` of the for loop statement.
  /// @param for_loop_stmt_fresh_id - A fresh id for the for loop statement.
  MutationConvertConditionalToLoop(uint32_t statement_id,
                                   uint32_t variable_fresh_id,
                                   uint32_t variable_constructor_fresh_id,
                                   uint32_t variable_stmt_fresh_id,
                                   uint32_t binary_rhs_expr_fresh_id,
                                   uint32_t binary_expr_fresh_id,
                                   uint32_t combined_binary_expr_fresh_id,
                                   uint32_t assign_rhs_expr_fresh_id,
                                   uint32_t assignment_stmt_fresh_id,
                                   uint32_t for_loop_stmt_fresh_id);

  /// @copybrief Mutation::IsApplicable
  ///
  /// The mutation is applicable iff:
  /// - `statement_id` corresponds to an id of a valid if
  ///    statement.
  /// -  The if statement can not have a else component.
  /// - `variable_fresh_id`,  `variable_constructor_fresh_id`,
  ///   `variable_stmt_fresh_id`, `binary_lhs_expr_fresh_id`,
  ///   `binary_rhs_expr_fresh_id`, `binary_expr_fresh_id`,
  ///   `combined_binary_expr_fresh_id`, assign_rhs_expr_fresh_id`,
  ///   `assignment_stmt_fresh_id` and `for_loop_stmt_fresh_id`
  ///    are all fresh ids.
  /// - `symbol_name` must be a string that is new not used in
  ///    the program.
  ///
  /// @copydetails Mutation::IsApplicable
  bool IsApplicable(const tint::Program& program,
                    const NodeIdMap& node_id_map) const override;

  /// @copybrief Mutation::Apply
  ///
  /// This mutator transform an if statement into a for loop statement
  /// while preserving the semantics of the program. Specifically, an
  /// if statement of the format:
  ///     if (CONDITION) {... }
  ///
  /// will be transformed to
  ///
  ///     for(var i = 0; (i < 1) && (CONDITION); i = i + 1) {...}
  ///
  /// That behaves the same as the original if statement. This mutation
  /// can later be used by other mutation classes (i.e. extend/contract
  /// loops, binary expression operator mutation, etc) that may change
  /// the semantics of the program.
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
