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

#include "src/ast/continue_statement.h"

#include "src/ast/clone_context.h"
#include "src/ast/module.h"

namespace tint {
namespace ast {

ContinueStatement::ContinueStatement() : Base() {}

ContinueStatement::ContinueStatement(const Source& source) : Base(source) {}

ContinueStatement::ContinueStatement(ContinueStatement&&) = default;

ContinueStatement::~ContinueStatement() = default;

bool ContinueStatement::IsContinue() const {
  return true;
}

ContinueStatement* ContinueStatement::Clone(CloneContext* ctx) const {
  auto* cloned = ctx->mod->create<ContinueStatement>();
  CloneInto(ctx, cloned);
  return cloned;
}

ContinueStatement::ContinueStatement(ConstructForClone)
    : Base(kConstructForClone) {}

void ContinueStatement::CloneInto(CloneContext* ctx,
                                  ContinueStatement* n) const {
  Base::CloneInto(ctx, n);
}

bool ContinueStatement::IsValid() const {
  return true;
}

void ContinueStatement::to_str(std::ostream& out, size_t indent) const {
  make_indent(out, indent);
  out << "Continue{}" << std::endl;
}

}  // namespace ast
}  // namespace tint
