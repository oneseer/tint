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

#include "src/ast/transform/vertex_pulling_transform.h"

#include "src/ast/array_accessor_expression.h"
#include "src/ast/as_expression.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/binary_expression.h"
#include "src/ast/decorated_variable.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/scalar_constructor_expression.h"
#include "src/ast/struct.h"
#include "src/ast/struct_decoration.h"
#include "src/ast/struct_member.h"
#include "src/ast/struct_member_offset_decoration.h"
#include "src/ast/type/array_type.h"
#include "src/ast/type/f32_type.h"
#include "src/ast/type/i32_type.h"
#include "src/ast/type/struct_type.h"
#include "src/ast/type/u32_type.h"
#include "src/ast/type/vector_type.h"
#include "src/ast/type_constructor_expression.h"
#include "src/ast/uint_literal.h"

namespace tint {
namespace ast {
namespace transform {

VertexPullingTransform::VertexPullingTransform(Context* ctx, Module* mod)
    : ctx_(ctx), mod_(mod) {
  // Fill in convenience types
  f32_type_ = ctx_->type_mgr().Get(std::make_unique<type::F32Type>());
  u32_type_ = ctx_->type_mgr().Get(std::make_unique<type::U32Type>());
  i32_type_ = ctx_->type_mgr().Get(std::make_unique<type::I32Type>());
}

VertexPullingTransform::~VertexPullingTransform() {}

void VertexPullingTransform::SetVertexState(
    const VertexStateDescriptor* vertex_state) {
  vertex_state_ = vertex_state;
}

bool VertexPullingTransform::Run() {
  if (!Init()) {
    return false;
  }

  // TODO(idanr): Make sure Init covers all error cases, to guarantee the
  // following stages will pass

  InsertVertexIndex();
  InToPrivate();
  AddStorage();
  AddAssignment();

  return true;
}

void VertexPullingTransform::SetError(const std::string& error) {
  error_ = error;
}

std::string VertexPullingTransform::GetVertexBufferName(uint32_t index) {
  return kVertexBufferNamePrefix + std::to_string(index);
}

bool VertexPullingTransform::Init() {
  // Check SetVertexState was called
  if (vertex_state_ == nullptr) {
    SetError("SetVertexState not called");
    return false;
  }

  // Check entry point exists
  const EntryPoint* entry_point = nullptr;

  for (const auto& entry : mod_->entry_points()) {
    if (entry->stage() == PipelineStage::kVertex) {
      entry_point = entry.get();
      break;
    }
  }

  if (entry_point == nullptr) {
    SetError("Vertex stage entry point not found");
    return false;
  }

  // Save the vertex function
  vertex_func_ = mod_->FindFunctionByName(entry_point->function_name());

  if (vertex_func_ == nullptr) {
    SetError("Vertex function matching entry point not found");
    return false;
  }

  // TODO(idanr): Need to check shader locations in descriptor cover all
  // attributes

  return true;
}

void VertexPullingTransform::InsertVertexIndex() {
  auto var = std::make_unique<DecoratedVariable>(std::make_unique<Variable>(
      kVertexIndexName, StorageClass::kInput, i32_type_));

  VariableDecorationList l;
  l.push_back(std::make_unique<BuiltinDecoration>(Builtin::kVertexIdx));

  var->set_decorations(std::move(l));
  mod_->AddGlobalVariable(std::move(var));
}

void VertexPullingTransform::InToPrivate() {
  for (auto& v : mod_->global_variables()) {
    if (v->IsDecorated() && v->storage_class() == StorageClass::kInput) {
      for (auto& d : v->AsDecorated()->decorations()) {
        if (d->IsLocation()) {
          uint32_t location = d->AsLocation()->value();
          v = std::make_unique<Variable>(v->name(), StorageClass::kPrivate,
                                         v->type());
          private_vars_.push_back(v.get());
          location_to_var_[location] = v.get();
          break;
        }
      }
    }
  }
}

void VertexPullingTransform::AddStorage() {
  // TODO(idanr): Make this readonly https://github.com/gpuweb/gpuweb/issues/935
  for (uint32_t i = 0; i < vertex_state_->vertexBufferCount; ++i) {
    // The array inside the struct definition
    auto internal_array = std::make_unique<type::ArrayType>(u32_type_);
    internal_array->set_array_stride(4);

    // Creating the struct type
    StructMemberList members;
    StructMemberDecorationList member_dec;
    member_dec.push_back(std::make_unique<StructMemberOffsetDecoration>(0));
    members.push_back(std::make_unique<StructMember>(
        kStructBufferName, ctx_->type_mgr().Get(std::move(internal_array)),
        std::move(member_dec)));
    type::Type* struct_type = ctx_->type_mgr().Get(
        std::make_unique<type::StructType>(std::make_unique<Struct>(
            StructDecoration::kBlock, std::move(members))));

    // The decorated variable with struct type
    auto var = std::make_unique<DecoratedVariable>(std::make_unique<Variable>(
        GetVertexBufferName(i), StorageClass::kStorageBuffer, struct_type));

    // Add decorations
    VariableDecorationList l;
    l.push_back(std::make_unique<BindingDecoration>(i));
    l.push_back(std::make_unique<SetDecoration>(0));
    var->set_decorations(std::move(l));

    mod_->AddGlobalVariable(std::move(var));
  }
}

void VertexPullingTransform::AddAssignment() {
  // Assign by looking at the vertex descriptor to find attributes with matching
  // location
  for (uint32_t i = 0; i < vertex_state_->vertexBufferCount; ++i) {
    const VertexBufferLayoutDescriptor& buffer_layout =
        vertex_state_->vertexBuffers[i];
    for (uint32_t j = 0; j < buffer_layout.attributeCount; ++j) {
      const VertexAttributeDescriptor& attribute_desc =
          buffer_layout.attributes[j];
      auto it = location_to_var_.find(attribute_desc.shaderLocation);
      if (it == location_to_var_.end()) {
        continue;
      }
      Variable* v = it->second;

      // Generates an expression for the start of the read in the buffer
      auto gen_pos = [&] {
        return std::make_unique<BinaryExpression>(
            BinaryOp::kAdd,
            std::make_unique<BinaryExpression>(
                BinaryOp::kMultiply,
                std::make_unique<IdentifierExpression>(kVertexIndexName),
                GenUint(buffer_layout.arrayStride)),
            GenUint(attribute_desc.offset));
      };

      // Assign works differently based on the type
      auto stmt = std::make_unique<AssignmentStatement>(
          std::make_unique<IdentifierExpression>(v->name()),
          AccessByFormat(i, gen_pos, attribute_desc.format));

      vertex_func_->body()->insert(0, std::move(stmt));
    }
  }
}

std::unique_ptr<Expression> VertexPullingTransform::GenUint(uint32_t value) {
  return std::make_unique<ScalarConstructorExpression>(
      std::make_unique<UintLiteral>(u32_type_, value));
}

std::unique_ptr<Expression> VertexPullingTransform::AccessByFormat(
    uint32_t buffer,
    std::function<std::unique_ptr<Expression>()> gen_pos,
    VertexFormat format) {
  // TODO(idanr): this doesn't account for the format of the attribute in the
  // shader. ex: vec<u32> in shader, and attribute claims VertexFormat::Float4
  // right now, we would try to assign a vec4<f32> to this attribute, but we
  // really need to assign a vec4<u32> by casting
  switch (format) {
    case VertexFormat::UInt:
      return AccessU32(buffer, gen_pos());
    case VertexFormat::Float:
      return AccessF32(buffer, gen_pos());
    case VertexFormat::Float2:
      return AccessVec(buffer, gen_pos, 4, f32_type_, VertexFormat::Float, 2);
    case VertexFormat::Float3:
      return AccessVec(buffer, gen_pos, 4, f32_type_, VertexFormat::Float, 3);
    case VertexFormat::Float4:
      return AccessVec(buffer, gen_pos, 4, f32_type_, VertexFormat::Float, 4);
    default:
      return nullptr;
  }

  return nullptr;
}

std::unique_ptr<Expression> VertexPullingTransform::AccessU32(
    uint32_t buffer,
    std::unique_ptr<Expression> pos) {
  // Here we divide by 4, since the buffer is uint32 not uint8
  // All reads should end up here as a base case
  return std::make_unique<ArrayAccessorExpression>(
      std::make_unique<MemberAccessorExpression>(
          std::make_unique<IdentifierExpression>(GetVertexBufferName(buffer)),
          std::make_unique<IdentifierExpression>(kStructBufferName)),
      std::make_unique<BinaryExpression>(BinaryOp::kDivide, std::move(pos),
                                         GenUint(4)));
}

std::unique_ptr<Expression> VertexPullingTransform::AccessF32(
    uint32_t buffer,
    std::unique_ptr<Expression> pos) {
  // as<T> reinterprets bits
  return std::make_unique<AsExpression>(f32_type_,
                                        AccessU32(buffer, std::move(pos)));
}

std::unique_ptr<Expression> VertexPullingTransform::AccessVec(
    uint32_t buffer,
    std::function<std::unique_ptr<Expression>()> gen_pos,
    uint32_t stride,
    type::Type* base_type,
    VertexFormat base_format,
    uint32_t count) {
  ExpressionList expr_list;
  for (int i = 0; i < 4; ++i) {
    // Re-wrap the position function to include offset into the vector
    auto gen_cur_pos = [&] {
      return std::make_unique<BinaryExpression>(BinaryOp::kAdd, gen_pos(),
                                                GenUint(stride * i));
    };
    expr_list.push_back(AccessByFormat(buffer, gen_cur_pos, base_format));
  }

  return std::make_unique<TypeConstructorExpression>(
      ctx_->type_mgr().Get(
          std::make_unique<type::VectorType>(base_type, count)),
      std::move(expr_list));
}

}  // namespace transform
}  // namespace ast
}  // namespace tint
