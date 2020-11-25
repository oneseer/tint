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

#ifndef SRC_AST_CONTINUE_STATEMENT_H_
#define SRC_AST_CONTINUE_STATEMENT_H_

#include <memory>
#include <utility>

#include "src/ast/statement.h"

namespace tint {
namespace ast {

/// An continue statement
class ContinueStatement : public Statement {
  using Base = Statement;

 public:
  /// Constructor
  ContinueStatement();
  /// Constructor
  /// @param source the continue statement source
  explicit ContinueStatement(const Source& source);

  /// Constructor that does not initialize any fields.
  /// Used by Clone() before calling CloneInto().
  explicit ContinueStatement(ConstructForClone);

  /// Move constructor
  ContinueStatement(ContinueStatement&&);
  ~ContinueStatement() override;

  /// @returns true if this is an continue statement
  bool IsContinue() const override;

  /// Clones this node and all transitive child nodes using the `CloneContext`
  /// `ctx`.
  /// @note Semantic information such as resolved expression type and intrinsic
  /// information is not cloned.
  /// @param ctx the clone context
  /// @return the newly cloned node
  ContinueStatement* Clone(CloneContext* ctx) const override;

  /// @returns true if the node is valid
  bool IsValid() const override;

  /// Writes a representation of the node to the output stream
  /// @param out the stream to write to
  /// @param indent number of spaces to indent the node when writing
  void to_str(std::ostream& out, size_t indent) const override;

 protected:
  /// Copies all state of this ContinueStatement into @p n.
  /// @param ctx the clone context
  /// @param n the ContinueStatement to copy state into
  void CloneInto(CloneContext* ctx, ContinueStatement* n) const;

 private:
  ContinueStatement(const ContinueStatement&) = delete;
};

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_CONTINUE_STATEMENT_H_
