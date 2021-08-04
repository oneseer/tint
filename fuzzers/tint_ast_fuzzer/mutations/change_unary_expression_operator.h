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

#ifndef FUZZERS_TINT_AST_FUZZER_MUTATIONS_CHANGE_UNARY_EXPRESSION_OPERATOR_H_
#define FUZZERS_TINT_AST_FUZZER_MUTATIONS_CHANGE_UNARY_EXPRESSION_OPERATOR_H_

#include "fuzzers/tint_ast_fuzzer/mutation.h"

#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

/// @see MutationChangeUnaryExpressionOperator::Apply
class MutationChangeUnaryExpressionOperator : public Mutation {
 public:
  /// @brief Constructs an instance of this mutation from a protobuf message.
  /// @param message - protobuf message
  explicit MutationChangeUnaryExpressionOperator(
      protobufs::MutationChangeUnaryExpressionOperator message);

  /// @brief Constructor.
  /// @param expression_id - the id of the `ast::UnaryOpExpression` instance
  /// to change its operator.
  /// @param new_unary_op - A new Unary operator for the unary expression
  /// specified by `expression_id`.
  MutationChangeUnaryExpressionOperator(uint32_t expression_id,
                                        ast::UnaryOp new_unary_op);

  /// @copybrief Mutation::IsApplicable
  ///
  /// The mutation is applicable if and only if:
  /// - `expression_id` is an id of an `ast::UnaryOpExpression`, that references
  ///   a valid unary expression.
  /// - `new_unary_op` is a valid unary operator of type `ast::UnaryOp`
  ///   to the target expression.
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

  /// Return a list of all valid unary op expression operators that are
  /// allowed given the type of the expression.
  /// @param expr_type - A `sem::Type` instance that represents
  /// the type information of the expression.
  /// @return a list of unary operators allowed for the given expr type.
  static std::vector<ast::UnaryOp> GetValidUnaryOperators(
      const sem::Type& expr_type);

 private:
  protobufs::MutationChangeUnaryExpressionOperator message_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_MUTATIONS_CHANGE_UNARY_EXPRESSION_OPERATOR_H_
