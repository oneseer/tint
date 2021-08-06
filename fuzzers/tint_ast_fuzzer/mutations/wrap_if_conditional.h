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

#ifndef FUZZERS_TINT_AST_FUZZER_MUTATIONS_WRAP_IF_CONDITIONAL_H_
#define FUZZERS_TINT_AST_FUZZER_MUTATIONS_WRAP_IF_CONDITIONAL_H_

#include "fuzzers/tint_ast_fuzzer/mutation.h"

#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

/// @see MutationWrapIfConditional::Apply
class MutationWrapIfConditional : public Mutation {
 public:
  /// @brief Constructs an instance of this mutation from a protobuf message.
  /// @param message - protobuf message
  explicit MutationWrapIfConditional(
      protobufs::MutationWrapIfConditional message);

  /// @brief Constructor.
  /// @param wrapper_fresh_id - a fresh id that is assigned to the if statement.
  /// @param condition_fresh_id - a fresh id that is assigned to the boolean
  /// condition.
  /// @param statement_id - the id of the `ast::Statement` instance to wrap
  /// if condition with.
  /// @param condition - a boolean condition that is used by the if statement.
  MutationWrapIfConditional(uint32_t wrapper_fresh_id, uint32_t condition_fresh_id,
                            uint32_t statement_id, bool condition);

  /// @copybrief Mutation::IsApplicable
  ///
  /// The mutation is applicable iff:
  /// - both `wrapper_fresh_id` and `condition_fresh_id` are indeed valid
  ///   and fresh.
  /// - `statement_id` is an id of an `ast::Statement`, that references
  ///   a valid statement.
  /// - `statement_id` may not be with the type of variable declaration
  ///   which might become inaccessible with the if condition wrapper.
  /// - `statement_id` may not be of types that cannot be wrapped with
  ///   if condition or cannot be wrapped with if condition alone. Such
  ///   type of statements include: break, continue, fallthrough, else,
  ///   case and return.
  ///
  /// @copydetails Mutation::IsApplicable
  bool IsApplicable(const tint::Program& program,
                    const NodeIdMap& node_id_map) const override;

  /// @copybrief Mutation::Apply
  ///
  /// Wrap a statement with if statement with specified boolean condition.
  /// `node_id_map` is updated with two fresh ids that are assigned to the
  /// added if statement and boolean literal.
  ///
  /// @copydetails Mutation::Apply
  void Apply(const NodeIdMap& node_id_map,
             tint::CloneContext* clone_context,
             NodeIdMap* new_node_id_map) const override;

  protobufs::Mutation ToMessage() const override;

  /// Return a list of all valid unary op expression operators that are
  /// allowed given the type of the expression.
  /// @param statement_node - an `ast::Statement` instance representing
  /// the statement that need to be checked whether it is valid.
  /// @return true if the statement can be wrapped in an if statement.
  /// @return false otherwise.
  static bool CanBeWrappedWithIf(const ast::Statement& statement_node);

 private:
  protobufs::MutationWrapIfConditional message_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_MUTATIONS_WRAP_IF_CONDITIONAL_H_
