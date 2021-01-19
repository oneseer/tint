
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

#ifndef SRC_PROGRAM_BUILDER_H_
#define SRC_PROGRAM_BUILDER_H_

#include <utility>

#include "src/ast/nodes.h"
#include "src/ast/translation_unit_builder.h"
#include "src/program.h"
#include "src/symbol_table.h"
#include "src/type/type_manager.h"

namespace tint {

class CloneContext;

/// ProgramBuilder is a mutable builder for a Program.
/// To construct a Program, populate the builder and then `std::move` it to a
/// Program.
class ProgramBuilder {
 public:
  /// Constructor
  ProgramBuilder();

  /// Move constructor
  ProgramBuilder(ProgramBuilder&&);

  /// Move assignment operator
  /// @param rhs the Builder to move
  /// @return this Builder
  ProgramBuilder& operator=(ProgramBuilder&& rhs);

  /// Destructor
  ~ProgramBuilder();

  /// @returns a reference to the program's types
  type::Manager& Types() { return types_; }

  /// @returns a reference to the program's AST nodes storage
  ast::Nodes& Nodes() { return nodes_; }

  /// @returns a reference to the program's AST root TranslationUnitBuilder
  ast::TranslationUnitBuilder& AST() { return ast_; }

  /// @returns a reference to the program's SymbolTable
  SymbolTable& Symbols() { return symbols_; }

  /// Creates a new Node owned by the Module. When the Module is
  /// destructed, the Node will also be destructed.
  /// @param args the arguments to pass to the type constructor
  /// @returns the node pointer
  template <typename T, typename... ARGS>
  traits::EnableIfIsType<T, ast::Node>* Create(ARGS&&... args) {
    return nodes_.Create<T>(std::forward<ARGS>(args)...);
  }

  /// Creates a new type::Type owned by the Module.
  /// When the Module is destructed, owned Module and the returned
  /// `Type` will also be destructed.
  /// Types are unique (de-aliased), and so calling Create() for the same `T`
  /// and arguments will return the same pointer.
  /// @warning Use this method to acquire a type only if all of its type
  /// information is provided in the constructor arguments `args`.<br>
  /// If the type requires additional configuration after construction that
  /// affect its fundamental type, build the type with `std::make_unique`, make
  /// any necessary alterations and then call unique_type() instead.
  /// @param args the arguments to pass to the type constructor
  /// @returns the de-aliased type pointer
  template <typename T, typename... ARGS>
  traits::EnableIfIsType<T, type::Type>* Create(ARGS&&... args) {
    static_assert(std::is_base_of<type::Type, T>::value,
                  "T does not derive from type::Type");
    return types_.Get<T>(std::forward<ARGS>(args)...);
  }

  /// DEPRECATED Alias for Create().
  /// @param args the arguments to pass to the type constructor
  /// @returns the created object pointer
  template <typename T, typename... ARGS>
  T* create(ARGS&&... args) {
    return Create<T>(std::forward<ARGS>(args)...);
  }

 private:
  type::Manager types_;
  ast::Nodes nodes_;
  ast::TranslationUnitBuilder ast_;
  SymbolTable symbols_;
};

}  // namespace tint

#endif  // SRC_PROGRAM_BUILDER_H_
