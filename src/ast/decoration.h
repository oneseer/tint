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

#ifndef SRC_AST_DECORATION_H_
#define SRC_AST_DECORATION_H_

#include <utility>
#include <vector>

#include "src/ast/node.h"

namespace tint {
namespace ast {

/// The base class for all decorations
class Decoration : public Castable<Decoration, Node> {
 public:
  ~Decoration() override;

 protected:
  /// Constructor
  /// @param program_id the identifier of the program that owns this node
  /// @param source the source of this decoration
  Decoration(ProgramID program_id, const Source& source)
      : Base(program_id, source) {}
};

/// A list of decorations.
class DecorationList : public std::vector<Decoration*> {
 public:
  DecorationList() = default;
  DecorationList(const std::vector<Decoration*>& decos)
      : std::vector<ast::Decoration*>(decos) {}
  DecorationList(std::vector<Decoration*>&& decos)
      : std::vector<ast::Decoration*>(std::move(decos)) {}
  DecorationList(std::initializer_list<Decoration*>&& decos)
      : std::vector<ast::Decoration*>(decos) {}

  /// @returns true if the decoration list includes a decoration of type `T`
  template <typename T>
  bool Has() const {
    for (auto* deco : *this) {
      if (deco->Is<T>()) {
        return true;
      }
    }
    return false;
  }

  /// @returns a pointer to `T` if found, otherwise nullptr.
  template <typename T>
  T* Get() const {
    for (auto* deco : *this) {
      if (deco->Is<T>()) {
        return deco->As<T>();
      }
    }
    return nullptr;
  }
};

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_DECORATION_H_
