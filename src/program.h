// Copyright 2021 The Tint Authors.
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

#ifndef SRC_PROGRAM_H_
#define SRC_PROGRAM_H_

#include <string>

#include "src/ast/function.h"
#include "src/symbol_table.h"
#include "src/type/type_manager.h"

namespace tint {

// Forward declarations
class CloneContext;
namespace ast {
class Module;
}

/// Program holds the AST, Type information and SymbolTable for a tint program.
class Program {
 public:
  /// ASTNodes is an alias to BlockAllocator<ast::Node>
  using ASTNodes = BlockAllocator<ast::Node>;

  /// Constructor
  Program();

  /// Move constructor
  /// [TEMPORARY] - Exists for making incremental changes.
  /// @param rhs the Program to move
  Program(Program&& rhs);

  /// Move constructor from builder
  /// @param builder the builder used to construct the program
  explicit Program(ProgramBuilder&& builder);

  /// Destructor
  ~Program();

  /// Move assignment operator
  /// [TEMPORARY] - Exists for making incremental changes.
  /// @param rhs the Program to move
  /// @return this Program
  Program& operator=(Program&& rhs);

  /// @returns a reference to the program's types
  const type::Manager& Types() const { return types_; }

  /// @returns a reference to the program's AST nodes storage
  const ASTNodes& Nodes() const { return nodes_; }

  /// @returns a reference to the program's AST root Module
  const ast::Module& AST() const { return *ast_; }

  /// @returns a reference to the program's SymbolTable
  const SymbolTable& Symbols() const { return symbols_; }

  /// @return a deep copy of this program
  Program Clone() const;

  /// @return a deep copy of this Program, as a ProgramBuilder
  ProgramBuilder CloneAsBuilder() const;

  /// @returns true if the program not missing information
  bool IsValid() const;

  /// @returns a string describing this program.
  std::string to_str() const;

 private:
  Program(const Program&) = delete;

  type::Manager types_;
  ASTNodes nodes_;
  ast::Module* ast_;
  SymbolTable symbols_;
};

}  // namespace tint

#endif  // SRC_PROGRAM_H_
