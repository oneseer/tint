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

#include "fuzzers/tint_ast_fuzzer/mutations/wrap_if_conditional.h"

#include <utility>

#include "fuzzers/tint_ast_fuzzer/util.h"
#include "src/ast/continue_statement.h"
#include "src/ast/discard_statement.h"
#include "src/ast/fallthrough_statement.h"
#include "src/program_builder.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationWrapIfConditional::MutationWrapIfConditional(
    protobufs::MutationWrapIfConditional message)
    : message_(std::move(message)) {}

MutationWrapIfConditional::MutationWrapIfConditional(
    uint32_t wrapper_fresh_id,
    uint32_t condition_fresh_id,
    uint32_t body_fresh_id,
    uint32_t statement_id,
    bool condition) {
  message_.set_wrapper_fresh_id(wrapper_fresh_id);
  message_.set_condition_fresh_id(condition_fresh_id);
  message_.set_body_fresh_id(body_fresh_id);
  message_.set_statement_id(statement_id);
  message_.set_condition(condition);
}

bool MutationWrapIfConditional::IsApplicable(
    const tint::Program& /*unused*/,
    const NodeIdMap& node_id_map) const {
  auto* statement_node = node_id_map.GetNode(message_.statement_id());

  // Check fresh ids are indeed fresh.
  if (!node_id_map.IdIsFreshAndValid(message_.condition_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(message_.wrapper_fresh_id()) ||
      !node_id_map.IdIsFreshAndValid(message_.body_fresh_id())) {
    return false;
  }

  if (!tint::Is<ast::Statement>(statement_node)) {
    // The statement id is invalid or it does not refer to a
    // statement type.
    return false;
  }

  // Check if the statement can be wrapped inside an if statement.
  if (!CanBeWrappedWithIf(statement_node)) {
    return false;
  }

  return true;
}

void MutationWrapIfConditional::Apply(const NodeIdMap& node_id_map,
                                      tint::CloneContext* clone_context,
                                      NodeIdMap* new_node_id_map) const {
  auto* statement_node =
      tint::As<ast::Statement>(node_id_map.GetNode(message_.statement_id()));

  auto* clone_statement = clone_context->Clone(statement_node);

  // Create a boolean expression from the given boolean value.
  auto* condition_expr = clone_context->dst->Expr(message_.condition());

  if (statement_node->Is<ast::BlockStatement>()) {
    // If the target node is a block statement, the created if
    // statement will take the block statement as the body and
    // replace the block statement. A new block statement will
    // wrap outside of the created if statement.
    // This is to prevent situations where the block statement
    // is the body section of statements like if or for loop
    // statement, in which the if statement, which cannot be
    // casted as block statement, will replace the
    // block statement and cause the program to crash on runtime.

    // Create a new if statement with given condition and the content
    // of the original block statement as the body.
    auto* replacement_if_statement = clone_context->dst->If(
        condition_expr, clone_statement->As<ast::BlockStatement>());

    auto* block_statement_node =
        clone_context->dst->Block(ast::StatementList{replacement_if_statement});

    clone_context->Replace(statement_node, block_statement_node);

    // If the statement node is a block statement, `wrapper_fresh_id` will be
    // assigned to the outside block statement, `body_fresh_id` will be assigned
    // to the created if statement node. The body section of if statement will
    // hold the id of the original statement.
    new_node_id_map->Add(block_statement_node, message_.wrapper_fresh_id());
    new_node_id_map->Add(condition_expr, message_.condition_fresh_id());
    new_node_id_map->Add(replacement_if_statement, message_.body_fresh_id());
  } else {
    // Create a block statement from the cloned statement node.
    auto* block_statement_node =
        clone_context->dst->Block(ast::StatementList{clone_statement});

    // Create a new if statement with given condition and statement body.
    auto* replacement_if_statement =
        clone_context->dst->If(condition_expr, block_statement_node);

    clone_context->Replace(statement_node, replacement_if_statement);

    // Add id for condition expression and if statement to node_id_map.
    new_node_id_map->Add(replacement_if_statement, message_.wrapper_fresh_id());
    new_node_id_map->Add(condition_expr, message_.condition_fresh_id());
    new_node_id_map->Add(block_statement_node, message_.body_fresh_id());
  }
}

protobufs::Mutation MutationWrapIfConditional::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_wrap_if_conditional() = message_;
  return mutation;
}

bool MutationWrapIfConditional::CanBeWrappedWithIf(ast::Node* node) {
  if (node->Is<ast::VariableDeclStatement>()) {
    return false;
  }

  if (node->Is<ast::BreakStatement>()) {
    return false;
  }

  if (node->Is<ast::DiscardStatement>()) {
    return false;
  }

  if (node->Is<ast::CaseStatement>()) {
    return false;
  }

  if (node->Is<ast::ContinueStatement>()) {
    return false;
  }

  if (node->Is<ast::ElseStatement>()) {
    return false;
  }

  if (node->Is<ast::ReturnStatement>()) {
    return false;
  }

  if (node->Is<ast::FallthroughStatement>()) {
    return false;
  }

  return true;
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
