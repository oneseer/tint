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

#ifndef SRC_AST_LOCATION_DECORATION_H_
#define SRC_AST_LOCATION_DECORATION_H_

#include <stddef.h>

#include "src/ast/variable_decoration.h"

namespace tint {
namespace ast {

/// A location decoration
class LocationDecoration : public VariableDecoration {
  using Base = VariableDecoration;

 public:
  /// The kind of decoration that this type represents
  static constexpr const DecorationKind Kind = DecorationKind::kLocation;

  /// constructor
  /// @param value the location value
  /// @param source the source of this decoration
  explicit LocationDecoration(uint32_t value, const Source& source);
  ~LocationDecoration() override;

  /// Constructor that does not initialize any fields.
  /// Used by Clone() before calling CloneInto().
  explicit LocationDecoration(ConstructForClone);

  /// @param kind the decoration kind
  /// @return true if this Decoration is of the (or derives from) the given
  /// kind.
  bool IsKind(DecorationKind kind) const override;

  /// @returns true if this is a location decoration
  bool IsLocation() const override;

  /// @returns the location value
  uint32_t value() const { return value_; }

  /// Outputs the decoration to the given stream
  /// @param out the stream to write to
  /// @param indent number of spaces to indent the node when writing
  void to_str(std::ostream& out, size_t indent) const override;

  /// Clones this node and all transitive child nodes using the `CloneContext`
  /// `ctx`.
  /// @note Semantic information such as resolved expression type and intrinsic
  /// information is not cloned.
  /// @param ctx the clone context
  /// @return the newly cloned node
  LocationDecoration* Clone(CloneContext* ctx) const override;

 protected:
  /// Copies all state of this LocationDecoration into @p n.
  /// @param ctx the clone context
  /// @param n the LocationDecoration to copy state into
  void CloneInto(CloneContext* ctx, LocationDecoration* n) const;

 private:
  uint32_t value_;
};

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_LOCATION_DECORATION_H_
