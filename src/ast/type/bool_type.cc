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

#include "src/ast/type/bool_type.h"

#include <memory>
#include <utility>

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {
namespace type {

BoolType::BoolType() = default;

BoolType::~BoolType() = default;

bool BoolType::IsBool() const {
  return true;
}

std::string BoolType::type_name() const {
  return "__bool";
}

BoolType* BoolType::Clone(CloneContext* ctx) const {
  auto cloned = std::make_unique<BoolType>(kConstructForClone);
  CloneInto(ctx, cloned.get());
  return ctx->mod->unique_type(std::move(cloned));
}

BoolType::BoolType(ConstructForClone) : Base(kConstructForClone) {}

void BoolType::CloneInto(CloneContext* ctx, BoolType* n) const {
  Base::CloneInto(ctx, n);
}

}  // namespace type
}  // namespace ast
}  // namespace tint
