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

U32::U32() = default;

U32::~U32() = default;

U32::U32(U32&&) = default;

std::string U32::type_name() const {
  return "__u32";
}

uint64_t U32::MinBufferBindingSize(MemoryLayout) const {
  return 4;
}

uint64_t U32::BaseAlignment(MemoryLayout) const {
  return 4;
}

U32* U32::Clone(CloneContext* ctx) const {
  auto cloned = std::make_unique<U32>(kConstructForClone);
  CloneInto(ctx, cloned.get());
  return ctx->mod->unique_type(std::move(cloned));
}

U32::U32(ConstructForClone) : Base(kConstructForClone) {}

void U32::CloneInto(CloneContext* ctx, U32* n) const {
  Base::CloneInto(ctx, n);
}

}  // namespace type
}  // namespace ast
}  // namespace tint
