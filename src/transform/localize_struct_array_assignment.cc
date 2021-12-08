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

#include "src/transform/localize_struct_array_assignment.h"

#include <unordered_map>
#include <utility>

#include "src/ast/assignment_statement.h"
#include "src/ast/traverse_expressions.h"
#include "src/utils/scoped_assignment.h"

#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/call.h"
#include "src/sem/expression.h"
#include "src/sem/statement.h"
#include "src/sem/type_constructor.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::LocalizeStructArrayAssignment);

namespace tint {
namespace transform {

/// Private implementation of LocalizeStructArrayAssignment transform
class LocalizeStructArrayAssignment::Impl {
 private:
  CloneContext& ctx;
  ProgramBuilder& b;

  /// Returns true if member access expression is to a struct of fixed-size
  /// array
  bool IsStructArrayAccess(const ast::MemberAccessorExpression* ma) {
    if (auto* str =
            ctx.src->TypeOf(ma->structure)->UnwrapRef()->As<sem::Struct>()) {
      // Is the rhs of the access an array?
      if (auto* member = str->FindMember(ma->member->symbol)) {
        if (auto* a = member->Type()->As<sem::Array>()) {
          // Skip run-time arrays as we cannot create a local copy of these.
          // In any case, these will be transformed by DecomposeMemmoryAccess.
          if (!a->IsRuntimeSized()) {
            return true;
          }
        }
      }
    }
    return false;
  }

  /// Returns true if `assign_stmt` is an assignment to a dynamically-indexed
  /// fixed-size array in a struct
  bool IsStructArrayAssignment(const ast::AssignmentStatement* assign_stmt) {
    bool result = false;
    ast::TraverseExpressions(
        assign_stmt->lhs, ctx.dst->Diagnostics(),
        [&](const ast::IndexAccessorExpression* ia) {
          // Indexing using a runtime value?
          auto* idx_sem = ctx.src->Sem().Get(ia->index);
          if (!idx_sem->ConstantValue().IsValid()) {
            // Indexing a member access expr?
            if (auto* ma = ia->object->As<ast::MemberAccessorExpression>()) {
              if (IsStructArrayAccess(ma)) {
                result = true;
                return ast::TraverseAction::Stop;
              }
            }
          }
          return ast::TraverseAction::Descend;
        });

    return result;
  }

  /// Returns the originating variable of the lhs of the assignment statement
  const sem::Variable* GetOriginatingVariable(
      const ast::AssignmentStatement* assign_stmt) {
    // Get first IdentifierExpr from lhs of assigment, which should resolve to
    // the originating variable of the assignment.
    // TODO(amaiorano): do this in the Resolver, setting the originating
    // variable on sem::Expression.
    const ast::IdentifierExpression* ident = nullptr;
    ast::TraverseExpressions(assign_stmt->lhs, ctx.dst->Diagnostics(),
                             [&](const ast::IdentifierExpression* id) {
                               ident = id;
                               return ast::TraverseAction::Stop;
                             });
    auto* sem_var_user = ctx.src->Sem().Get<sem::VariableUser>(ident);
    TINT_ASSERT(Transform, sem_var_user);
    return sem_var_user->Variable();
  }

  /// Returns true of the assignment statement is an assignment to a
  /// "shader-local" variable - that is, private global or function local.
  bool IsAssignmentToShaderLocalVariable(
      const ast::AssignmentStatement* assign_stmt) {
    auto* var = GetOriginatingVariable(assign_stmt);
    if (var->Is<sem::GlobalVariable>()) {
      if (var->StorageClass() == ast::StorageClass::kPrivate) {
        return true;
      }
    } else if (var->Is<sem::LocalVariable>()) {
      return true;
    }
    return false;
  }

 public:
  /// Constructor
  /// @param ctx_in the CloneContext primed with the input program and
  /// ProgramBuilder
  explicit Impl(CloneContext& ctx_in) : ctx(ctx_in), b(*ctx_in.dst) {}

  /// Runs the transform
  void Run() {
    struct State {
      bool process_nested_nodes = false;
      ast::StatementList insert_before_stmts;
      ast::StatementList insert_after_stmts;
    } s;

    ctx.ReplaceAll([&](const ast::AssignmentStatement* assign_stmt)
                       -> const ast::Statement* {
      if (!(IsStructArrayAssignment(assign_stmt) &&
            IsAssignmentToShaderLocalVariable(assign_stmt))) {
        return nullptr;
      }

      // Reset shared state for this assignment statement
      s = State{};

      const ast::Expression* new_lhs = nullptr;
      {
        TINT_SCOPED_ASSIGNMENT(s.process_nested_nodes, true);
        new_lhs = ctx.Clone(assign_stmt->lhs);
      }

      auto* new_assign_stmt = b.Assign(new_lhs, ctx.Clone(assign_stmt->rhs));

      // Combine insert_before_stmts + new_assign_stmt + insert_after_stmts into
      // a block and return it
      ast::StatementList stmts = std::move(s.insert_before_stmts);
      stmts.reserve(1 + s.insert_after_stmts.size());
      stmts.emplace_back(new_assign_stmt);
      stmts.insert(stmts.end(), s.insert_after_stmts.begin(),
                   s.insert_after_stmts.end());

      return b.Block(std::move(stmts));
    });

    ctx.ReplaceAll([&](const ast::IndexAccessorExpression* index_access)
                       -> const ast::Expression* {
      if (!s.process_nested_nodes) {
        return nullptr;
      }

      // Indexing a member access expr?
      auto* mem_access =
          index_access->object->As<ast::MemberAccessorExpression>();
      if (!mem_access) {
        return nullptr;
      }

      // And that member access is indexing a valid array?
      if (!IsStructArrayAccess(mem_access)) {
        return nullptr;
      }

      // Process any nested IndexAccessorExpressions
      mem_access = ctx.Clone(mem_access);

      // Store the address of the member access into a let as we need to read
      // the value twice e.g. let tint_symbol = &(s.a1);
      auto mem_access_ptr = b.Sym();
      s.insert_before_stmts.push_back(
          b.Decl(b.Const(mem_access_ptr, nullptr, b.AddressOf(mem_access))));

      // Disable further transforms when cloning
      TINT_SCOPED_ASSIGNMENT(s.process_nested_nodes, false);

      // Copy entire array out of struct into local temp var
      // e.g. var tint_symbol_1 = *(tint_symbol);
      auto tmp_var = b.Sym();
      s.insert_before_stmts.push_back(
          b.Decl(b.Var(tmp_var, nullptr, b.Deref(mem_access_ptr))));

      // Replace input index_access with a clone of itself, but with it's
      // .object replaced by the new temp var. This is returned from this
      // function to modify the original assignment sment. e.g.
      // tint_symbol_1[uniforms.i]
      auto* new_index_access =
          b.IndexAccessor(tmp_var, ctx.Clone(index_access->index));

      // Assign temp var back to array
      // e.g. *(tint_symbol) = tint_symbol_1;
      auto* assign_rhs_to_temp = b.Assign(b.Deref(mem_access_ptr), tmp_var);
      s.insert_after_stmts.insert(s.insert_after_stmts.begin(),
                                  assign_rhs_to_temp);  // push_front

      return new_index_access;
    });

    ctx.Clone();
  }
};

LocalizeStructArrayAssignment::LocalizeStructArrayAssignment() = default;

LocalizeStructArrayAssignment::~LocalizeStructArrayAssignment() = default;

void LocalizeStructArrayAssignment::Run(CloneContext& ctx,
                                        const DataMap&,
                                        DataMap&) {
  Impl impl(ctx);
  impl.Run();
}
}  // namespace transform
}  // namespace tint
