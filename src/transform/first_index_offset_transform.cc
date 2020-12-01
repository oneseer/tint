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

#include "src/transform/first_index_offset_transform.h"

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
constexpr char kBufferName[] = "_tint_first_index_data";
constexpr char kFirstVertexName[] = "_tint_first_vertex_index";
constexpr char kFirstInstanceName[] = "_tint_first_instance_index";
constexpr char kIndexOffsetPrefix[] = "_tint_first_index_offset_";

enum class BuiltinStatus { kNotFound, kShadowed, kFound, kUnknown };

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

      if (status == BuiltinStatus::kShadowed) {
        // "name" was shadowed in this block. Therefore, we can stop looking as
        // all other uses would use the local version.
        return BuiltinStatus::kNotFound;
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
    // We can't call ContainsBuiltin on body because loop body could shadow
    // "name" for continuing block
    for (ast::Statement* s : *(loop->body())) {
      BuiltinStatus status = ContainsBuiltin(s, name);
      if (FoundOrUnknown(status)) {
        return status;
      }

      if (status == BuiltinStatus::kShadowed) {
        // "name" was shadowed in this block. Therefore, we can stop looking as
        // all other uses would use the local version.
        return BuiltinStatus::kNotFound;
      }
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
      BuiltinStatus status = ContainsBuiltin(case_stmt, name);
      if (FoundOrUnknown(status)) {
        return status;
      }
    }

    return BuiltinStatus::kNotFound;
  }

  if (stmt->Is<ast::VariableDeclStatement>()) {
    auto* var = stmt->As<ast::VariableDeclStatement>()->variable();
    if (var->name() == name) {
      return BuiltinStatus::kShadowed;
    }

    if (var->has_constructor()) {
      return ContainsBuiltin(var->constructor(), name);
    }

    return BuiltinStatus::kNotFound;
  }

  return BuiltinStatus::kUnknown;
}

/// Check for function arguments with the same name as uniform
/// @param func
/// @param name
/// @return
bool CheckShadowByArgs(const ast::Function* func, const std::string& name) {
  for (ast::Variable* var : func->params()) {
    if (var->name() == name) {
      return true;
    }
  }
  return false;
}

}  // namespace

FirstIndexOffsetTransform::FirstIndexOffsetTransform(Context* ctx,
                                                     ast::Module* mod,
                                                     uint32_t binding,
                                                     uint32_t set)
    : Transformer(ctx, mod), binding_(binding), set_(set) {}

FirstIndexOffsetTransform::~FirstIndexOffsetTransform() = default;

bool FirstIndexOffsetTransform::Run() {
  std::string vertex_idx_name;
  std::string instance_idx_name;

  for (ast::Variable* var : mod_->global_variables()) {
    if (!var->Is<ast::DecoratedVariable>()) {
      continue;
    }
    ast::DecoratedVariable* dec_var = var->As<ast::DecoratedVariable>();
    if (dec_var->name() == kBufferName) {
      error_ = "First index offset transform has already been applied.";
      return false;
    }

    for (ast::VariableDecoration* dec : dec_var->decorations()) {
      if (!dec->Is<ast::BuiltinDecoration>()) {
        continue;
      }
      ast::Builtin blt_type = dec->As<ast::BuiltinDecoration>()->value();
      if (blt_type == ast::Builtin::kVertexIdx) {
        vertex_idx_name = var->name();
        var->set_name(kIndexOffsetPrefix + var->name());
      } else if (blt_type == ast::Builtin::kInstanceIdx) {
        instance_idx_name = var->name();
        var->set_name(kIndexOffsetPrefix + var->name());
      }
    }
  }

  if (vertex_idx_name.empty() && instance_idx_name.empty()) {
    return true;
  }

  ast::Variable* buffer_var = AddUniformBuffer();

  for (ast::Function* func : mod_->functions()) {
    if (!vertex_idx_name.empty() && !CheckShadowByArgs(func, vertex_idx_name)) {
      if (!AddFirstIndexOffset(vertex_idx_name, kFirstVertexName, buffer_var,
                               func)) {
        return false;
      }
    }
    if (!instance_idx_name.empty() &&
        !CheckShadowByArgs(func, instance_idx_name)) {
      if (!AddFirstIndexOffset(instance_idx_name, kFirstInstanceName,
                               buffer_var, func)) {
        return false;
      }
    }
  }

  return true;
}

ast::Variable* FirstIndexOffsetTransform::AddUniformBuffer() {
  auto* u32_type = GetU32Type();
  ast::StructMemberList members;
  // Adding members only when required, requires [[offset()]] support on the
  // HLSL writer
  {
    ast::StructMemberDecorationList member_dec;
    member_dec.push_back(
        create<ast::StructMemberOffsetDecoration>(0u, Source{}));
    members.push_back(create<ast::StructMember>(kFirstVertexName, u32_type,
                                                std::move(member_dec)));
  }
  {
    ast::StructMemberDecorationList member_dec;
    member_dec.push_back(
        create<ast::StructMemberOffsetDecoration>(4u, Source{}));
    members.push_back(create<ast::StructMember>(kFirstInstanceName, u32_type,
                                                std::move(member_dec)));
  }

  ast::StructDecorationList decos;
  decos.push_back(create<ast::StructBlockDecoration>(Source{}));

  auto* struct_type = mod_->create<ast::type::Struct>(
      kStructName, create<ast::Struct>(std::move(decos), std::move(members)));

  auto* idx_var = create<ast::DecoratedVariable>(create<ast::Variable>(
      kBufferName, ast::StorageClass::kUniform, struct_type));

  ast::VariableDecorationList decorations;
  decorations.push_back(create<ast::BindingDecoration>(binding_, Source{}));
  decorations.push_back(create<ast::SetDecoration>(set_, Source{}));
  idx_var->set_decorations(std::move(decorations));

  mod_->AddGlobalVariable(idx_var);

  mod_->AddConstructedType(struct_type);

  return idx_var;
}

bool FirstIndexOffsetTransform::AddFirstIndexOffset(
    const std::string& original_name,
    const std::string& field_name,
    ast::Variable* buffer_var,
    ast::Function* func) {
  auto* u32_type = GetU32Type();

  // We can't use func->referenced_builtin_variables() because it also
  // contains callee information.
  BuiltinStatus status = ContainsBuiltin(func->body(), original_name);
  if (status == BuiltinStatus::kUnknown) {
    error_ = "Unknown node found while trying to modify AST.";
    return false;
  }

  if (status == BuiltinStatus::kFound) {
    auto* buffer = create<ast::IdentifierExpression>(buffer_var->name());
    buffer->set_result_type(buffer_var->type());
    auto* var = create<ast::Variable>(original_name, ast::StorageClass::kNone,
                                      u32_type);

    var->set_is_const(true);
    var->set_constructor(create<ast::BinaryExpression>(
        ast::BinaryOp::kAdd,
        create<ast::IdentifierExpression>(kIndexOffsetPrefix + var->name()),
        create<ast::MemberAccessorExpression>(
            std::move(buffer), create<ast::IdentifierExpression>(field_name))));
    func->body()->insert(0, create<ast::VariableDeclStatement>(std::move(var)));

    func->add_referenced_module_variable(buffer_var);
  }
  return true;
}

ast::type::Type* FirstIndexOffsetTransform::GetU32Type() {
  return create<ast::type::U32>();
}

}  // namespace transform
}  // namespace tint
