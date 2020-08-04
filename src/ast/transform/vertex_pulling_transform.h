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

#ifndef SRC_AST_TRANSFORM_VERTEX_PULLING_TRANSFORM_H_
#define SRC_AST_TRANSFORM_VERTEX_PULLING_TRANSFORM_H_
#include <functional>
#include <string>

#include "src/ast/expression.h"
#include "src/ast/module.h"
#include "src/ast/transform/webgpu_parts.h"
#include "src/context.h"

namespace tint {
namespace ast {
namespace transform {

/// Converts a module to use vertex pulling
class VertexPullingTransform {
 public:
  /// Constructor
  /// @param ctx the tint context
  /// @param mod the module to convert to vertex pulling
  VertexPullingTransform(Context* ctx, Module* mod);
  ~VertexPullingTransform();

  /// Sets the vertex state descriptor, containing info about attributes
  /// @param vertex_state the vertex state descriptor
  void SetVertexState(const VertexStateDescriptor* vertex_state);

  /// @returns true if the transformation was successful
  bool Run();

  /// @returns error messages
  const std::string& Error() { return error_; }

 private:
  const std::string kVertexBufferNamePrefix = "__pulling_vertexBuffer_";
  const std::string kVertexIndexName = "__pulling_vertexIndex";
  const std::string kStructBufferName = "_";

  void SetError(const std::string& error);

  /// Generate the vertex buffer binding name
  /// @param index index to append to buffer name
  std::string GetVertexBufferName(uint32_t index);

  /// Verifies state and grabs pointers ahead of time
  /// @returns true if the initialization was successful
  bool Init();

  /// Inserts vertex_idx binding
  void InsertVertexIndex();

  /// Converts var<in> to var<private>
  void InToPrivate();

  /// Adds storage buffer decorated variables for the vertex buffers
  void AddStorage();

  /// Adds assignment to the variables from the buffers
  void AddAssignment();

  Context* ctx_;
  Module* mod_;
  Function* vertex_func_;
  std::string error_;

  // Convenience types
  type::Type* f32_type_;
  type::Type* u32_type_;
  type::Type* i32_type_;

  std::vector<Variable*> private_vars_;
  std::unordered_map<uint32_t, Variable*> location_to_var_;
  const VertexStateDescriptor* vertex_state_ = nullptr;

  /// Generates an expression holding a constant uint
  /// @param value uint value
  std::unique_ptr<Expression> GenUint(uint32_t value);

  std::unique_ptr<Expression> AccessByFormat(
      uint32_t buffer,
      std::function<std::unique_ptr<Expression>()> gen_pos,
      VertexFormat format);

  /// Generates an expression reading a uint32 from a vertex buffer
  /// @param buffer the index of the vertex buffer
  /// @param pos an expression for the position of the access, in bytes
  std::unique_ptr<Expression> AccessU32(uint32_t buffer,
                                        std::unique_ptr<Expression> pos);

  /// Generates an expression reading a float from a vertex buffer
  /// @param buffer the index of the vertex buffer
  /// @param pos an expression for the position of the access, in bytes
  std::unique_ptr<Expression> AccessF32(uint32_t buffer,
                                        std::unique_ptr<Expression> pos);

  /// Generates an expression reading a vec2/3/4 from a vertex buffer
  /// @param buffer the index of the vertex buffer
  /// @param gen_pos a generator for an expression for the position of the
  /// access, in bytes
  /// @param stride stride between elements, in bytes
  /// @param base_type underlying AST type
  /// @param base_format underlying vertex format
  /// @param count how many elements the vector has
  std::unique_ptr<Expression> AccessVec(
      uint32_t buffer,
      std::function<std::unique_ptr<Expression>()> gen_pos,
      uint32_t stride,
      type::Type* base_type,
      VertexFormat base_format,
      uint32_t count);
};
}  // namespace transform
}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_TRANSFORM_VERTEX_PULLING_TRANSFORM_H_
