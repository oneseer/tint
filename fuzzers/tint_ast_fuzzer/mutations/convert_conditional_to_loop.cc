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

#include "fuzzers/tint_ast_fuzzer/mutations/convert_conditional_to_loop.h"

#include <utility>
#include <vector>

#include "src/program_builder.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationConvertConditionalToLoop::MutationConvertConditionalToLoop(
    protobufs::MutationConvertConditionalToLoop message)
    : message_(std::move(message)) {}

MutationConvertConditionalToLoop::MutationConvertConditionalToLoop(
    uint32_t statement_id,
    uint32_t variable_fresh_id,
    uint32_t variable_constructor_fresh_id,
    uint32_t variable_stmt_fresh_id,
    uint32_t binary_rhs_expr_fresh_id,
    uint32_t binary_expr_fresh_id,
    uint32_t combined_binary_expr_fresh_id,
    uint32_t assign_rhs_expr_fresh_id,
    uint32_t assignment_stmt_fresh_id,
    uint32_t for_loop_stmt_fresh_id) {
  message_.set_statement_id(statement_id);
  message_.set_variable_fresh_id(variable_fresh_id);
  message_.set_variable_constructor_fresh_id(variable_constructor_fresh_id);
  message_.set_variable_stmt_fresh_id(variable_stmt_fresh_id);
  message_.set_binary_rhs_expr_fresh_id(binary_rhs_expr_fresh_id);
  message_.set_binary_expr_fresh_id(binary_expr_fresh_id);
  message_.set_combined_binary_expr_fresh_id(combined_binary_expr_fresh_id);
  message_.set_assign_rhs_expr_fresh_id(assign_rhs_expr_fresh_id);
  message_.set_assignment_stmt_fresh_id(assignment_stmt_fresh_id);
  message_.set_for_loop_stmt_fresh_id(for_loop_stmt_fresh_id);
}

bool MutationConvertConditionalToLoop::IsApplicable(
    const tint::Program& /*unused*/,
    const NodeIdMap& node_id_map) const {
  // Check if all ids are fresh and non-zero.
  if (!node_id_map.IdIsFreshAndValid(message_.variable_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(
          message_.variable_constructor_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(message_.variable_stmt_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(message_.binary_rhs_expr_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(message_.binary_expr_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(
          message_.combined_binary_expr_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(
          message_.combined_binary_expr_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(message_.assign_rhs_expr_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(message_.assignment_stmt_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(message_.for_loop_stmt_fresh_id())) {
    return false;
  }

  const auto* if_statement_node =
      tint::As<ast::IfStatement>(node_id_map.GetNode(message_.statement_id()));

  if (!if_statement_node) {
    // Either the node is not present with the given id or
    // the node is not a valid if statement.
    return false;
  }

  // The if statement cannot have an else statement part.
  if (!if_statement_node->else_statements().empty()) {
    return false;
  }

  return true;
}

void MutationConvertConditionalToLoop::Apply(const NodeIdMap& node_id_map,
                                             tint::CloneContext* clone_context,
                                             NodeIdMap* /*unused*/) const {
  ast::IfStatement* if_statement_node =
      tint::As<ast::IfStatement>(node_id_map.GetNode(message_.statement_id()));

  // Expression of the rhs value of the variable declaration statement: var i =
  // 0.
  ast::Expression* variable_value = clone_context->dst->Expr(0);

  // Create a variable i with the value 0.
  ast::Variable* variable = clone_context->dst->Var(
      "i", clone_context->dst->ty.i32(), variable_value);

  ast::IdentifierExpression* identifier_expr =
      clone_context->dst->Expr(variable);

  // Create `var i = 0` variable declaration statement that is used as the
  // initializer.
  ast::VariableDeclStatement* initializer = clone_context->dst->Decl(variable);

  // Literal expression with value of 1.
  ast::Expression* one_expr = clone_context->dst->Expr(1);

  // Create the binary expression: i < 1.
  ast::BinaryExpression* condition1 =
      clone_context->dst->create<ast::BinaryExpression>(
          ast::BinaryOp::kLessThan, identifier_expr, one_expr);

  // Create a binary expression with the original condition of the if statement:
  // (i < 1) && (CONDITION) that serves as the condition of the for loop
  // statement.
  ast::BinaryExpression* combined_condition =
      clone_context->dst->create<ast::BinaryExpression>(
          ast::BinaryOp::kAnd, condition1, if_statement_node->condition());

  // Create a binary expression of the right hand side of the assignment
  // statement: i + 1.
  //  ast::BinaryExpression* assignment_rhs = clone_context->dst->Add(
  //      clone_context->Clone(variable->constructor()), one_expr);
  auto* assignment_rhs = clone_context->dst->Expr(1);

  // Create the assignment statement: i = i + 1 that serves as the conditioning
  // of the for statement.
  ast::AssignmentStatement* continuing =
      clone_context->dst->create<ast::AssignmentStatement>(identifier_expr,
                                                           assignment_rhs);

  // Create the for loop statement:  for(var i = 0; (i < 1) && (CONDITION); i =
  // i + 1) {...} that that replaces the if statement.
  ast::ForLoopStatement* for_replacement_node = clone_context->dst->For(
      initializer, combined_condition, continuing, if_statement_node->body());
  clone_context->Replace(if_statement_node, for_replacement_node);

  // Update node_id_map.
  //  new_node_id_map->Add(variable_value,
  //  message_.variable_constructor_fresh_id()); new_node_id_map->Add(variable,
  //  message_.variable_fresh_id()); new_node_id_map->Add(initializer,
  //  message_.variable_stmt_fresh_id()); new_node_id_map->Add(one_expr,
  //  message_.binary_rhs_expr_fresh_id()); new_node_id_map->Add(condition1,
  //  message_.binary_expr_fresh_id()); new_node_id_map->Add(combined_condition,
  //  message_.combined_binary_expr_fresh_id());
  //  new_node_id_map->Add(assignment_rhs, message_.assign_rhs_expr_fresh_id());
  //  new_node_id_map->Add(continuing, message_.assignment_stmt_fresh_id());
  //  new_node_id_map->Add(for_replacement_node,
  //  message_.for_loop_stmt_fresh_id());
}

protobufs::Mutation MutationConvertConditionalToLoop::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_convert_conditional_to_loop() = message_;
  return mutation;
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
