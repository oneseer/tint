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

#include "src/ast/statement.h"

#include <assert.h>

#include "src/ast/assignment_statement.h"
#include "src/ast/block_statement.h"
#include "src/ast/break_statement.h"
#include "src/ast/call_statement.h"
#include "src/ast/case_statement.h"
#include "src/ast/continue_statement.h"
#include "src/ast/discard_statement.h"
#include "src/ast/else_statement.h"
#include "src/ast/fallthrough_statement.h"
#include "src/ast/if_statement.h"
#include "src/ast/loop_statement.h"
#include "src/ast/return_statement.h"
#include "src/ast/switch_statement.h"
#include "src/ast/variable_decl_statement.h"

namespace tint {
namespace ast {

Statement::Statement() = default;

Statement::Statement(const Source& source) : Base(source) {}

Statement::Statement(Statement&&) = default;

Statement::~Statement() = default;

const char* Statement::Name() const {
  if (Is<ast::AssignmentStatement>()) {
    return "assignment statement";
  }
  if (Is<ast::BlockStatement>()) {
    return "block statement";
  }
  if (Is<ast::BreakStatement>()) {
    return "break statement";
  }
  if (Is<ast::CaseStatement>()) {
    return "case statement";
  }
  if (Is<ast::CallStatement>()) {
    return "function call";
  }
  if (Is<ast::ContinueStatement>()) {
    return "continue statement";
  }
  if (Is<ast::DiscardStatement>()) {
    return "discard statement";
  }
  if (Is<ast::ElseStatement>()) {
    return "else statement";
  }
  if (Is<ast::FallthroughStatement>()) {
    return "fallthrough statement";
  }
  if (Is<ast::IfStatement>()) {
    return "if statement";
  }
  if (Is<ast::LoopStatement>()) {
    return "loop statement";
  }
  if (Is<ast::ReturnStatement>()) {
    return "return statement";
  }
  if (Is<ast::SwitchStatement>()) {
    return "switch statement";
  }
  if (Is<ast::VariableDeclStatement>()) {
    return "variable declaration";
  }
  return "statement";
}

Statement::Statement(ConstructForClone) : Base(kConstructForClone) {}

void Statement::CloneInto(CloneContext* ctx, Statement* n) const {
  Base::CloneInto(ctx, n);
}

}  // namespace ast
}  // namespace tint
