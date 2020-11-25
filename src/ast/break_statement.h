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

#ifndef SRC_AST_BREAK_STATEMENT_H_
#define SRC_AST_BREAK_STATEMENT_H_

#include "src/ast/statement.h"

namespace tint {
namespace ast {

/// An break statement
class BreakStatement : public Statement {
  using Base = Statement;

 public:
  /// Constructor
  BreakStatement();
  /// Constructor
  /// @param source the break statement source
  explicit BreakStatement(const Source& source);
  /// Move constructor
  BreakStatement(BreakStatement&&);
  ~BreakStatement() override;

  /// Constructor that does not initialize any fields.
  /// Used by Clone() before calling CloneInto().
  explicit BreakStatement(ConstructForClone);

  /// @returns true if this is an break statement
  bool IsBreak() const override;

  /// Clones this node and all transitive child nodes using the `CloneContext`
  /// `ctx`.
  /// @note Semantic information such as resolved expression type and intrinsic
  /// information is not cloned.
  /// @param ctx the clone context
  /// @return the newly cloned node
  BreakStatement* Clone(CloneContext* ctx) const override;

  /// @returns true if the node is valid
  bool IsValid() const override;

  /// Writes a representation of the node to the output stream
  /// @param out the stream to write to
  /// @param indent number of spaces to indent the node when writing
  void to_str(std::ostream& out, size_t indent) const override;

 protected:
  /// Copies all state of this BreakStatement into @p n.
  /// @param ctx the clone context
  /// @param n the BreakStatement to copy state into
  void CloneInto(CloneContext* ctx, BreakStatement* n) const;

 private:
  BreakStatement(const BreakStatement&) = delete;
};

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_BREAK_STATEMENT_H_
