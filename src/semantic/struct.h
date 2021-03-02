// Copyright 2021 The Tint Authors.
//
// Licensed under the Apache License, Version 2.0(the "License");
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

#ifndef SRC_SEMANTIC_STRUCT_H_
#define SRC_SEMANTIC_STRUCT_H_

#include <stdint.h>

#include <vector>

#include "src/semantic/node.h"

namespace tint {

// Forward declarations
namespace ast {
class Struct;
class StructMember;
}  // namespace ast

namespace semantic {

class StructMember;

/// A vector of StructMember pointers.
using StructMemberList = std::vector<StructMember*>;

/// Struct holds the semantic information for structures.
class Struct : public Castable<Struct, Node> {
 public:
  /// Constructor
  /// @param declaration the AST declaration node
  /// @param members the structure members
  /// @param align the byte alignment of the structure
  /// @param size the byte size of the structure
  Struct(ast::Struct* declaration,
         StructMemberList members,
         uint32_t align,
         uint32_t size);

  /// Destructor
  ~Struct() override;

  /// @returns the AST declaration node
  ast::Struct* Declaration() const { return declaration_; }

  /// @returns the members of the structure
  const StructMemberList& Members() const { return members_; }

  /// @returns byte alignment of the structure
  uint32_t Align() const { return align_; }

  /// @returns byte size of the structure
  uint32_t Size() const { return size_; }

 private:
  ast::Struct* const declaration_;
  StructMemberList const members_;
  uint32_t const align_;
  uint32_t const size_;
};

/// StructMember holds the semantic information for structure members.
class StructMember : public Castable<StructMember, Node> {
 public:
  /// Constructor
  /// @param declaration the AST declaration node
  /// @param offset the byte offset from the base of the structure
  /// @param size the byte size
  StructMember(ast::StructMember* declaration, uint32_t offset, uint32_t size);

  /// Destructor
  ~StructMember() override;

  /// @returns the AST declaration node
  ast::StructMember* Declaration() const { return declaration_; }

  /// @returns byte offset from base of structure
  uint32_t Offset() const { return offset_; }

  /// @returns byte size
  uint32_t Size() const { return size_; }

 private:
  ast::StructMember* const declaration_;
  uint32_t const offset_;  // Byte offset from base of structure
  uint32_t const size_;    // Byte size
};

}  // namespace semantic
}  // namespace tint

#endif  // SRC_SEMANTIC_STRUCT_H_
