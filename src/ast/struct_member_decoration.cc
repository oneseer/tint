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

#include "src/ast/struct_member_decoration.h"

#include <assert.h>

#include "src/ast/struct_member_offset_decoration.h"

namespace tint {
namespace ast {

StructMemberDecoration::StructMemberDecoration(const Source& source)
    : Base(source) {}

StructMemberDecoration::~StructMemberDecoration() = default;

DecorationKind StructMemberDecoration::GetKind() {
  return Kind();
}

DecorationKind StructMemberDecoration::Kind() {
  return DecorationKind::kStructMember;
}

StructMemberDecoration::StructMemberDecoration(ConstructForClone)
    : Base(kConstructForClone) {}

void StructMemberDecoration::CloneInto(CloneContext* ctx,
                                       StructMemberDecoration* n) const {
  Base::CloneInto(ctx, n);
}

}  // namespace ast
}  // namespace tint
