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

#ifndef SRC_AST_TYPEDECL_H_
#define SRC_AST_TYPEDECL_H_

#include <string>

#include "src/ast/type.h"

namespace tint {
namespace ast {

/// A named type declarartion type. Holds a name and pointer to a type.
class TypeDecl : public Castable<TypeDecl, Node> {
 public:
  /// Constructor
  /// @param program_id the identifier of the program that owns this node
  /// @param source the source of this node
  /// @param name the name of the declaration
  /// @param type the type of the declaration
  TypeDecl(ProgramID program_id,
           const Source& source,
           const Symbol& name,
           Type* type);
  /// Move constructor
  TypeDecl(TypeDecl&&);
  /// Destructor
  ~TypeDecl() override;

  /// @returns the TypeDecl symbol
  Symbol name() const { return name_; }
  /// @returns the TypeDecl type
  Type* type() const { return type_; }

  /// Writes a representation of the node to the output stream
  /// @param sem the semantic info for the program
  /// @param out the stream to write to
  /// @param indent number of spaces to indent the node when writing
  void to_str(const sem::Info& sem,
              std::ostream& out,
              size_t indent) const override;

  /// Clones this node and all transitive nodes using the `CloneContext` `ctx`.
  /// @param ctx the clone context
  /// @return the newly cloned node
  TypeDecl* Clone(CloneContext* ctx) const override;

 private:
  Symbol const name_;
  Type* const type_;
};

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_TYPEDECL_H_
