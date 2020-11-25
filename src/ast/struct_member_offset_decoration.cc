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

#include "src/ast/struct_member_offset_decoration.h"

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {

constexpr const DecorationKind StructMemberOffsetDecoration::Kind;

StructMemberOffsetDecoration::StructMemberOffsetDecoration(uint32_t offset,
                                                           const Source& source)
    : Base(Kind, source), offset_(offset) {}

bool StructMemberOffsetDecoration::IsKind(DecorationKind kind) const {
  return kind == Kind || Base::IsKind(kind);
}

bool StructMemberOffsetDecoration::IsOffset() const {
  return true;
}

StructMemberOffsetDecoration::~StructMemberOffsetDecoration() = default;

void StructMemberOffsetDecoration::to_str(std::ostream& out,
                                          size_t indent) const {
  make_indent(out, indent);
  out << "offset " << std::to_string(offset_);
}

StructMemberOffsetDecoration::StructMemberOffsetDecoration(ConstructForClone)
    : Base(kConstructForClone) {}

StructMemberOffsetDecoration* StructMemberOffsetDecoration::Clone(
    CloneContext* ctx) const {
  auto* cloned =
      ctx->mod->create<StructMemberOffsetDecoration>(kConstructForClone);
  CloneInto(ctx, cloned);
  return cloned;
}

void StructMemberOffsetDecoration::CloneInto(
    CloneContext* ctx,
    StructMemberOffsetDecoration* n) const {
  n->offset_ = offset_;
  Base::CloneInto(ctx, n);
}

}  // namespace ast
}  // namespace tint
