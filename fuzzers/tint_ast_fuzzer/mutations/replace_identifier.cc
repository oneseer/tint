// Copyright 2021 Vasyl Teliman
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

#include "fuzzers/tint_ast_fuzzer/mutations/replace_identifier.h"

#include "src/sem/statement.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

MutationReplaceIdentifier::MutationReplaceIdentifier(
    protobufs::MutationReplaceIdentifier message)
    : message_(std::move(message)) {}

MutationReplaceIdentifier::MutationReplaceIdentifier(
    uint32_t use_id, uint32_t replacement_id) {
  message_.set_use_id(use_id);
  message_.set_replacement_id(replacement_id);
}

bool MutationReplaceIdentifier::IsApplicable(
    const tint::Program& program, const NodeIdMap& node_id_map) const {
  const auto* use_node = node_id_map.GetNode(message_.use_id());
  if (!use_node || !tint::Is<ast::Expression>(use_node)) {
    // Check that `use_id` is valid and the node is an expression.
    return false;
  }

  const auto* sem_expr = program.Sem().Get(tint::As<ast::Expression>(use_node));
  assert(sem_expr && "Semantic information is not present for an AST node");

  const auto* var_user = tint::As<sem::VariableUser>(sem_expr);
  if (!var_user) {
    // We can only replace usages of other variables.
    return false;
  }

  const auto* replacement_node =
      node_id_map.GetNode(message_.replacement_id());
  if (!replacement_node) {
    // `replacement_id` is invalid.
    return false;
  }

  const auto* ast_var = tint::As<ast::Variable>(replacement_node);
  if (!ast_var) {
    // The replacement node must be a variable.
    return false;
  }

  const auto* sem_replacement_var = program.Sem().Get(ast_var);
  assert(sem_replacement_var && "No semantic information for an AST variable");

  assert(sem_replacement_var != var_user->Variable() &&
         "No point in replacing a variable with itself");
  return CanReplaceVariableUse(var_user, sem_replacement_var);
}

void MutationReplaceIdentifier::Apply(
    const NodeIdMap& node_id_map, tint::CloneContext* clone_context,
    NodeIdMap* new_node_id_map) const {
  const auto* use_node = node_id_map.GetNode(message_.use_id());
  const auto* replacement_var = tint::As<ast::Variable>(
      node_id_map.GetNode(message_.replacement_id()));

  auto* cloned_replacement =
      clone_context->dst->Expr(use_node->source(), replacement_var->symbol());
  clone_context->Replace(use_node, cloned_replacement);
  new_node_id_map->Add(cloned_replacement, message_.replacement_id());
}

bool MutationReplaceIdentifier::CanReplaceVariableUse(
    const sem::VariableUser* user, const sem::Variable* replacement) {
  if (!user->Type()->is_scalar()) {
    // We support only scalars for now.
    return false;
  }

  if (user->Type() != replacement->Type()) {
    // Check that the replacement has the same type.
    return false;
  }

  // Check that we don't attempt to modify `replacement` if it's a constant.
  bool is_writing = false;
  if (const auto* assign_stmt =
          tint::As<ast::AssignmentStatement>(user->Stmt()->Declaration())) {
    is_writing = assign_stmt->lhs() == user->Declaration();
  }

  if (is_writing) {
    if (replacement->Declaration()->is_const()) {
      // `replacement` is either a `let` or a function parameter - either way we
      // can't modify it.
      return false;
    }

    // TODO(review): Should the pipeline consts be handled here?

    if (replacement->StorageClass() == ast::StorageClass::kUniform) {
      // Uniform variables are immutable.
      return false;
    }

    if (replacement->AccessControl() == ast::AccessControl::kReadOnly) {
      // Can't modify a read-only variable.
      return false;
    }
  } else if (replacement->AccessControl() == ast::AccessControl::kWriteOnly) {
    // Can't read from the write-only variable.
    return false;
  }

  return true;
}

protobufs::Mutation MutationReplaceIdentifier::ToMessage() const {
  protobufs::Mutation mutation;
  *mutation.mutable_replace_identifier() = message_;
  return mutation;
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
