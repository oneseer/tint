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

#include <string>
#include <unordered_map>

#include "src/wgpu/webgpu_parts.h"

namespace tint {

class Context;

namespace ast {

class EntryPoint;
class Expression;
class Function;
class Module;
class Statement;
class Variable;

namespace type {
class Type;
}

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
  void SetVertexState(wgpu::VertexStateDescriptor&& vertex_state);

  /// Sets the entry point to add assignments into
  /// @param entry_point the vertex stage entry point
  void SetEntryPoint(const std::string& entry_point);

  /// @returns true if the transformation was successful
  bool Run();

  /// @returns error messages
  const std::string& GetError() { return error_; }

 private:
  void SetError(const std::string& error);

  /// Generate the vertex buffer binding name
  /// @param index index to append to buffer name
  std::string GetVertexBufferName(uint32_t index);

  /// Verifies state and grabs pointers ahead of time
  /// @returns true if the initialization was successful
  bool Init();

  /// Inserts vertex_idx binding, or finds the existing one
  void FindOrInsertVertexIndex();

  /// Inserts instance_idx binding, or finds the existing one
  void FindOrInsertInstanceIndex();

  /// Converts var<in> to var<private>
  void ConvertInVariableToPrivate();

  /// Adds storage buffer decorated variables for the vertex buffers
  void AddVertexStorageBuffers();

  /// Adds storage buffer binding
  void AddVertexStorageBufferBinding(const std::string& buffer_name,
                                     uint32_t set,
                                     uint32_t binding);

  /// Imports std 450
  void AddGLSLImport();

  /// Adds assignment to the variables from the buffers
  void AddVertexPullingPreamble();

  /// Gets type of a buffer struct with a runtime array inside of it
  type::Type* GetBufferStructType();

  Context* ctx_;
  Module* mod_;
  EntryPoint* entry_point_ = nullptr;
  Function* vertex_func_ = nullptr;
  std::string error_;

  std::string vertex_index_name_ = "__pulling_vertexIndex";
  std::string instance_index_name_ = "__pulling_instanceIndex";

  // Convenience types
  type::Type* f32_type_;
  type::Type* u32_type_;
  type::Type* i32_type_;
  type::Type* buffer_struct_type_;

  // Contains buffer lengths (until OpArrayLength is implemented)
  uint32_t metadata_buffer_index_ = 0;

  std::unordered_map<uint32_t, Variable*> location_to_var_;
  wgpu::VertexStateDescriptor vertex_state_;
  bool vertex_state_set_ = false;
  bool ran_transform_ = false;

  /// Generates an expression holding a constant uint
  /// @param value uint value
  std::unique_ptr<Expression> GenUint(uint32_t value);

  /// Generates a statement to declare the shader variable |__pulling_pos|
  std::unique_ptr<Statement> DeclarePos();

  /// Generates an expression to read the shader value |__pulling_pos|
  std::unique_ptr<Expression> GetPos();

  /// Generates a statement to set the shader value |__pulling_pos|
  std::unique_ptr<Statement> SetPos(std::unique_ptr<Expression> value);

  /// Generates an expression reading from a buffer a specific format
  /// @param buffer the index of the vertex buffer
  /// @param format the format to read
  std::unique_ptr<Expression> AccessByFormat(uint32_t buffer,
                                             wgpu::VertexFormat format);

  /// Generates an expression reading a uint32 from a vertex buffer
  /// @param buffer the index of the vertex buffer
  /// @param pos an expression for the position of the access, in bytes
  std::unique_ptr<Expression> AccessU32(uint32_t buffer,
                                        std::unique_ptr<Expression> pos);

  /// Generates an expression reading an int32 from a vertex buffer
  /// @param buffer the index of the vertex buffer
  /// @param pos an expression for the position of the access, in bytes
  std::unique_ptr<Expression> AccessI32(uint32_t buffer,
                                        std::unique_ptr<Expression> pos);

  /// Generates an expression reading a float from a vertex buffer
  /// @param buffer the index of the vertex buffer
  /// @param pos an expression for the position of the access, in bytes
  std::unique_ptr<Expression> AccessF32(uint32_t buffer,
                                        std::unique_ptr<Expression> pos);

  /// Generates an expression reading a basic type (u32, i32, f32) from a vertex
  /// buffer
  /// @param buffer the index of the vertex buffer
  /// @param pos an xpression for the position of the access, in bytes
  /// @param format the underlying vertex format
  std::unique_ptr<Expression> AccessBase(uint32_t buffer,
                                         std::unique_ptr<Expression> pos,
                                         wgpu::VertexFormat format);

  /// Generates an expression reading a vec2/3/4 from a vertex buffer
  /// @param buffer the index of the vertex buffer
  /// @param stride stride between elements, in bytes
  /// @param base_type underlying AST type
  /// @param base_format underlying vertex format
  /// @param count how many elements the vector has
  std::unique_ptr<Expression> AccessVec(uint32_t buffer,
                                        uint32_t stride,
                                        type::Type* base_type,
                                        wgpu::VertexFormat base_format,
                                        uint32_t count);
};
}  // namespace transform
}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_TRANSFORM_VERTEX_PULLING_TRANSFORM_H_
