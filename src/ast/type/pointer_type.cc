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

#include "src/ast/type/pointer_type.h"

#include <memory>
#include <utility>

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {
namespace type {

PointerType::PointerType(Type* subtype, StorageClass storage_class)
    : subtype_(subtype), storage_class_(storage_class) {}

bool PointerType::IsPointer() const {
  return true;
}

std::string PointerType::type_name() const {
  std::ostringstream out;
  out << "__ptr_" << storage_class_ << subtype_->type_name();
  return out.str();
}

PointerType::~PointerType() = default;

PointerType* PointerType::Clone(CloneContext* ctx) const {
  auto cloned = std::make_unique<PointerType>(kConstructForClone);
  CloneInto(ctx, cloned.get());
  return ctx->mod->unique_type(std::move(cloned));
}

PointerType::PointerType(ConstructForClone) : Base(kConstructForClone) {}

void PointerType::CloneInto(CloneContext* ctx, PointerType* n) const {
  n->subtype_ = ctx->Clone(subtype_);
  n->storage_class_ = storage_class_;
  Base::CloneInto(ctx, n);
}

}  // namespace type
}  // namespace ast
}  // namespace tint
