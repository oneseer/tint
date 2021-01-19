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

#ifndef SRC_AST_TRANSLATION_UNIT_BUILDER_H_
#define SRC_AST_TRANSLATION_UNIT_BUILDER_H_

#include <vector>

#include "src/ast/function.h"
#include "src/ast/node.h"
#include "src/ast/variable.h"
#include "src/type/type.h"

namespace tint {
namespace ast {

/// TranslationUnitBuilder is a mutable builder for a TranslationUnit.
class TranslationUnitBuilder {
 public:
  /// Constructor
  TranslationUnitBuilder();
  /// Move constructor
  /// @param builder the builder to move
  TranslationUnitBuilder(TranslationUnitBuilder&& builder);
  /// Destructor
  ~TranslationUnitBuilder();

  /// Move assignment operator
  /// @param builder the builder to move
  /// @returns this TranslationUnitBuilder
  TranslationUnitBuilder& operator=(TranslationUnitBuilder&& builder);

  /// Add a global variable to the Builder
  /// @param var the variable to add
  void AddGlobalVariable(ast::Variable* var) {
    global_variables_.push_back(var);
  }

  /// @returns the global variables for the translation unit
  const VariableList& GlobalVariables() const { return global_variables_; }

  /// Adds a constructed type to the Builder.
  /// The type must be an alias or a struct.
  /// @param type the constructed type to add
  void AddConstructedType(type::Type* type) {
    constructed_types_.push_back(type);
  }

  /// @returns the constructed types in the translation unit
  const std::vector<type::Type*>& ConstructedTypes() const {
    return constructed_types_;
  }

  /// @returns the functions declared in the translation unit
  FunctionList& Functions() { return functions_; }

  /// @returns true if all required fields in the AST are present.
  bool IsValid() const;

 private:
  std::vector<type::Type*> constructed_types_;
  FunctionList functions_;
  VariableList global_variables_;
};

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_TRANSLATION_UNIT_BUILDER_H_
