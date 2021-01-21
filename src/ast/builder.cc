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

#include "src/ast/builder.h"

#include "src/program_builder.h"

namespace tint {
namespace ast {

TypesBuilder::TypesBuilder(ProgramBuilder* pb)
    : bool_(pb->Create<type::Bool>()),
      f32(pb->Create<type::F32>()),
      i32(pb->Create<type::I32>()),
      u32(pb->Create<type::U32>()),
      void_(pb->Create<type::Void>()),
      builder(pb) {}

Builder::Builder(ProgramBuilder* pb) : builder(pb), ty(pb) {}

Builder::~Builder() = default;

Variable* Builder::Var(const std::string& name,
                       StorageClass storage,
                       type::Type* type) {
  return Var(name, storage, type, nullptr, {});
}

Variable* Builder::Var(const std::string& name,
                       StorageClass storage,
                       type::Type* type,
                       Expression* constructor,
                       VariableDecorationList decorations) {
  auto* var = create<Variable>(builder->Symbols().Register(name), storage, type,
                               false, constructor, decorations);
  OnVariableBuilt(var);
  return var;
}

Variable* Builder::Var(const Source& source,
                       const std::string& name,
                       StorageClass storage,
                       type::Type* type,
                       Expression* constructor,
                       VariableDecorationList decorations) {
  auto* var = create<Variable>(source, builder->Symbols().Register(name),
                               storage, type, false, constructor, decorations);
  OnVariableBuilt(var);
  return var;
}

Variable* Builder::Const(const std::string& name,
                         StorageClass storage,
                         type::Type* type) {
  return Const(name, storage, type, nullptr, {});
}

Variable* Builder::Const(const std::string& name,
                         StorageClass storage,
                         type::Type* type,
                         Expression* constructor,
                         VariableDecorationList decorations) {
  auto* var = create<Variable>(builder->Symbols().Register(name), storage, type,
                               true, constructor, decorations);
  OnVariableBuilt(var);
  return var;
}

Variable* Builder::Const(const Source& source,
                         const std::string& name,
                         StorageClass storage,
                         type::Type* type,
                         Expression* constructor,
                         VariableDecorationList decorations) {
  auto* var = create<Variable>(source, builder->Symbols().Register(name),
                               storage, type, true, constructor, decorations);
  OnVariableBuilt(var);
  return var;
}

const Program& Builder::BuildProgram() {
  if (program_) {
    return *program_;
  }

  ProgramBuilder* b = nullptr;
  std::swap(b, builder);
  program_ = std::make_unique<Program>(std::move(*b));
  return *program_;
}

BuilderWithModule::BuilderWithModule()
    : Builder(new ProgramBuilder()), builder_storage(builder) {}

BuilderWithModule::~BuilderWithModule() {}

}  // namespace ast
}  // namespace tint
