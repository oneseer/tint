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

#include "src/ast/bitcast_expression.h"

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {

BitcastExpression::BitcastExpression() : Expression() {}

BitcastExpression::BitcastExpression(type::Type* type, Expression* expr)
    : Base(), type_(type), expr_(expr) {}

BitcastExpression::BitcastExpression(const Source& source,
                                     type::Type* type,
                                     Expression* expr)
    : Base(source), type_(type), expr_(expr) {}

BitcastExpression::BitcastExpression(BitcastExpression&&) = default;
BitcastExpression::~BitcastExpression() = default;

bool BitcastExpression::IsBitcast() const {
  return true;
}

BitcastExpression* BitcastExpression::Clone(CloneContext* ctx) const {
  auto* cloned = ctx->mod->create<BitcastExpression>();
  CloneInto(ctx, cloned);
  return cloned;
}

BitcastExpression::BitcastExpression(ConstructForClone)
    : Base(kConstructForClone) {}

void BitcastExpression::CloneInto(CloneContext* ctx,
                                  BitcastExpression* n) const {
  n->type_ = ctx->Clone(type_);
  n->expr_ = ctx->Clone(expr_);
  Base::CloneInto(ctx, n);
}

bool BitcastExpression::IsValid() const {
  if (expr_ == nullptr || !expr_->IsValid())
    return false;
  return type_ != nullptr;
}

void BitcastExpression::to_str(std::ostream& out, size_t indent) const {
  make_indent(out, indent);
  out << "Bitcast[" << result_type_str() << "]<" << type_->type_name() << ">{"
      << std::endl;
  expr_->to_str(out, indent + 2);
  make_indent(out, indent);
  out << "}" << std::endl;
}

}  // namespace ast
}  // namespace tint
