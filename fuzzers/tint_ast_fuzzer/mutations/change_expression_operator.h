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
  /// @param statement_id - the id of the expression which want to change its
  /// operator.
  /// @param new_binary_op - a new binary operator that we want to change to.
  MutationChangeExpressionOperator(uint32_t expression_id,
                                   ast::BinaryOp new_binary_op);

  /// @copybrief Mutation::IsApplicable
  ///
  /// The mutation is applicable if and only if:
  /// - `expression_id` is an id of an `ast::Expression`, that references
  ///   a valid binary expression. lhs and rhs must be the same type.
  /// - `new_binary_op` is a valid binary operator of type`ast::BinaryOp`
  ///   to the target expression such that the type of the expression is
  ///   preserved with the new binary operator. The new binary operator
  ///   may not be of type `%` or `/`.

  /// @copydetails Mutation::IsApplicable
  bool IsApplicable(const tint::Program& program,
                    const NodeIdMap& node_id_map) const override;

  /// @copybrief Mutation::Apply
  ///
  /// Replaces the binary operator of a binary expression with `expression_id`
  /// with a new binary operator specified by `new_binary_op. The modified
  /// expression preserves the same type as the original expression.
  ///
  /// @copydetails Mutation::Apply
  void Apply(const NodeIdMap& node_id_map,
             tint::CloneContext* clone_context,
             NodeIdMap* new_node_id_map) const override;

  protobufs::Mutation ToMessage() const override;

  static bool IsValidArithmeticType(ast::BinaryOp op) {
    switch (op) {
      case ast::BinaryOp::kAdd:
      case ast::BinaryOp::kSubtract:
      case ast::BinaryOp::kMultiply:
      case ast::BinaryOp::kDivide:
      case ast::BinaryOp::kModulo:
        return true;
      default:
        return false;
    }
  }

  static bool IsValidComparisonType(ast::BinaryOp op) {
    switch (op) {
      case ast::BinaryOp::kEqual:
      case ast::BinaryOp::kNotEqual:
      case ast::BinaryOp::kLessThan:
      case ast::BinaryOp::kLessThanEqual:
      case ast::BinaryOp::kGreaterThan:
      case ast::BinaryOp::kGreaterThanEqual:
        return true;
      default:
        return false;
    }
  }

  static bool IsValidBitwiseType(ast::BinaryOp op) {
    switch (op) {
      case ast::BinaryOp::kAnd:
      case ast::BinaryOp::kOr:
      case ast::BinaryOp::kXor:
        return true;
      default:
        return false;
    }
  }

  static bool IsValidBitshiftType(ast::BinaryOp op) {
    switch (op) {
      case ast::BinaryOp::kShiftLeft:
      case ast::BinaryOp::kShiftRight:
        return true;
      default:
        return false;
    }
  }

  // Return possible binary expression operators that have the same type as
  // the operator of the given expression
  static std::vector<ast::BinaryOp> getValidOps(
      const ast::BinaryExpression* expr) {
    if (expr->IsArithmetic()) {
      return std::vector<ast::BinaryOp>{
          ast::BinaryOp::kAdd, ast::BinaryOp::kSubtract,
          ast::BinaryOp::kMultiply, ast::BinaryOp::kDivide,
          ast::BinaryOp::kModulo};
    } else if (expr->IsComparison()) {
      return std::vector<ast::BinaryOp>{
          ast::BinaryOp::kEqual,       ast::BinaryOp::kNotEqual,
          ast::BinaryOp::kLessThan,    ast::BinaryOp::kLessThanEqual,
          ast::BinaryOp::kGreaterThan, ast::BinaryOp::kGreaterThanEqual};
    } else if (expr->IsBitwise()) {
      return std::vector<ast::BinaryOp>{ast::BinaryOp::kAnd, ast::BinaryOp::kOr,
                                        ast::BinaryOp::kXor};
    }
    // Expr is of bit shifting type.
    return std::vector<ast::BinaryOp>{ast::BinaryOp::kShiftLeft,
                                      ast::BinaryOp::kShiftRight};
  }

 private:
  protobufs::MutationChangeExpressionOperator message_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_MUTATIONS_CHANGE_EXPRESSION_OPERATOR_H_
