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

#ifndef FUZZERS_TINT_AST_FUZZER_UTIL_H_
#define FUZZERS_TINT_AST_FUZZER_UTIL_H_

#include <vector>

#include "src/ast/module.h"
#include "src/ast/variable_decl_statement.h"
#include "src/program.h"
#include "src/sem/block_statement.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {
namespace util {
/// @file

/// @brief Returns all in-scope variables (including formal function parameters)
/// related to statement `curr_stmt`.
///
/// These variables are additionally filtered by applying a predicate `pred`.
///
/// @tparam Pred - a predicate that accepts a `const sem::Variable*` and returns
///     `bool`.
/// @param program - the program to look for variables in.
/// @param curr_stmt - the current statement. Everything below it is not in
///     scope.
/// @param pred - a predicate (e.g. a function pointer, functor, lambda etc) of
///     type `Pred`.
/// @return a vector of all variables that can be accessed from `curr_stmt`.
template <typename Pred>
std::vector<const sem::Variable*> GetAllVarsInScope(
    const tint::Program& program,
    const sem::Statement* curr_stmt,
    Pred&& pred) {
  std::vector<const sem::Variable*> result;

  // Walk up the hierarchy of blocks in which `curr_stmt` is contained.
  for (const auto* block = curr_stmt->Block(); block; block = block->Block()) {
    for (const auto* stmt : *block->Declaration()) {
      if (stmt == curr_stmt->Declaration()) {
        // `curr_stmt` was found. This is only possible if `block is the
        // enclosing block of `curr_stmt` since the AST nodes are not shared.
        // Because of all this, skip the iteration of the inner loop since
        // the rest of the instructions in the `block` are not visible from the
        // `curr_stmt`.
        break;
      }

      if (const auto* var_node = tint::As<ast::VariableDeclStatement>(stmt)) {
        const auto* sem_var = program.Sem().Get(var_node->variable());
        if (pred(sem_var)) {
          result.push_back(sem_var);
        }
      }
    }
  }

  // Process function parameters.
  for (const auto* param : curr_stmt->Function()->params()) {
    const auto* sem_var = program.Sem().Get(param);
    if (pred(sem_var)) {
      result.push_back(sem_var);
    }
  }

  // Global variables do not belong to any ast::BlockStatement.
  for (const auto* global_decl : program.AST().GlobalDeclarations()) {
    if (global_decl == curr_stmt->Function()) {
      // The same situation as in the previous loop. The current function has
      // been reached. If there are any variables declared below, they won't be
      // visible in this function. Thus, exit the loop.
      break;
    }

    if (const auto* global_var = tint::As<ast::Variable>(global_decl)) {
      const auto* sem_node = program.Sem().Get(global_var);
      if (pred(sem_node)) {
        result.push_back(sem_node);
      }
    }
  }

  return result;
}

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
template <typename Pred>
std::vector<ast::BinaryOp> GetValidBinaryOperators(
    const sem::Expression& lhs_sem_node,
    const sem::Expression& rhs_sem_node,
    const ast::BinaryOp& original_op) {
  // Get the types from the semantic nodes of lhs and rhs expressions.
  const sem::Type* lhs_type = lhs_sem_node.Type();
  const sem::Type* rhs_type = rhs_sem_node.Type();

  // The left hand side expression of binary expression is one of the following
  // types:
  // - boolean
  // - signed 32-bit integer
  // - unsigned 32-bit integer
  // - 32-bit float
  // - vector of booleans
  // - vector of signed 32-bit integers
  // - vector of unsigned 32-bit integers
  // - vector of 32-bit floats
  // - Matrix of 32-bit floats

  // lhs is of float matrix type.
  if (lhs_type->is_float_matrix()) {
    // If the left hand side type is matrix, operators can only be +, - and *.
    switch (original_op) {
      // When binary operator is *, rhs expression are either vector of float
      // 32, 32 bit float or float matrix, and the binary expression represents
      // linear algebra matrix-column-vector product, component-wise scaling,
      // or matrix product. In all cases, only * operator is supported so no
      // other binary operator is available for transformation.
      case ast::BinaryOp::kMultiply:
        return {};
        // The binary expression represents matrix addition and its
        // operator can only be changed to subtraction type.
      case ast::BinaryOp::kSubtract:
        return {ast::BinaryOp::kAdd};
        // The binary expression represents matrix subtraction and its
        // operator can only be changed to addition type.
      case ast::BinaryOp::kAdd:
      default:
        return {ast::BinaryOp::kSubtract};
    }
  }
  // Lhs type is either boolean or vector of booleans.
  if (lhs_type->is_bool_scalar_or_vector()) {
    // Set of valid operators applicable to both boolean scalar and boolean
    // vector.
    std::unordered_set<ast::BinaryOp> valid_ops{
        ast::BinaryOp::kLogicalOr, ast::BinaryOp::kLogicalAnd,
        ast::BinaryOp::kEqual, ast::BinaryOp::kNotEqual};

    // Boolean scalar has two additional binary operators that can be applied.
    if (!lhs_type->is_bool_vector()) {
      valid_ops.insert(ast::BinaryOp::kAnd);
      valid_ops.insert(ast::BinaryOp::kOr);
    }
    valid_ops.erase(original_op);
    return std::vector<ast::BinaryOp>(valid_ops.begin(), valid_ops.end());
  }

  // Binary expression is a mixed scalar expression, that is, of format:
  //
  // V(expr) `op` expr
  // or
  // expr `op` V(expr)
  //
  // where expr is one of float32, int32 or uint32 and V is vecN<expr>.

  // A binary expression (excluding the case where one side of the binary
  // expression is a matrix) is considered a mixed scalar expression iff
  // rhs and lhs do not have the same type.

  // The expression is a mixed expression.
  if (lhs_type != rhs_type) {
    // Mixed expression with float type do not support modulo operator.
    std::unordered_set<ast::BinaryOp> valid_mixed_expression_ops{
        ast::BinaryOp::kAdd, ast::BinaryOp::kSubtract, ast::BinaryOp::kMultiply,
        ast::BinaryOp::kDivide, ast::BinaryOp::kModulo};
    if (lhs_type->is_float_scalar() || rhs_type->is_float_scalar()) {
      valid_mixed_expression_ops.erase(ast::BinaryOp::kModulo);
    }
    valid_mixed_expression_ops.erase(original_op);
    return std::vector<ast::BinaryOp>(valid_mixed_expression_ops.begin(),
                                      valid_mixed_expression_ops.end());
  }

  // The expression is not mixed expression, i.e. rhs and lhs have the
  // same type.
  std::unordered_set<ast::BinaryOp> valid_ops{ast::BinaryOp::kAdd,
                                              ast::BinaryOp::kSubtract,
                                              ast::BinaryOp::kMultiply,
                                              ast::BinaryOp::kDivide,
                                              ast::BinaryOp::kModulo,
                                              ast::BinaryOp::kEqual,
                                              ast::BinaryOp::kNotEqual,
                                              ast::BinaryOp::kLessThan,
                                              ast::BinaryOp::kLessThanEqual,
                                              ast::BinaryOp::kGreaterThan,
                                              ast::BinaryOp::kGreaterThanEqual};

  // If lhs is neither float scalar nor float vector,
  // lhs type is either int32, vector<int32>, uint32,
  // or vector<uint32>, and then in addition support
  // bitwise binary operators.
  if (!lhs_type->is_float_scalar_or_vector()) {
    valid_ops.insert(ast::BinaryOp::kAnd);
    valid_ops.insert(ast::BinaryOp::kOr);
    valid_ops.insert(ast::BinaryOp::kXor);

    // If rhs type is unsigned integer, bitshiting
    // operators are additionally applicable.
    if (rhs_type->is_unsigned_integer_scalar()) {
      valid_ops.insert(ast::BinaryOp::kShiftLeft);
      valid_ops.insert(ast::BinaryOp::kShiftRight);
    }
  }
  return std::vector<ast::BinaryOp>(valid_ops.begin(), valid_ops.end());
}

}  // namespace util
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_UTIL_H_
