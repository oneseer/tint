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

#include "src/ast/location_decoration.h"

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {

constexpr const DecorationKind LocationDecoration::Kind;

LocationDecoration::LocationDecoration(uint32_t val, const Source& source)
    : Base(Kind, source), value_(val) {}

LocationDecoration::~LocationDecoration() = default;

bool LocationDecoration::IsKind(DecorationKind kind) const {
  return kind == Kind || Base::IsKind(kind);
}

bool LocationDecoration::IsLocation() const {
  return true;
}

void LocationDecoration::to_str(std::ostream& out, size_t indent) const {
  make_indent(out, indent);
  out << "LocationDecoration{" << value_ << "}" << std::endl;
}

LocationDecoration* LocationDecoration::Clone(CloneContext* ctx) const {
  auto* cloned = ctx->mod->create<LocationDecoration>(kConstructForClone);
  CloneInto(ctx, cloned);
  return cloned;
}

LocationDecoration::LocationDecoration(ConstructForClone)
    : Base(kConstructForClone) {}

void LocationDecoration::CloneInto(CloneContext* ctx,
                                   LocationDecoration* n) const {
  n->value_ = value_;
  Base::CloneInto(ctx, n);
}

}  // namespace ast
}  // namespace tint
