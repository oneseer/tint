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

#include "src/ast/type/multisampled_texture_type.h"

#include <cassert>
#include <memory>
#include <sstream>
#include <utility>

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {
namespace type {

MultisampledTextureType::MultisampledTextureType(TextureDimension dim,
                                                 Type* type)
    : TextureType(dim), type_(type) {
  assert(type_);
}

MultisampledTextureType::MultisampledTextureType(MultisampledTextureType&&) =
    default;

MultisampledTextureType::~MultisampledTextureType() = default;

bool MultisampledTextureType::IsMultisampled() const {
  return true;
}

std::string MultisampledTextureType::type_name() const {
  std::ostringstream out;
  out << "__multisampled_texture_" << dim() << type_->type_name();
  return out.str();
}

MultisampledTextureType* MultisampledTextureType::Clone(
    CloneContext* ctx) const {
  auto cloned =
      std::make_unique<MultisampledTextureType>(TextureDimension::k2d, nullptr);
  CloneInto(ctx, cloned.get());
  return ctx->mod->unique_type(std::move(cloned));
}

MultisampledTextureType::MultisampledTextureType(ConstructForClone)
    : Base(kConstructForClone) {}

void MultisampledTextureType::CloneInto(CloneContext* ctx,
                                        MultisampledTextureType* n) const {
  n->type_ = ctx->Clone(type_);
  Base::CloneInto(ctx, n);
}

}  // namespace type
}  // namespace ast
}  // namespace tint
