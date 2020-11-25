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

#include "src/ast/type/u32_type.h"

#include <memory>
#include <utility>

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {
namespace type {

U32Type::U32Type() = default;

U32Type::~U32Type() = default;

U32Type::U32Type(U32Type&&) = default;

bool U32Type::IsU32() const {
  return true;
}

std::string U32Type::type_name() const {
  return "__u32";
}

uint64_t U32Type::MinBufferBindingSize(MemoryLayout) const {
  return 4;
}

uint64_t U32Type::BaseAlignment(MemoryLayout) const {
  return 4;
}

U32Type* U32Type::Clone(CloneContext* ctx) const {
  auto cloned = std::make_unique<U32Type>(kConstructForClone);
  CloneInto(ctx, cloned.get());
  return ctx->mod->unique_type(std::move(cloned));
}

U32Type::U32Type(ConstructForClone) : Base(kConstructForClone) {}

void U32Type::CloneInto(CloneContext* ctx, U32Type* n) const {
  Base::CloneInto(ctx, n);
}

}  // namespace type
}  // namespace ast
}  // namespace tint
