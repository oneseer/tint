// Copyright 2021 The Tint Authors.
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

#include "src/resolver/resolver.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <limits>
#include <utility>

#include "src/ast/alias.h"
#include "src/ast/array.h"
#include "src/ast/assignment_statement.h"
#include "src/ast/bitcast_expression.h"
#include "src/ast/break_statement.h"
#include "src/ast/call_statement.h"
#include "src/ast/continue_statement.h"
#include "src/ast/depth_texture.h"
#include "src/ast/disable_validation_decoration.h"
#include "src/ast/discard_statement.h"
#include "src/ast/fallthrough_statement.h"
#include "src/ast/for_loop_statement.h"
#include "src/ast/if_statement.h"
#include "src/ast/internal_decoration.h"
#include "src/ast/interpolate_decoration.h"
#include "src/ast/loop_statement.h"
#include "src/ast/matrix.h"
#include "src/ast/override_decoration.h"
#include "src/ast/pointer.h"
#include "src/ast/return_statement.h"
#include "src/ast/sampled_texture.h"
#include "src/ast/sampler.h"
#include "src/ast/storage_texture.h"
#include "src/ast/struct_block_decoration.h"
#include "src/ast/switch_statement.h"
#include "src/ast/traverse_expressions.h"
#include "src/ast/type_name.h"
#include "src/ast/unary_op_expression.h"
#include "src/ast/variable_decl_statement.h"
#include "src/ast/vector.h"
#include "src/ast/workgroup_decoration.h"
#include "src/sem/array.h"
#include "src/sem/atomic_type.h"
#include "src/sem/call.h"
#include "src/sem/depth_multisampled_texture_type.h"
#include "src/sem/depth_texture_type.h"
#include "src/sem/for_loop_statement.h"
#include "src/sem/function.h"
#include "src/sem/if_statement.h"
#include "src/sem/loop_statement.h"
#include "src/sem/member_accessor_expression.h"
#include "src/sem/multisampled_texture_type.h"
#include "src/sem/pointer_type.h"
#include "src/sem/reference_type.h"
#include "src/sem/sampled_texture_type.h"
#include "src/sem/sampler_type.h"
#include "src/sem/statement.h"
#include "src/sem/storage_texture_type.h"
#include "src/sem/struct.h"
#include "src/sem/switch_statement.h"
#include "src/sem/type_constructor.h"
#include "src/sem/type_conversion.h"
#include "src/sem/variable.h"
#include "src/utils/defer.h"
#include "src/utils/get_or_create.h"
#include "src/utils/math.h"
#include "src/utils/reverse.h"
#include "src/utils/scoped_assignment.h"
#include "src/utils/transform.h"

namespace tint {
namespace resolver {
namespace {

struct Global {
  explicit Global(const ast::Node* n) : node(n) {}
  const ast::Node* node;
  utils::UniqueVector<Global*> deps;
};

struct DependencyAnalysis {
 public:
  DependencyAnalysis(const SymbolTable& s, diag::List& d)
      : symbols(s), diagnostics(d) {}

  bool Run(const ast::Module& module) {
    PushLocalVariableScope();
    TINT_DEFER(PopLocalVariableScope());

    BlockAllocator<Global> allocator;

    for (auto* node : module.GlobalDeclarations()) {
      if (auto* td = node->As<ast::TypeDecl>()) {
        globals.emplace(td->name, allocator.Create(node));
        continue;
      }
      if (auto* func = node->As<ast::Function>()) {
        globals.emplace(func->symbol, allocator.Create(node));
        continue;
      }
      if (auto* var = node->As<ast::Variable>()) {
        globals.emplace(var->symbol, allocator.Create(node));
        continue;
      }
      UnhandledDecl(node);
    }

    for (auto& it : globals) {
      auto* global = it.second;
      TINT_SCOPED_ASSIGNMENT(current_global, global);

      if (auto* str = global->node->As<ast::Struct>()) {
        for (auto* member : str->members) {
          AddTypeDependency(member->type);
        }
        continue;
      }
      if (auto* alias = global->node->As<ast::Alias>()) {
        AddTypeDependency(alias->type);
        continue;
      }
      if (auto* func = global->node->As<ast::Function>()) {
        TraverseFunction(func);
        continue;
      }
      if (auto* var = global->node->As<ast::Variable>()) {
        if (var->constructor) {
          TraverseExpression(var->constructor);
        }
        continue;
      }
      UnhandledDecl(global->node);
    }

    return success;
  }

 private:
  void TraverseFunction(const ast::Function* func) {
    PushLocalVariableScope();
    TINT_DEFER(PopLocalVariableScope());

    for (auto* param : func->params) {
      AddLocalVariable(param);
      AddTypeDependency(param->type);
    }
    TraverseStatement(func->body);
    AddTypeDependency(func->return_type);
  }

  void TraverseStatements(const ast::StatementList& stmts) {
    for (auto* s : stmts) {
      TraverseStatement(s);
    }
  }

  void TraverseStatement(const ast::Statement* stmt) {
    if (stmt == nullptr) {
      return;
    }
    if (auto* b = stmt->As<ast::AssignmentStatement>()) {
      TraverseExpression(b->lhs);
      TraverseExpression(b->rhs);
      return;
    }
    if (auto* b = stmt->As<ast::BlockStatement>()) {
      PushLocalVariableScope();
      TINT_DEFER(PopLocalVariableScope());
      TraverseStatements(b->statements);
      return;
    }
    if (auto* r = stmt->As<ast::CallStatement>()) {
      TraverseExpression(r->expr);
      return;
    }
    if (auto* l = stmt->As<ast::ForLoopStatement>()) {
      PushLocalVariableScope();
      TINT_DEFER(PopLocalVariableScope());
      TraverseStatement(l->initializer);
      TraverseExpression(l->condition);
      TraverseStatement(l->initializer);
      return;
    }
    if (auto* l = stmt->As<ast::LoopStatement>()) {
      PushLocalVariableScope();
      TINT_DEFER(PopLocalVariableScope());

      TraverseStatements(l->body->statements);
      TraverseStatement(l->continuing);
      return;
    }
    if (auto* i = stmt->As<ast::IfStatement>()) {
      TraverseExpression(i->condition);
      TraverseStatement(i->body);
      for (auto* e : i->else_statements) {
        TraverseExpression(i->condition);
        TraverseStatement(e->body);
      }
      return;
    }
    if (auto* r = stmt->As<ast::ReturnStatement>()) {
      TraverseExpression(r->value);
      return;
    }
    if (auto* s = stmt->As<ast::SwitchStatement>()) {
      TraverseExpression(s->condition);
      for (auto* c : s->body) {
        for (auto* sel : c->selectors) {
          TraverseExpression(sel);
        }
        TraverseStatement(c->body);
      }
      return;
    }
    if (auto* v = stmt->As<ast::VariableDeclStatement>()) {
      AddLocalVariable(v->variable);
      AddTypeDependency(v->variable->type);
      TraverseExpression(v->variable->constructor);
      return;
    }
    if (stmt->IsAnyOf<ast::BreakStatement, ast::ContinueStatement,
                      ast::DiscardStatement, ast::FallthroughStatement>()) {
      return;
    }

    AddError("unknown statement type: " + std::string(stmt->TypeInfo().name),
             stmt->source);
    success = false;
  }

  void AddGlobalDependency(Symbol name,
                           Source source,
                           std::string kind = "symbol") {
    auto dep_it = globals.find(name);
    if (dep_it != globals.end()) {
      current_global->deps.add(dep_it->second);
    } else if (sem::ParseIntrinsicType(symbols.NameFor(name)) !=
               sem::IntrinsicType::kNone) {
      // Resolved to intrinsic.
    } else {
      AddError("unknown " + kind + ": '" + symbols.NameFor(name) + "'", source);
      success = false;
    }
  }

  void AddTypeDependency(const ast::Type* ty) {
    if (auto* tn = ty->As<ast::TypeName>()) {
      AddGlobalDependency(tn->name, tn->source, "type");
    }
  }

  void TraverseExpression(const ast::Expression* root) {
    if (!root) {
      return;
    }
    if (!ast::TraverseExpressions(
            root, diagnostics, [&](const ast::Expression* expr) {
              if (auto* ident = expr->As<ast::IdentifierExpression>()) {
                if (local_variables.back().count(ident->symbol) == 0) {
                  AddGlobalDependency(ident->symbol, ident->source,
                                      "identifier");
                }
              }
              if (auto* call = expr->As<ast::CallExpression>()) {
                if (call->target.name) {
                  AddGlobalDependency(call->target.name->symbol,
                                      call->target.name->source);
                }
                if (call->target.type) {
                  AddTypeDependency(call->target.type);
                }
              }
              return ast::TraverseAction::Descend;
            })) {
      success = false;
    }
  }

  void UnhandledDecl(const ast::Node* node) {
    TINT_UNREACHABLE(Resolver, diagnostics)
        << "unhandled global declaration: " << node->TypeInfo().name;
    success = false;
  }

  void AddError(const std::string& msg, const Source& source) const {
    diagnostics.add_error(diag::System::Resolver, msg, source);
  }

  void AddLocalVariable(const ast::Variable* var) {
    local_variables.back().emplace(var->symbol, var);
  }
  void PushLocalVariableScope() {
    local_variables.push_back(local_variables.empty() ? VariableMap{}
                                                      : local_variables.back());
  }
  void PopLocalVariableScope() { local_variables.pop_back(); }

  using VariableMap = std::unordered_map<Symbol, const ast::Variable*>;

  const SymbolTable& symbols;
  diag::List& diagnostics;
  std::unordered_map<Symbol, Global*> globals;
  bool success = true;
  Global* current_global = nullptr;
  std::vector<VariableMap> local_variables;
};

}  // namespace

bool Resolver::BuildDependencyGraph() {
  DependencyAnalysis da{builder_->Symbols(), builder_->Diagnostics()};
  return da.Run(builder_->AST());
}

}  // namespace resolver
}  // namespace tint
