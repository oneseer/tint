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

#include "src/ast/type/access_control_type.h"

#include <assert.h>
#include <memory>
#include <utility>

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {
namespace type {

AccessControlType::AccessControlType(AccessControl access, Type* subtype)
    : access_(access), subtype_(subtype) {
  assert(subtype_);
  assert(!subtype_->IsAccessControl());
}

AccessControlType::~AccessControlType() = default;

bool AccessControlType::IsAccessControl() const {
  return true;
}

std::string AccessControlType::type_name() const {
  std::string name = "__access_control_";
  switch (access_) {
    case AccessControl::kReadOnly:
      name += "read_only";
      break;
    case AccessControl::kWriteOnly:
      name += "write_only";
      break;
    case AccessControl::kReadWrite:
      name += "read_write";
      break;
  }
  return name + subtype_->type_name();
}

uint64_t AccessControlType::MinBufferBindingSize(
    MemoryLayout mem_layout) const {
  return subtype_->MinBufferBindingSize(mem_layout);
}

uint64_t AccessControlType::BaseAlignment(MemoryLayout mem_layout) const {
  return subtype_->BaseAlignment(mem_layout);
}

AccessControlType* AccessControlType::Clone(CloneContext* ctx) const {
  auto cloned =
      std::make_unique<AccessControlType>(AccessControl::kReadOnly, nullptr);
  CloneInto(ctx, cloned.get());
  return ctx->mod->unique_type(std::move(cloned));
}

AccessControlType::AccessControlType(ConstructForClone)
    : Base(kConstructForClone) {}

void AccessControlType::CloneInto(CloneContext* ctx,
                                  AccessControlType* n) const {
  n->access_ = access_;
  n->subtype_ = ctx->Clone(subtype_);
  Base::CloneInto(ctx, n);
}

}  // namespace type
}  // namespace ast
}  // namespace tint
