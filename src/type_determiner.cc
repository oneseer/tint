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

#include "src/type_determiner.h"

#include "src/ast/function.h"
#include "src/ast/statement.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/break_statement.h"
#include "src/ast/case_statement.h"
#include "src/ast/continue_statement.h"
#include "src/ast/else_statement.h"
#include "src/ast/if_statement.h"
#include "src/ast/loop_statement.h"
#include "src/ast/regardless_statement.h"
#include "src/ast/return_statement.h"
#include "src/ast/switch_statement.h"
#include "src/ast/unless_statement.h"
#include "src/ast/variable_decl_statement.h"
#include "src/ast/variable.h"

namespace tint {

TypeDeterminer::TypeDeterminer() = default;

TypeDeterminer::~TypeDeterminer() = default;

bool TypeDeterminer::Determine(ast::Module* mod) {
  for (const auto& var : mod->global_variables()) {
    variable_stack_.set_global(var->name(), var.get());
  }

  for (const auto& func : mod->functions()) {
    function_stack_[func->name()] = func.get();
  }

  if (!DetermineFunctions(mod->functions())) {
    return false;
  }
  return true;
}

bool TypeDeterminer::DetermineFunctions(
    const std::vector<std::unique_ptr<ast::Function>>& funcs) {
  for (const auto& func : funcs) {
    variable_stack_.push_scope();
    if (!DetermineFunction(func.get())) {
      return false;
    }
    variable_stack_.pop_scope();
  }
  return true;
}

bool TypeDeterminer::DetermineFunction(ast::Function* func) {
  return DetermineResultType(func->body());
}

bool TypeDeterminer::DetermineResultType(
    const std::vector<std::unique_ptr<ast::Statement>>& stmts) {
  for (const auto& stmt : stmts) {
    if (!DetermineResultType(stmt.get())) {
      return false;
    }
  }
  return true;
}

bool TypeDeterminer::DetermineResultType(ast::Statement* stmt) {
  if (stmt->IsAssign()) {
    auto a = stmt->AsAssign();
    return DetermineResultType(a->lhs()) && DetermineResultType(a->rhs());
  }
  if (stmt->IsBreak()) {
    auto b = stmt->AsBreak();
    return DetermineResultType(b->conditional());
  }
  if (stmt->IsCase()) {
    auto c = stmt->AsCase();
    return DetermineResultType(c->body());
  }
  if (stmt->IsContinue()) {
    auto c = stmt->AsContinue();
    return DetermineResultType(c->conditional());
  }
  if (stmt->IsElse()) {
    auto e = stmt->AsElse();
    return DetermineResultType(e->condition()) &&
           DetermineResultType(e->body());
  }
  if (stmt->IsFallthrough()) {
    return true;
  }
  if (stmt->IsIf()) {
    auto i = stmt->AsIf();
    if (!DetermineResultType(i->condition()) ||
           !DetermineResultType(i->body())) {
      return false;
    }

    for (const auto& else_stmt : i->else_statements()) {
      if (!DetermineResultType(else_stmt.get())) {
        return false;
      }
    }
    return true;
  }
  if (stmt->IsKill()) {
    return true;
  }
  if (stmt->IsLoop()) {
    auto l = stmt->AsLoop();
    return DetermineResultType(l->body()) &&
           DetermineResultType(l->continuing());
  }
  if (stmt->IsNop()) {
    return true;
  }
  if (stmt->IsRegardless()) {
    auto r = stmt->AsRegardless();
    return DetermineResultType(r->condition()) &&
           DetermineResultType(r->body());
  }
  if (stmt->IsReturn()) {
    auto r = stmt->AsReturn();
    return DetermineResultType(r->value());
  }
  if (stmt->IsSwitch()) {
    auto s = stmt->AsSwitch();
    if (!DetermineResultType(s->condition())) {
      return false;
    }
    for (const auto& case_stmt : s->body()) {
      if (!DetermineResultType(case_stmt.get())) {
        return false;
      }
    }
  }
  if (stmt->IsUnless()) {
    auto u = stmt->AsUnless();
    return DetermineResultType(u->condition()) &&
           DetermineResultType(u->body());
  }
  if (stmt->IsVariableDecl()) {
    auto v = stmt->AsVariableDecl();
    variable_stack_.set(v->variable()->name(), v->variable());
    return DetermineResultType(v->variable()->constructor());
  }

  error_ = "unknown statement type for type determination";
  return false;
}

bool TypeDeterminer::DetermineResultType(ast::Expression* expr) {
  // This is blindly called above, so in some cases the expression won't exist.
  if (!expr) {
    return true;
  }

  if (expr->IsArrayAccessor()) {
    auto ary = expr->AsArrayAccessor();
    ary->set_result_type(ary->type());
    return true;
  }
  if (expr->IsAs()) {
    auto as = expr->AsAs();
    as->set_result_type(as->type());
    return true;
  }
  if (expr->IsCall()) {
    auto c = expr->AsCall();
    return DetermineResultType(c->func());
  }
  if (expr->IsCast()) {
    auto cast = expr->AsCast();
    cast->set_result_type(cast->type());
    return true;
  }
  if (expr->IsIdentifier()) {
    auto ident = expr->AsIdentifier();
    if (ident->name().size() > 1) {
      // TODO(dsinclair): Handle imports
      error_ = "imports not handled in type determination";
      return false;
    }

    auto name = ident->name()[0];
    Variable* var;
    if (variable_stack_.get(name, &var)) {
      return var->type();
    }

    Function* func;
    if (function_stack_.get(name, &func)) {
      return func->return_type();
    }

    return true;
  }
  if (expr->IsConstructor()) {
    auto c = expr->AsConstructor();
    if (c->IsTypeConstructor()) {
      c->set_result_type(c->AsTypeConstructor()->type);
    } else {
      c->set_result_type(c->AsScalarConstructor()->literal()->type());
    }
    return true;
  }
  if (expr->IsMemberAccessor()) {
    // TODO(dsinclair) implement
    return true;
  }
  if (expr->IsRelational()) {
    auto r = expr->AsRelational();
    if (!DetermineResultType(r->lhs()) || !DetermineResultType(r->rhs())) {
      return false;
    }
    // differs by kind? .....

    return true;
  }
  if (expr->IsUnaryDerivative()) {
    auto d = expr->AsUnaryDerivative();
    // The result type must be the same as the type of the parameter.
    return DetermineResultType(d->param());
  }
  if (expr->IsUnaryMethod()) {
    // TODO(dsinclair) implement
    return true;
  }
  if (expr->IsUnaryOp()) {
    auto m = expr->AsUnaryOp();
    // Result type matches the parameter type.
    return DetermineResultType(m->expr());
  }
  error_ = "unknown expression for type determination";
  return false;
}

}  // namespace tint
