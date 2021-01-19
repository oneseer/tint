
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
#include "src/ast/nodes.h"
#include "src/symbol_table.h"
#include "src/type/type_manager.h"

namespace tint {

class CloneContext;
namespace ast {
class TranslationUnit;
}

class Program {
 public:
  Program();
  explicit Program(ProgramBuilder&&);

  /// @return a deep copy of this Program
  ProgramBuilder Clone() const;

  const type::Manager& Types() const { return types_; }
  const ast::Nodes& Nodes() const { return nodes_; }
  const ast::TranslationUnit& AST() const { return *ast_; }
  const SymbolTable& Symbols() const { return symbols_; }
  bool IsValid() const;

  std::string to_str() const;

 protected:
  type::Manager types_;
  ast::Nodes nodes_;
  ast::TranslationUnit* ast_;
  SymbolTable symbols_;
};

}  // namespace tint

#endif  // SRC_PROGRAM_H_
