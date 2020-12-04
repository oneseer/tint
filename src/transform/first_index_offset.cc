// Copyright 2020 The Tint Authors.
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

#include "src/transform/first_index_offset.h"

#include <cassert>
#include <utility>

#include "src/ast/array_accessor_expression.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/binary_expression.h"
#include "src/ast/bitcast_expression.h"
#include "src/ast/break_statement.h"
#include "src/ast/builtin_decoration.h"
#include "src/ast/call_statement.h"
#include "src/ast/case_statement.h"
#include "src/ast/constructor_expression.h"
#include "src/ast/decorated_variable.h"
#include "src/ast/else_statement.h"
#include "src/ast/expression.h"
#include "src/ast/fallthrough_statement.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/if_statement.h"
#include "src/ast/loop_statement.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/return_statement.h"
#include "src/ast/scalar_constructor_expression.h"
#include "src/ast/struct.h"
#include "src/ast/struct_block_decoration.h"
#include "src/ast/struct_decoration.h"
#include "src/ast/struct_member.h"
#include "src/ast/struct_member_offset_decoration.h"
#include "src/ast/switch_statement.h"
#include "src/ast/type/struct_type.h"
#include "src/ast/type/u32_type.h"
#include "src/ast/type_constructor_expression.h"
#include "src/ast/unary_op_expression.h"
#include "src/ast/variable.h"
#include "src/ast/variable_decl_statement.h"
#include "src/ast/variable_decoration.h"

namespace tint {
namespace transform {
namespace {

constexpr char kStructName[] = "TintFirstIndexOffsetData";
constexpr char kBufferName[] = "tint_first_index_data";
constexpr char kFirstVertexName[] = "tint_first_vertex_index";
constexpr char kFirstInstanceName[] = "tint_first_instance_index";
constexpr char kIndexOffsetPrefix[] = "tint_first_index_offset_";

enum class BuiltinStatus { kNotFound, kFound, kUnknown };

bool FoundOrUnknown(BuiltinStatus status) {
  return status == BuiltinStatus::kFound || status == BuiltinStatus::kUnknown;
}

BuiltinStatus ContainsBuiltin(ast::Expression* expr, const std::string& name) {
  if (expr->Is<ast::ArrayAccessorExpression>()) {
    auto* arr_acc = expr->As<ast::ArrayAccessorExpression>();
    return ContainsBuiltin(arr_acc->idx_expr(), name);
  }

  if (expr->Is<ast::BinaryExpression>()) {
    auto* binary = expr->As<ast::BinaryExpression>();

    BuiltinStatus status = ContainsBuiltin(binary->lhs(), name);
    if (FoundOrUnknown(status)) {
      return status;
    }

    return ContainsBuiltin(binary->rhs(), name);
  }

  if (expr->Is<ast::BitcastExpression>()) {
    auto* bitcast = expr->As<ast::BitcastExpression>();
    return ContainsBuiltin(bitcast->expr(), name);
  }

  if (expr->Is<ast::CallExpression>()) {
    auto* call = expr->As<ast::CallExpression>();
    for (ast::Expression* param : call->params()) {
      BuiltinStatus status = ContainsBuiltin(param, name);
      if (FoundOrUnknown(status)) {
        return status;
      }
    }
    return BuiltinStatus::kNotFound;
  }

  if (expr->Is<ast::ConstructorExpression>()) {
    auto* ctor = expr->As<ast::ConstructorExpression>();
    if (ctor->Is<ast::TypeConstructorExpression>()) {
      auto* t_ctor = ctor->As<ast::TypeConstructorExpression>();
      for (ast::Expression* value : t_ctor->values()) {
        BuiltinStatus status = ContainsBuiltin(value, name);
        if (FoundOrUnknown(status)) {
          return status;
        }
      }
    }
    return BuiltinStatus::kNotFound;
  }

  if (expr->Is<ast::IdentifierExpression>()) {
    auto* ident = expr->As<ast::IdentifierExpression>();
    if (ident->name() == name) {
      return BuiltinStatus::kFound;
    }

    return BuiltinStatus::kNotFound;
  }

  if (expr->Is<ast::MemberAccessorExpression>()) {
    return BuiltinStatus::kNotFound;
  }

  if (expr->Is<ast::UnaryOpExpression>()) {
    auto* unary = expr->As<ast::UnaryOpExpression>();
    return ContainsBuiltin(unary->expr(), name);
  }

  return BuiltinStatus::kUnknown;
}

BuiltinStatus ContainsBuiltin(ast::Statement* stmt, const std::string& name) {
  if (stmt == nullptr) {
    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::AssignmentStatement>()) {
    auto* assign = stmt->As<ast::AssignmentStatement>();
    return ContainsBuiltin(assign->rhs(), name);
  }
  if (stmt->Is<ast::BlockStatement>()) {
    auto* block = stmt->As<ast::BlockStatement>();
    for (ast::Statement* s : *block) {
      BuiltinStatus status = ContainsBuiltin(s, name);
      if (FoundOrUnknown(status)) {
        return status;
      }
    }
    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::BreakStatement>()) {
    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::CallStatement>()) {
    auto* call = stmt->As<ast::CallStatement>();
    return ContainsBuiltin(call->expr(), name);
  }

  if (stmt->Is<ast::CaseStatement>()) {
    return ContainsBuiltin(stmt->As<ast::CaseStatement>()->body(), name);
  }

  if (stmt->Is<ast::ElseStatement>()) {
    auto* else_stmt = stmt->As<ast::ElseStatement>();
    if (else_stmt->HasCondition()) {
      BuiltinStatus status = ContainsBuiltin(else_stmt->condition(), name);
      if (FoundOrUnknown(status)) {
        return status;
      }
    }
    return ContainsBuiltin(else_stmt->body(), name);
  }

  if (stmt->Is<ast::FallthroughStatement>()) {
    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::IfStatement>()) {
    auto* if_stmt = stmt->As<ast::IfStatement>();
    BuiltinStatus status = ContainsBuiltin(if_stmt->condition(), name);
    if (FoundOrUnknown(status)) {
      return status;
    }

    status = ContainsBuiltin(if_stmt->body(), name);
    if (FoundOrUnknown(status)) {
      return status;
    }

    if (if_stmt->has_else_statements()) {
      for (ast::ElseStatement* else_stml : if_stmt->else_statements()) {
        status = ContainsBuiltin(else_stml, name);
        if (FoundOrUnknown(status)) {
          return status;
        }
      }
    }

    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::LoopStatement>()) {
    auto* loop = stmt->As<ast::LoopStatement>();
    BuiltinStatus status = ContainsBuiltin(loop->body(), name);
    if (FoundOrUnknown(status)) {
      return status;
    }

    if (loop->has_continuing()) {
      return ContainsBuiltin(loop->continuing(), name);
    }

    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::ReturnStatement>()) {
    auto* ret_stmt = stmt->As<ast::ReturnStatement>();
    if (ret_stmt->has_value()) {
      return ContainsBuiltin(ret_stmt->value(), name);
    }

    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::SwitchStatement>()) {
    auto* switch_stmt = stmt->As<ast::SwitchStatement>();
    BuiltinStatus status = ContainsBuiltin(switch_stmt->condition(), name);
    if (FoundOrUnknown(status)) {
      return status;
    }

    for (ast::CaseStatement* case_stmt : switch_stmt->body()) {
      status = ContainsBuiltin(case_stmt, name);
      if (FoundOrUnknown(status)) {
        return status;
      }
    }

    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::VariableDeclStatement>()) {
    auto* var = stmt->As<ast::VariableDeclStatement>()->variable();
    if (var->has_constructor()) {
      return ContainsBuiltin(var->constructor(), name);
    }

    return BuiltinStatus::kNotFound;
  }

  return BuiltinStatus::kUnknown;
}

}  // namespace

FirstIndexOffset::FirstIndexOffset(uint32_t binding, uint32_t set)
    : binding_(binding), set_(set) {}

FirstIndexOffset::~FirstIndexOffset() = default;

Transform::Output FirstIndexOffset::Run(ast::Module* in) {
  Output out;
  out.module = in->Clone();
  auto* mod = &out.module;

  std::string vertex_index_name;
  std::string instance_index_name;

  for (ast::Variable* var : mod->global_variables()) {
    if (!var->Is<ast::DecoratedVariable>()) {
      continue;
    }
    ast::DecoratedVariable* dec_var = var->As<ast::DecoratedVariable>();
    if (dec_var->name() == kBufferName) {
      diag::Diagnostic err;
      err.message = "First index offset transform has already been applied.";
      err.severity = diag::Severity::Error;
      out.diagnostics.add(std::move(err));
      return out;
    }

    for (ast::VariableDecoration* dec : dec_var->decorations()) {
      if (!dec->Is<ast::BuiltinDecoration>()) {
        continue;
      }
      ast::Builtin blt_type = dec->As<ast::BuiltinDecoration>()->value();
      if (blt_type == ast::Builtin::kVertexIdx) {
        vertex_index_name = var->name();
        var->set_name(kIndexOffsetPrefix + var->name());
        has_vertex_index_ = true;
      } else if (blt_type == ast::Builtin::kInstanceIdx) {
        instance_index_name = var->name();
        var->set_name(kIndexOffsetPrefix + var->name());
        has_instance_index_ = true;
      }
    }
  }

  if (!has_vertex_index_ && !has_instance_index_) {
    return out;
  }

  ast::Variable* buffer_var = AddUniformBuffer(mod);

  for (ast::Function* func : mod->functions()) {
    if (has_vertex_index_) {
      if (!AddFirstIndexOffset(vertex_index_name, kFirstVertexName, buffer_var,
                               func, mod, out.diagnostics)) {
        return out;
      }
    }
    if (has_instance_index_) {
      if (!AddFirstIndexOffset(instance_index_name, kFirstInstanceName,
                               buffer_var, func, mod, out.diagnostics)) {
        return out;
      }
    }
  }

  return out;
}

bool FirstIndexOffset::HasVertexIndex() {
  return has_vertex_index_;
}

bool FirstIndexOffset::HasInstanceIndex() {
  return has_instance_index_;
}

uint32_t FirstIndexOffset::GetFirstVertexOffset() {
  assert(has_vertex_index_);
  return vertex_index_offset_;
}

uint32_t FirstIndexOffset::GetFirstInstanceOffset() {
  assert(has_instance_index_);
  return instance_index_offset_;
}

ast::Variable* FirstIndexOffset::AddUniformBuffer(ast::Module* mod) {
  auto* u32_type = mod->create<ast::type::U32>();
  ast::StructMemberList members;
  uint32_t offset = 0;
  if (has_vertex_index_) {
    ast::StructMemberDecorationList member_dec;
    member_dec.push_back(
        mod->create<ast::StructMemberOffsetDecoration>(offset, Source{}));
    members.push_back(mod->create<ast::StructMember>(kFirstVertexName, u32_type,
                                                     std::move(member_dec)));
    vertex_index_offset_ = offset;
    offset += 4;
  }

  if (has_instance_index_) {
    ast::StructMemberDecorationList member_dec;
    member_dec.push_back(
        mod->create<ast::StructMemberOffsetDecoration>(offset, Source{}));
    members.push_back(mod->create<ast::StructMember>(
        kFirstInstanceName, u32_type, std::move(member_dec)));
    instance_index_offset_ = offset;
    offset += 4;
  }

  ast::StructDecorationList decos;
  decos.push_back(mod->create<ast::StructBlockDecoration>(Source{}));

  auto* struct_type = mod->create<ast::type::Struct>(
      kStructName,
      mod->create<ast::Struct>(std::move(decos), std::move(members)));

  auto* idx_var =
      mod->create<ast::DecoratedVariable>(mod->create<ast::Variable>(
          kBufferName, ast::StorageClass::kUniform, struct_type));

  ast::VariableDecorationList decorations;
  decorations.push_back(
      mod->create<ast::BindingDecoration>(binding_, Source{}));
  decorations.push_back(mod->create<ast::SetDecoration>(set_, Source{}));
  idx_var->set_decorations(std::move(decorations));

  mod->AddGlobalVariable(idx_var);

  mod->AddConstructedType(struct_type);

  return idx_var;
}

bool FirstIndexOffset::AddFirstIndexOffset(const std::string& original_name,
                                           const std::string& field_name,
                                           ast::Variable* buffer_var,
                                           ast::Function* func,
                                           ast::Module* mod,
                                           diag::List& diagnostics) {
  // We can't use func->referenced_builtin_variables() because it also
  // contains callee information.
  BuiltinStatus status = ContainsBuiltin(func->body(), original_name);
  if (status == BuiltinStatus::kUnknown) {
    diag::Diagnostic err;
    err.message = "Unknown node found while trying to modify AST.";
    err.severity = diag::Severity::Error;
    diagnostics.add(std::move(err));
    return false;
  }

  if (status == BuiltinStatus::kFound) {
    auto* buffer = mod->create<ast::IdentifierExpression>(buffer_var->name());
    auto* var = mod->create<ast::Variable>(
        original_name, ast::StorageClass::kNone, mod->create<ast::type::U32>());

    var->set_is_const(true);
    var->set_constructor(mod->create<ast::BinaryExpression>(
        ast::BinaryOp::kAdd,
        mod->create<ast::IdentifierExpression>(kIndexOffsetPrefix +
                                               var->name()),
        mod->create<ast::MemberAccessorExpression>(
            buffer, mod->create<ast::IdentifierExpression>(field_name))));
    func->body()->insert(
        0, mod->create<ast::VariableDeclStatement>(std::move(var)));
  }
  return true;
}

}  // namespace transform
}  // namespace tint
