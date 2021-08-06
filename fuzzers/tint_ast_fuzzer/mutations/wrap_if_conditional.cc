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
#include "src/program_builder.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationWrapIfConditional::MutationWrapIfConditional(
    protobufs::MutationWrapIfConditional message)
    : message_(std::move(message)) {}

    MutationWrapIfConditional::MutationWrapIfConditional(
        uint32_t wrapper_fresh_id, uint32_t condition_fresh_id,
        uint32_t statement_id, bool condition) {
  message_.set_wrapper_fresh_id(wrapper_fresh_id);
  message_.set_condition_fresh_id(condition_fresh_id);
  message_.set_statement_id(statement_id);
  message_.set_condition(condition);
}

bool MutationWrapIfConditional::IsApplicable(
    const tint::Program& /*unused*/,
    const NodeIdMap& node_id_map) const {
  const auto* statement_ast_node = tint::As<ast::Statement>(
      node_id_map.GetNode(message_.statement_id()));

  if (!statement_ast_node) {
    // The statement id is invalid or it does not refer to a
    // statement type.
    return false;
  }

  // Check if the statement can be wrapped inside an if statement.
  if(!CanBeWrappedWithIf(*statement_ast_node)) {
    return false;
  }

  return true;
}

void MutationWrapIfConditional::Apply(
    const NodeIdMap& node_id_map,
    tint::CloneContext* clone_context,
    NodeIdMap* new_node_id_map) const {
  const auto* statement_node = tint::As<ast::Statement>(
      node_id_map.GetNode(message_.statement_id()));

  // Create a clone of the original statement node.
  const auto* cloned_statement_node = clone_context->Clone(statement_node);

  // Create a boolean expression from the given boolean value.
  auto* condition_expr = clone_context->dst->Expr(message_.condition());

  // Create a new if statement with given condition and statement body.
  auto* replacement_if_statement = clone_context->dst->If(condition_expr,
                                                   cloned_statement_node);

  clone_context->Replace(statement_node, replacement_if_statement);

  // Statement node preserves the original id.
  new_node_id_map->Add(cloned_statement_node, message_.statement_id());
  new_node_id_map->Add(replacement_if_statement, message_.wrapper_fresh_id());
  new_node_id_map->Add(condition_expr, message_.condition_fresh_id());
}

protobufs::Mutation MutationWrapIfConditional::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_wrap_if_conditional() = message_;
  return mutation;
}

bool MutationWrapIfConditional::CanBeWrappedWithIf(const ast::Statement& statement_node) {
  const char* statement_name = statement_node.Name();
  // Set of invalid statements to wrap if conditional with.
  std::unordered_set<const char*> invalid_statements {"variable declaration", "break statement","case statement",
                                                "continue statement", "else statement",
                                                "fallthrough statement", "return statement"};
  return !invalid_statements.count(statement_name);
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
