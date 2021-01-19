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

#include "src/ast/translation_unit_builder.h"

#include "src/type/alias_type.h"
#include "src/type/struct_type.h"

namespace tint {
namespace ast {

TranslationUnitBuilder::TranslationUnitBuilder() = default;
TranslationUnitBuilder::TranslationUnitBuilder(TranslationUnitBuilder&&) =
    default;
TranslationUnitBuilder::~TranslationUnitBuilder() = default;

TranslationUnitBuilder& TranslationUnitBuilder::operator=(
    TranslationUnitBuilder&&) = default;

bool TranslationUnitBuilder::IsValid() const {
  for (auto* var : global_variables_) {
    if (var == nullptr || !var->IsValid()) {
      return false;
    }
  }
  for (auto* const ty : constructed_types_) {
    if (ty == nullptr) {
      return false;
    }
    if (auto* alias = ty->As<type::Alias>()) {
      if (alias->type() == nullptr) {
        return false;
      }
      if (auto* str = alias->type()->As<type::Struct>()) {
        if (!str->symbol().IsValid()) {
          return false;
        }
      }
    } else if (auto* str = ty->As<type::Struct>()) {
      if (!str->symbol().IsValid()) {
        return false;
      }
    } else {
      return false;
    }
  }
  for (auto* func : functions_) {
    if (func == nullptr || !func->IsValid()) {
      return false;
    }
  }
  return true;
}

}  // namespace ast
}  // namespace tint
