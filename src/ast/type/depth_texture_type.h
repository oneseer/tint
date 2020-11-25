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

#ifndef SRC_AST_TYPE_DEPTH_TEXTURE_TYPE_H_
#define SRC_AST_TYPE_DEPTH_TEXTURE_TYPE_H_

#include <string>

#include "src/ast/type/texture_type.h"

namespace tint {
namespace ast {
namespace type {

/// A depth texture type.
class DepthTexture : public Castable<DepthTexture, Texture> {
 public:
  ~DepthTexture() override;

  /// Constructor
  /// @param dim the dimensionality of the texture
  explicit DepthTexture(TextureDimension dim);

  /// Constructor that does not initialize any fields.
  /// Used by Clone() before calling CloneInto().
  explicit DepthTexture(ConstructForClone);

  /// Move constructor
  DepthTexture(DepthTexture&&);

  /// @returns the name for this type
  std::string type_name() const override;

  /// Clones this type and all transitive types using the `CloneContext` `ctx`.
  /// @param ctx the clone context
  /// @return the newly cloned type
  DepthTexture* Clone(CloneContext* ctx) const override;

 protected:
  /// Copies all state of this DepthTexture into @p n.
  /// @param ctx the clone context
  /// @param n the DepthTexture to copy state into
  void CloneInto(CloneContext* ctx, DepthTexture* n) const;
};

}  // namespace type
}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_TYPE_DEPTH_TEXTURE_TYPE_H_
