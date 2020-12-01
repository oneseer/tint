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

#ifndef SRC_TRANSFORM_FIRST_INDEX_OFFSET_TRANSFORM_H_
#define SRC_TRANSFORM_FIRST_INDEX_OFFSET_TRANSFORM_H_

#include <string>

#include "src/ast/module.h"
#include "src/context.h"
#include "src/transform/transformer.h"

namespace tint {
namespace transform {

/// Modifies vertex/instaces_idx builtins to include firstVertex/Instance
///
/// Unlike other APIs, D3D always starts vertex and instance numbering at 0,
/// regardless of the firstVertex/Instance value specified. This transformer
/// adds the value of firstVertex/Instance to each builtin. This action is
/// performed by adding a new constance equal to original builtin +
/// firstVertex/Instance to each function that references one of these builtins.
///
/// Note that D3D does not have any semantics for firstVertex/Instance.
/// Therefore, these values must by passed to the shader.
///
/// Before:
///   [[builtin(vertex_idx)]] var<in> vert_idx : u32;
///   fn func() -> u32 {
///     return vert_idx;
///   }
///
/// After:
///   [[block]]
///   struct TintFirstIndexOffsetData {
///     [[offset(0)]] _tint_first_vertex_index : u32;
///     [[offset(4)]] _tint_first_instance_index : u32;
///   };
///   [[builtin(vertex_idx)]] var<in> _tint_first_index_offset_vert_idx : u32;
///   [[binding(0), set(0)]] var<uniform> _tint_first_index_data :
///                                                    TintFirstIndexOffsetData;
///   fn func() -> u32 {
///     const vert_idx = (_tint_first_index_offset_vert_idx +
///                       _tint_first_index_data._tint_first_vertex_index);
///     return vert_idx;
///   }
///
class FirstIndexOffsetTransform : public Transformer {
 public:
  /// Constructor
  /// @param ctx the Tint context object
  /// @param mod the module transform
  /// @param binding the binding() for firstVertex/Instance uniform
  /// @param set the set() for firstVertex/Instance uniform
  FirstIndexOffsetTransform(Context* ctx,
                            ast::Module* mod,
                            uint32_t binding,
                            uint32_t set);
  ~FirstIndexOffsetTransform() override;

  /// @returns true if the transformation was successful
  bool Run() override;

 private:
  /// Adds uniform buffer with firstVertex/Instance to module
  /// @returns variable of new uniform buffer
  ast::Variable* AddUniformBuffer();
  /// Adds constant with modified original_name builtin to func
  /// @param original_name the name of the original builtin used in function
  /// @param field_name name of field in firstVertex/Instance buffer
  /// @param buffer_var variable of firstVertex/Instance buffer
  /// @param func function to modify
  /// @returns true if it was able to add constant to function
  bool AddFirstIndexOffset(const std::string& original_name,
                           const std::string& fild_name,
                           ast::Variable* buffer_var,
                           ast::Function* func);
  ast::type::Type* GetU32Type();

  uint32_t binding_;
  uint32_t set_;
};
}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_FIRST_INDEX_OFFSET_TRANSFORM_H_
