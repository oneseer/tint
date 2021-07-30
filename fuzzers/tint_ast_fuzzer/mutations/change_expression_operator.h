<<<<<<< HEAD   (5209a8 tools: Add roll-release)
=======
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

#ifndef FUZZERS_TINT_AST_FUZZER_MUTATIONS_CHANGE_EXPRESSION_OPERATOR_H_
#define FUZZERS_TINT_AST_FUZZER_MUTATIONS_CHANGE_EXPRESSION_OPERATOR_H_

#include "fuzzers/tint_ast_fuzzer/mutation.h"

#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

/// @see MutationDuplicateStatement::Apply
class MutationChangeExpressionOperator : public Mutation {
 public:
  /// @brief Constructs an instance of this mutation from a protobuf message.
  /// @param message - protobuf message
  explicit MutationChangeExpressionOperator(
      protobufs::MutationChangeExpressionOperator message);

  /// @brief Constructor.
  /// @param expression_id - the id of the `ast::BinaryExpression` instance
  /// to change its operator.
  /// @param new_binary_op - A new binary operator for the binary expression
  /// specified by `expression_id`.
  MutationChangeExpressionOperator(uint32_t expression_id,
                                   ast::BinaryOp new_binary_op);

  /// @copybrief Mutation::IsApplicable
  ///
  /// The mutation is applicable if and only if:
  /// - `expression_id` is an id of an `ast::BinaryExpression`, that references
  ///   a valid binary expression. lhs and rhs must be the same type.
  /// - `new_binary_op` is a valid binary operator of type `ast::BinaryOp`
  ///   to the target expression such that the type of the expression is
  ///   preserved with the new binary operator.
  ///
  /// @copydetails Mutation::IsApplicable
  bool IsApplicable(const tint::Program& program,
                    const NodeIdMap& node_id_map) const override;

  /// @copybrief Mutation::Apply
  ///
  /// Replaces the binary operator of a binary expression with `expression_id`
  /// with a new binary operator specified by `new_binary_op'. The modified
  /// expression preserves the same type as the original expression.
  ///
  /// @copydetails Mutation::Apply
  void Apply(const NodeIdMap& node_id_map,
             tint::CloneContext* clone_context,
             NodeIdMap* new_node_id_map) const override;

  protobufs::Mutation ToMessage() const override;

  /// Return a list of all valid binary expression operators that are
  /// allowed given the semantics of left hand side and right hand side
  /// expressions and current operator.
  /// @param lhs_sem_node - A `sem::Expression` instance that represents
  /// the semantic information of the left hand side expression of the
  /// binary expression.
  /// @param rhs_sem_node - A `sem::Expression` instance that represents
  /// the semantic information of the right hand side expression of the
  /// binary expression.
  /// @param original_op - A `ast::BinaryOp` instance that represents
  /// the original operator the expression has.
  /// @return a list of binary operators allowed for the given binary
  /// expression.
  static std::vector<ast::BinaryOp> GetValidBinaryOperators(
      const sem::Expression& lhs_sem_node,
      const sem::Expression& rhs_sem_node,
      const ast::BinaryOp& original_op);

 private:
  protobufs::MutationChangeExpressionOperator message_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_MUTATIONS_CHANGE_EXPRESSION_OPERATOR_H_
>>>>>>> CHANGE (ba9140 Implement change expression operator)
