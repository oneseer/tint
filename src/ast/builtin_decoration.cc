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

#include "src/ast/builtin_decoration.h"

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {

constexpr const DecorationKind BuiltinDecoration::Kind;

BuiltinDecoration::BuiltinDecoration(Builtin builtin, const Source& source)
    : Base(Kind, source), builtin_(builtin) {}

BuiltinDecoration::~BuiltinDecoration() = default;

bool BuiltinDecoration::IsKind(DecorationKind kind) const {
  return kind == Kind || Base::IsKind(kind);
}

bool BuiltinDecoration::IsBuiltin() const {
  return true;
}

void BuiltinDecoration::to_str(std::ostream& out, size_t indent) const {
  make_indent(out, indent);
  out << "BuiltinDecoration{" << builtin_ << "}" << std::endl;
}

BuiltinDecoration* BuiltinDecoration::Clone(CloneContext* ctx) const {
  auto* cloned = ctx->mod->create<BuiltinDecoration>(Builtin::kNone, Source{});
  CloneInto(ctx, cloned);
  return cloned;
}

BuiltinDecoration::BuiltinDecoration(ConstructForClone)
    : Base(kConstructForClone) {}

void BuiltinDecoration::CloneInto(CloneContext* ctx,
                                  BuiltinDecoration* n) const {
  n->builtin_ = builtin_;
  Base::CloneInto(ctx, n);
}

}  // namespace ast
}  // namespace tint
