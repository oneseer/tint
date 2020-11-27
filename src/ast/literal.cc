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

#include "src/ast/literal.h"

#include <assert.h>

#include "src/ast/bool_literal.h"
#include "src/ast/clone_context.h"
#include "src/ast/float_literal.h"
#include "src/ast/int_literal.h"
#include "src/ast/null_literal.h"
#include "src/ast/sint_literal.h"
#include "src/ast/uint_literal.h"

namespace tint {
namespace ast {

Literal::Literal(ast::type::Type* type) : type_(type) {}

Literal::~Literal() = default;

bool Literal::IsValid() const {
  return true;
}

void Literal::to_str(std::ostream& out, size_t indent) const {
  make_indent(out, indent);
  out << to_str();
}

Literal::Literal(ConstructForClone) : Base(kConstructForClone) {}

void Literal::CloneInto(CloneContext* ctx, Literal* n) const {
  n->type_ = ctx->Clone(type_);
  Base::CloneInto(ctx, n);
}

}  // namespace ast
}  // namespace tint
