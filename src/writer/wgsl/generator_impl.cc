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

#include "src/writer/wgsl/generator_impl.h"

#include "src/ast/type/vector_type.h"
#include "src/ast/decorated_variable.h"
#include "src/ast/binding_decoration.h"
#include "src/ast/location_decoration.h"
#include "src/ast/set_decoration.h"
#include "src/ast/builtin_decoration.h"

namespace tint {
namespace writer {
namespace wgsl {

GeneratorImpl::GeneratorImpl() = default;

GeneratorImpl::~GeneratorImpl() = default;

bool GeneratorImpl::Generate(const ast::Module& module) {
  for (const auto& import : module.imports()) {
    HandleImport(import.get());
  }
  if (module.imports().size() > 0)
    out_ << std::endl;

  for (const auto& ep : module.entry_points()) {
    HandleEntryPoint(ep.get());
  }
  if (module.entry_points().size() > 0)
    out_ << std::endl;

  for (const auto& alias : module.alias_types()) {
    HandleAliasType(alias);
  }
  if (module.alias_types().size() > 0)
    out_ << std::endl;

  for (const auto& var : module.global_variables()) {
    HandleVariable(var.get());
  }
  if (module.global_variables().size() > 0)
    out_ << std::endl;

  return true;
}

void GeneratorImpl::HandleAliasType(const ast::type::AliasType* alias) {
  out_ << "type " << alias->name() << " = ";
  HandleType(alias->type());
  out_ << ";" << std::endl;
}

void GeneratorImpl::HandleEntryPoint(const ast::EntryPoint* ep) {
  out_ << "entry_point " << ep->stage() << " ";
  if (ep->name().size() > 0 && ep->name() != ep->function_name())
    out_ << R"(as ")" << ep->name() << R"(" )";

  out_ << "= " << ep->function_name() << ";" << std::endl;
}

void GeneratorImpl::HandleImport(const ast::Import* import) {
  out_ << R"(import ")" << import->path() << R"(" as )" << import->name() << ";"
       << std::endl;
}

void GeneratorImpl::HandleType(ast::type::Type* type) {
  if (type->IsF32()) {
    out_ << "f32";
  } else if (type->IsI32()) {
    out_ << "i32";
  } else if (type->IsU32()) {
    out_ << "u32";
  } else if (type->IsAlias()) {
    auto alias = type->AsAlias();
    out_ << alias->name();
  } else if (type->IsVector()) {
    auto vec = type->AsVector();
    out_ << "vec" << vec->size() << "<";
    HandleType(vec->type());
    out_ << ">";
  }
}

void GeneratorImpl::HandleVariable(ast::Variable* var) {
  if (var->IsDecorated())
    HandleVariableDecorations(var->AsDecorated());

  if (var->is_const()) {
    out_ << "const";
  } else {
    out_ << "var";
    if (var->storage_class() != ast::StorageClass::kNone) {
      out_ << "<" << var->storage_class() << ">";
    }
  }

  out_ << " " << var->name() << " : ";
  HandleType(var->type());

  if (var->initializer() != nullptr) {
    out_ << " = ";
    // HandleExpr(var-initializer());
  }
  out_ << ";" << std::endl;
}

void GeneratorImpl::HandleVariableDecorations(ast::DecoratedVariable* var) {
  out_ << "[[";
  bool first = true;
  for (const auto& deco : var->decorations()) {
    if (!first)
      out_ << ", ";
    first = false;

    if (deco->IsBinding()) {
      out_ << "binding " << deco->AsBinding()->value();
    } else if (deco->IsSet()) {
      out_ << "set " << deco->AsSet()->value();
    } else if (deco->IsLocation()) {
      out_ << "location " << deco->AsLocation()->value();
    } else if (deco->IsBuiltin()) {
      out_ << "builtin " << deco->AsBuiltin()->value();
    }
  }
  out_ << "]] ";
}

}  // namespace wgsl
}  // namespace writer
}  // namespace tint
