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

#ifndef SRC_AST_VARIABLE_DECORATION_H_
#define SRC_AST_VARIABLE_DECORATION_H_

#include <memory>
#include <ostream>
#include <string>
#include <vector>

#include "src/ast/decoration.h"

namespace tint {
namespace ast {

class BindingDecoration;
class BuiltinDecoration;
class ConstantIdDecoration;
class LocationDecoration;
class SetDecoration;

/// A decoration attached to a variable
class VariableDecoration : public Castable<VariableDecoration, Decoration> {
 public:
  ~VariableDecoration() override;

  /// @return the decoration kind
  DecorationKind GetKind() override;

  /// @return the decoration kind
  static DecorationKind Kind();

 protected:
  /// Constructor
  /// @param source the source of this decoration
  explicit VariableDecoration(const Source& source);

  /// Constructor that does not initialize any fields.
  /// Used by Clone() before calling CloneInto().
  explicit VariableDecoration(ConstructForClone);

  /// Copies all state of this VariableDecoration into @p n.
  /// @param ctx the clone context
  /// @param n the VariableDecoration to copy state into
  void CloneInto(CloneContext* ctx, VariableDecoration* n) const;
};

/// A list of variable decorations
using VariableDecorationList = std::vector<VariableDecoration*>;

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_VARIABLE_DECORATION_H_
