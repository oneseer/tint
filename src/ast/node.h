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

#ifndef SRC_AST_NODE_H_
#define SRC_AST_NODE_H_

#include <ostream>
#include <string>
#include <vector>

#include "src/source.h"

namespace tint {
namespace ast {

class Module;
namespace type {
class Type;
}

/// AST base class node
class Node {
 public:
  virtual ~Node();

  /// Clones this node and all transitive child nodes into the module |mod|.
  /// @param mod the module to clone this node and children into
  /// @return the newly cloned node
  virtual Node* Clone(Module* mod) const = 0;

  /// @returns the node source data
  const Source& source() const { return source_; }
  /// Sets the source data
  /// @param source the source data
  void set_source(const Source& source) { source_ = source; }

  /// @returns true if the node is valid
  virtual bool IsValid() const = 0;

  /// Writes a representation of the node to the output stream
  /// @param out the stream to write to
  /// @param indent number of spaces to indent the node when writing
  virtual void to_str(std::ostream& out, size_t indent) const = 0;

  /// Convenience wrapper around the |to_str| method.
  /// @returns the node as a string
  std::string str() const;

 protected:
  /// Create a new node
  Node();
  /// Create a new node
  /// @param source The input source for the node
  explicit Node(const Source& source);
  /// Move constructor
  Node(Node&&) = default;

  /// Writes indent into stream
  /// @param out the stream to write to
  /// @param indent the number of spaces to write
  void make_indent(std::ostream& out, size_t indent) const;

  /// A helper method for calling `Node* Clone(Module* mod)` on the Node `n` if
  /// it is not null. If `n` is null, then `Clone()` returns null.
  /// @param m the module to clone `n` into
  /// @param n the `Node` to clone (if not null)
  /// @return the cloned node
  template <typename T>
  static T* Clone(Module* m, const T* n) {
    return (n != nullptr) ? static_cast<T*>(n->Clone(m)) : nullptr;
  }

  /// A helper method for cloning each of the elements of the vector `v` into
  /// the module `m`.
  /// @param m the module to clone `v` into
  /// @param v the vector to clone
  /// @return the cloned vector
  template <typename T>
  static std::vector<T> Clone(Module* m, const std::vector<T>& v) {
    std::vector<T> out;
    out.reserve(v.size());
    for (auto& el : v) {
      out.emplace_back(Clone(m, el));
    }
    return out;
  }

  /// A helper method for cloning a `Source`.
  /// @param s the `Source` to clone
  /// @return the cloned source
  static Source Clone(Module*, const Source& s) { return s; }

  /// A helper method for cloning a `type::Type`.
  /// @param t the `Type` to clone
  /// @return the cloned type
  static type::Type* Clone(Module*, type::Type* t) { return t; }

 private:
  Node(const Node&) = delete;

  Source source_;
};

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_NODE_H_
