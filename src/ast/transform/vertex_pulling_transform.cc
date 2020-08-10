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
#include "src/ast/call_expression.h"
#include "src/ast/decorated_variable.h"
#include "src/ast/expression.h"
#include "src/ast/member_accessor_expression.h"
#include "src/ast/module.h"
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
#include "src/ast/variable_decl_statement.h"
#include "src/context.h"

namespace tint {
namespace ast {
namespace transform {

namespace {
// TODO(idanr): figure out prefix for Tint
static const char kVertexBufferNamePrefix[] = "__pulling_buffer_";
static const char kStructBufferName[] = "_";
static const char kPullingPosVarName[] = "__pulling_pos";
}  // namespace

VertexPullingTransform::VertexPullingTransform(Context* ctx, Module* mod)
    : ctx_(ctx), mod_(mod) {
  // Fill in convenience types
  f32_type_ = ctx_->type_mgr().Get(std::make_unique<type::F32Type>());
  u32_type_ = ctx_->type_mgr().Get(std::make_unique<type::U32Type>());
  i32_type_ = ctx_->type_mgr().Get(std::make_unique<type::I32Type>());
  buffer_struct_type_ = GetBufferStructType();
}

VertexPullingTransform::~VertexPullingTransform() {}

void VertexPullingTransform::SetVertexState(
    wgpu::VertexStateDescriptor&& vertex_state) {
  vertex_state_ = std::move(vertex_state);
  vertex_state_set_ = true;

  // Set the metadata buffer index to be directly after all the vertex buffers
  metadata_buffer_index_ =
      static_cast<uint32_t>(vertex_state_.vertexBuffers.size());
}

void VertexPullingTransform::SetEntryPoint(const std::string& entry_point) {
  // Set to null to clear out any existing entry point
  entry_point_ = nullptr;

  for (const auto& entry : mod_->entry_points()) {
    if (entry->name() == entry_point ||
        (entry->name().empty() && entry->function_name() == entry_point)) {
      entry_point_ = entry.get();
      break;
    }
  }
}

bool VertexPullingTransform::Run() {
  if (!Init()) {
    return false;
  }

  // TODO(idanr): Make sure Init covers all error cases, to guarantee the
  // following stages will pass

  FindOrInsertVertexIndex();
  FindOrInsertInstanceIndex();
  ConvertInVariableToPrivate();
  AddVertexStorageBuffers();
  AddGLSLImport();
  AddVertexPullingPreamble();

  ran_transform_ = true;
  return true;
}

void VertexPullingTransform::SetError(const std::string& error) {
  error_ = error;
}

std::string VertexPullingTransform::GetVertexBufferName(uint32_t index) {
  return kVertexBufferNamePrefix + std::to_string(index);
}

bool VertexPullingTransform::Init() {
  if (ran_transform_) {
    SetError("Already ran transform");
    return false;
  }

  // Check SetVertexState was called
  if (!vertex_state_set_) {
    SetError("SetVertexState not called");
    return false;
  }

  // Check entry point exists
  if (entry_point_ == nullptr) {
    SetError("Vertex stage entry point not found");
    return false;
  }

  // Check entry point is the right stage
  if (entry_point_->stage() != PipelineStage::kVertex) {
    SetError("Entry point is not for vertex stage");
    return false;
  }

  // Save the vertex function
  vertex_func_ = mod_->FindFunctionByName(entry_point_->function_name());

  if (vertex_func_ == nullptr) {
    SetError("Vertex function matching entry point not found");
    return false;
  }

  // TODO(idanr): Need to check shader locations in descriptor cover all
  // attributes

  return true;
}

void VertexPullingTransform::FindOrInsertVertexIndex() {
  // Look for an existing vertex index builtin
  for (auto& v : mod_->global_variables()) {
    if (!v->IsDecorated() || v->storage_class() != StorageClass::kInput) {
      continue;
    }

    for (auto& d : v->AsDecorated()->decorations()) {
      if (d->IsBuiltin() && d->AsBuiltin()->value() == Builtin::kVertexIdx) {
        vertex_index_name_ = v->name();
        return;
      }
    }
  }

  // Insert a vertex index builtin if we couldn't find one
  auto var = std::make_unique<DecoratedVariable>(std::make_unique<Variable>(
      vertex_index_name_, StorageClass::kInput, i32_type_));

  VariableDecorationList decorations;
  decorations.push_back(
      std::make_unique<BuiltinDecoration>(Builtin::kVertexIdx));

  var->set_decorations(std::move(decorations));
  mod_->AddGlobalVariable(std::move(var));
}

void VertexPullingTransform::FindOrInsertInstanceIndex() {
  // Look for an existing instance index builtin
  for (auto& v : mod_->global_variables()) {
    if (!v->IsDecorated() || v->storage_class() != StorageClass::kInput) {
      continue;
    }

    for (auto& d : v->AsDecorated()->decorations()) {
      if (d->IsBuiltin() && d->AsBuiltin()->value() == Builtin::kInstanceIdx) {
        instance_index_name_ = v->name();
        return;
      }
    }
  }

  // Insert an instance index builtin if we couldn't find one
  auto var = std::make_unique<DecoratedVariable>(std::make_unique<Variable>(
      instance_index_name_, StorageClass::kInput, i32_type_));

  VariableDecorationList decorations;
  decorations.push_back(
      std::make_unique<BuiltinDecoration>(Builtin::kInstanceIdx));

  var->set_decorations(std::move(decorations));
  mod_->AddGlobalVariable(std::move(var));
}

void VertexPullingTransform::ConvertInVariableToPrivate() {
  for (auto& v : mod_->global_variables()) {
    if (!v->IsDecorated() || v->storage_class() != StorageClass::kInput) {
      continue;
    }

    for (auto& d : v->AsDecorated()->decorations()) {
      if (!d->IsLocation()) {
        continue;
      }

      uint32_t location = d->AsLocation()->value();
      // This is where the replacement happens. Expressions use identifier
      // strings instead of pointers, so we don't need to update any other place
      // in the AST.
      v.reset(new Variable(v->name(), StorageClass::kPrivate, v->type()));
      location_to_var_[location] = v.get();
      break;
    }
  }
}

void VertexPullingTransform::AddVertexStorageBuffers() {
  // TODO(idanr): Make this readonly https://github.com/gpuweb/gpuweb/issues/935
  for (uint32_t i = 0; i < vertex_state_.vertexBuffers.size(); ++i) {
    AddVertexStorageBufferBinding(GetVertexBufferName(i), 5, i);
  }
  AddVertexStorageBufferBinding(GetVertexBufferName(metadata_buffer_index_), 6,
                                0);
}

void VertexPullingTransform::AddVertexStorageBufferBinding(
    const std::string& buffer_name,
    uint32_t set,
    uint32_t binding) {
  // The decorated variable with struct type
  auto var = std::make_unique<DecoratedVariable>(std::make_unique<Variable>(
      buffer_name, StorageClass::kStorageBuffer, buffer_struct_type_));

  // Add decorations
  VariableDecorationList decorations;
  decorations.push_back(std::make_unique<BindingDecoration>(binding));
  decorations.push_back(std::make_unique<SetDecoration>(set));
  var->set_decorations(std::move(decorations));

  mod_->AddGlobalVariable(std::move(var));
}

void VertexPullingTransform::AddGLSLImport() {
  for (auto& import : mod_->imports()) {
    if (import->path() == "GLSL.std.450" && import->name() == "std") {
      return;
    }
  }

  mod_->AddImport(std::make_unique<Import>("GLSL.std.450", "std"));
}

void VertexPullingTransform::AddVertexPullingPreamble() {
  // Assign by looking at the vertex descriptor to find attributes with matching
  // location
  // A block statement allowing us to use append instead of insert
  auto block = std::make_unique<BlockStatement>();

  // |pos| refers to the byte location of the current read. We declare a
  // variable in the shader to avoid having to reuse Expression objects.
  block->append(DeclarePos());

  for (uint32_t i = 0; i < vertex_state_.vertexBuffers.size(); ++i) {
    const wgpu::VertexBufferLayoutDescriptor& buffer_layout =
        vertex_state_.vertexBuffers[i];

    for (const wgpu::VertexAttributeDescriptor& attribute_desc :
         buffer_layout.attributes) {
      auto it = location_to_var_.find(attribute_desc.shaderLocation);
      if (it == location_to_var_.end()) {
        continue;
      }
      Variable* v = it->second;

      // Identifier to index by
      auto index_identifier = std::make_unique<IdentifierExpression>(
          buffer_layout.stepMode == wgpu::InputStepMode::Vertex
              ? vertex_index_name_
              : instance_index_name_);

      // An expression for the start of the read in the buffer in bytes
      auto pos_value = std::make_unique<BinaryExpression>(
          BinaryOp::kAdd,
          std::make_unique<BinaryExpression>(
              BinaryOp::kMultiply, std::move(index_identifier),
              GenUint(static_cast<uint32_t>(buffer_layout.arrayStride))),
          GenUint(static_cast<uint32_t>(attribute_desc.offset)));

      block->append(SetPos(std::move(pos_value)));

      block->append(std::make_unique<AssignmentStatement>(
          std::make_unique<IdentifierExpression>(v->name()),
          AccessByFormat(i, attribute_desc.format)));
    }
  }

  vertex_func_->body()->insert(0, std::move(block));
}

type::Type* VertexPullingTransform::GetBufferStructType() {
  // The array inside the struct definition
  auto internal_array = std::make_unique<type::ArrayType>(u32_type_);
  internal_array->set_array_stride(4);
  type::Type* internal_array_type =
      ctx_->type_mgr().Get(std::move(internal_array));

  // Creating the struct type
  StructMemberList members;
  StructMemberDecorationList member_dec;
  member_dec.push_back(std::make_unique<StructMemberOffsetDecoration>(0));
  members.push_back(std::make_unique<StructMember>(
      kStructBufferName, internal_array_type, std::move(member_dec)));

  return ctx_->type_mgr().Get(std::make_unique<type::StructType>(
      std::make_unique<Struct>(StructDecoration::kBlock, std::move(members))));
}

std::unique_ptr<Expression> VertexPullingTransform::GenUint(uint32_t value) {
  return std::make_unique<ScalarConstructorExpression>(
      std::make_unique<UintLiteral>(u32_type_, value));
}

std::unique_ptr<Statement> VertexPullingTransform::DeclarePos() {
  return std::make_unique<VariableDeclStatement>(std::make_unique<Variable>(
      kPullingPosVarName, StorageClass::kNone, u32_type_));
}

std::unique_ptr<Expression> VertexPullingTransform::GetPos() {
  return std::make_unique<IdentifierExpression>(kPullingPosVarName);
}

std::unique_ptr<Statement> VertexPullingTransform::SetPos(
    std::unique_ptr<Expression> value) {
  return std::make_unique<AssignmentStatement>(
      std::make_unique<IdentifierExpression>(kPullingPosVarName),
      std::move(value));
}

std::unique_ptr<Expression> VertexPullingTransform::AccessByFormat(
    uint32_t buffer,
    wgpu::VertexFormat format) {
  // TODO(idanr): this doesn't account for the format of the attribute in the
  // shader. ex: vec<u32> in shader, and attribute claims VertexFormat::Float4
  // right now, we would try to assign a vec4<f32> to this attribute, but we
  // really need to assign a vec4<u32> by casting.
  // We could split this function to first do memory accesses and unpacking into
  // int/uint/float1-4/etc, then convert that variable to a var<in> with the
  // conversion defined in the WebGPU spec.
  switch (format) {
    case wgpu::VertexFormat::UInt:
      return AccessU32(buffer, GetPos());
    case wgpu::VertexFormat::Int:
      return AccessI32(buffer, GetPos());
    case wgpu::VertexFormat::Float:
      return AccessF32(buffer, GetPos());
    case wgpu::VertexFormat::Float2:
      return AccessVec(buffer, 4, f32_type_, wgpu::VertexFormat::Float, 2);
    case wgpu::VertexFormat::Float3:
      return AccessVec(buffer, 4, f32_type_, wgpu::VertexFormat::Float, 3);
    case wgpu::VertexFormat::Float4:
      return AccessVec(buffer, 4, f32_type_, wgpu::VertexFormat::Float, 4);
    default:
      return nullptr;
  }
}

std::unique_ptr<Expression> VertexPullingTransform::AccessU32(
    uint32_t buffer,
    std::unique_ptr<Expression> pos) {
  // Here we divide by 4, since the buffer is uint32 not uint8
  // All reads should end up here as a base case
  // Also clamp based on buffer length, unless accessing the metadata buffer
  std::unique_ptr<Expression> pos_expr;

  if (buffer == metadata_buffer_index_) {
    pos_expr = std::make_unique<BinaryExpression>(BinaryOp::kDivide,
                                                  std::move(pos), GenUint(4));
  } else {
    // Subtract one element (4b) from length of buffer, since clamp uses
    // inclusive start/end
    auto clamp_upper_bound = std::make_unique<BinaryExpression>(
        BinaryOp::kSubtract,
        AccessU32(metadata_buffer_index_, GenUint(4 * buffer)), GenUint(4));
    ExpressionList args;
    args.push_back(std::move(pos));
    args.push_back(GenUint(0));
    args.push_back(std::move(clamp_upper_bound));
    std::vector<std::string> segments = {"std", "uclamp"};
    auto clamp_call_expr = std::make_unique<CallExpression>(
        std::make_unique<IdentifierExpression>(std::move(segments)),
        std::move(args));
    pos_expr = std::make_unique<BinaryExpression>(
        BinaryOp::kDivide, std::move(clamp_call_expr), GenUint(4));
  }

  return std::make_unique<ArrayAccessorExpression>(
      std::make_unique<MemberAccessorExpression>(
          std::make_unique<IdentifierExpression>(GetVertexBufferName(buffer)),
          std::make_unique<IdentifierExpression>(kStructBufferName)),
      std::move(pos_expr));
}

std::unique_ptr<Expression> VertexPullingTransform::AccessI32(
    uint32_t buffer,
    std::unique_ptr<Expression> pos) {
  // as<T> reinterprets bits
  return std::make_unique<AsExpression>(i32_type_,
                                        AccessU32(buffer, std::move(pos)));
}

std::unique_ptr<Expression> VertexPullingTransform::AccessF32(
    uint32_t buffer,
    std::unique_ptr<Expression> pos) {
  // as<T> reinterprets bits
  return std::make_unique<AsExpression>(f32_type_,
                                        AccessU32(buffer, std::move(pos)));
}

std::unique_ptr<Expression> VertexPullingTransform::AccessBase(
    uint32_t buffer,
    std::unique_ptr<Expression> pos,
    wgpu::VertexFormat format) {
  switch (format) {
    case wgpu::VertexFormat::UInt:
      return AccessU32(buffer, std::move(pos));
    case wgpu::VertexFormat::Int:
      return AccessI32(buffer, std::move(pos));
    case wgpu::VertexFormat::Float:
      return AccessF32(buffer, std::move(pos));
    default:
      return nullptr;
  }
}

std::unique_ptr<Expression> VertexPullingTransform::AccessVec(
    uint32_t buffer,
    uint32_t stride,
    type::Type* base_type,
    wgpu::VertexFormat base_format,
    uint32_t count) {
  ExpressionList expr_list;
  for (uint32_t i = 0; i < count; ++i) {
    // Offset read position by stride for each component
    auto cur_pos = std::make_unique<BinaryExpression>(BinaryOp::kAdd, GetPos(),
                                                      GenUint(stride * i));
    expr_list.push_back(AccessBase(buffer, std::move(cur_pos), base_format));
  }

  return std::make_unique<TypeConstructorExpression>(
      ctx_->type_mgr().Get(
          std::make_unique<type::VectorType>(base_type, count)),
      std::move(expr_list));
}

}  // namespace transform
}  // namespace ast
}  // namespace tint
