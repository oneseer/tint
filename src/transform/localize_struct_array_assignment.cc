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

LocalizeStructArrayAssignment::LocalizeStructArrayAssignment() = default;

LocalizeStructArrayAssignment::~LocalizeStructArrayAssignment() = default;

void LocalizeStructArrayAssignment::Run(CloneContext& ctx,
                                        const DataMap&,
                                        DataMap&) {
  // Transform will turn:
  //     s.a1[uniforms.i].a2[uniforms.j] = v
  // into:
  //     var temp1 : array<S1, 8> = s.a1;
  //     var temp2 : array<InnerS, 8> = temp1[uniforms.i].a2;
  //     temp2[uniforms.j] = v;
  //     temp1[uniforms.i].a2 = temp2;
  //     s.a1 = temp1;

  // Returns type of expression in src
  auto type_of = [&](auto& e) { return ctx.src->TypeOf(e); };

  // Returns true if assignment's AST contains at least one of:
  // IndexAccessorExpr
  //    object
  //        MemberAccessorExpr
  //            structure -> is a struct
  //            member -> is an array
  auto is_struct_array_assignment =
      [&](const ast::AssignmentStatement* assign_stmt) -> bool {
    bool result = false;
    ast::TraverseExpressions<ast::TraverseOrder::LeftToRight>(
        assign_stmt->lhs, ctx.dst->Diagnostics(),
        [&](const ast::IndexAccessorExpression* ia) {
          // Indexing a member access expr?
          if (auto* ma = ia->object->As<ast::MemberAccessorExpression>()) {
            if (ma) {
              // Is lhs of the access a struct?
              if (auto* str =
                      type_of(ma->structure)->UnwrapRef()->As<sem::Struct>()) {
                // Is the rhs of the access an array?
                if (auto* member = str->FindMember(ma->member->symbol)) {
                  if (member->Type()->Is<sem::Array>()) {
                    result = true;
                    return ast::TraverseAction::Stop;
                  }
                }
              }
            }
          }
          return ast::TraverseAction::Descend;
        });
    return result;
  };

  bool process_nested_nodes = false;
  ast::StatementList insert_before_stmts;
  ast::StatementList insert_after_stmts;

  ctx.ReplaceAll([&](const ast::AssignmentStatement* assign_stmt)
                     -> const ast::Statement* {
    if (!is_struct_array_assignment(assign_stmt)) {
      return nullptr;
    }

    const ast::Expression* new_lhs = nullptr;
    {
      TINT_SCOPED_ASSIGNMENT(process_nested_nodes, true);
      new_lhs = ctx.Clone(assign_stmt->lhs);
    }

    auto* new_assign_stmt =
        ctx.dst->Assign(new_lhs, ctx.Clone(assign_stmt->rhs));

    // Combine insert_before_stmts + new_assign_stmt + insert_after_stmts into a
    // block and return it
    ast::StatementList stmts = std::move(insert_before_stmts);
    stmts.reserve(1 + insert_after_stmts.size());
    stmts.emplace_back(new_assign_stmt);
    stmts.insert(stmts.end(), insert_after_stmts.begin(),
                 insert_after_stmts.end());

    return ctx.dst->Block(std::move(stmts));
  });

  ctx.ReplaceAll([&](const ast::IndexAccessorExpression* index_access)
                     -> const ast::Expression* {
    if (!process_nested_nodes) {
      return nullptr;
    }

    // Indexing a member access expr?
    auto* mem_access =
        index_access->object->As<ast::MemberAccessorExpression>();
    if (!mem_access) {
      return nullptr;
    }

    const auto mem_access_type = type_of(mem_access);

    // Process any nested IndexAccessorExpressions
    mem_access = ctx.Clone(mem_access);

    // HACK: create exact clone of mem_access. Can't do this by
    // ctx.Clone(mem_access) again because we'll get different symbols for the
    // temp vars.
    CloneContext dstClonerCtx(ctx.dst);
    auto* mem_access_2 = dstClonerCtx.Clone(mem_access);

    // Disable further transforms when cloning
    TINT_SCOPED_ASSIGNMENT(process_nested_nodes, false);

    // Copy entire array out of struct into local temp var
    // e.g. var temp1 : array<S1, 8> = s.a1;
    auto tmp_var_sym = ctx.dst->Sym();
    auto* tmp_var =
        ctx.dst->Var(tmp_var_sym, CreateASTTypeFor(ctx, mem_access_type),
                     ast::StorageClass::kFunction, mem_access);
    insert_before_stmts.push_back(ctx.dst->Decl(tmp_var));

    // Replace input index_access with a clone of itself, but with it's .object
    // replaced by the new temp var. This is returned from this function to
    // modify the original assignment statement.
    auto* new_index_access =
        ctx.dst->IndexAccessor(tmp_var, ctx.Clone(index_access->index));

    // Assign temp var back to array
    // e.g. s.a1 = temp1;
    auto* assign_rhs_to_temp = ctx.dst->Assign(mem_access_2, tmp_var);
    insert_after_stmts.insert(insert_after_stmts.begin(),
                              assign_rhs_to_temp);  // push_front

    return new_index_access;
  });

  ctx.Clone();
}
}  // namespace transform
}  // namespace tint
