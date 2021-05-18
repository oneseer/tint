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

#include "src/transform/private_globals_by_param.h"

#include <unordered_set>
#include <utility>
#include <vector>

#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/call.h"
#include "src/sem/function.h"
#include "src/sem/statement.h"
#include "src/sem/variable.h"
#include "src/symbol.h"

namespace tint {
namespace transform {

namespace {

void CloneDependentTypes(CloneContext& ctx,
                         const ast::TypeName* src_type_name) {
  Symbol src_sym = src_type_name->name();
  Symbol dst_sym = ctx.Clone(src_sym);
  if (ctx.dst->AST().LookupType(dst_sym)) {
    return;  // Type already registered
  }

  auto* src_nt = ctx.src->AST().LookupType(src_sym);
  if (!src_nt) {
    TINT_ICE(ctx.dst->Diagnostics())
        << "Source program does not contain the named type: '"
        << ctx.src->Symbols().NameFor(src_sym) << "'";
    return;
  }

  if (auto* alias = src_nt->As<ast::Alias>()) {
    if (auto* tn = alias->type()->As<ast::TypeName>()) {
      CloneDependentTypes(ctx, tn);
    }
  } else if (auto* str = src_nt->As<ast::Struct>()) {
    for (auto* member : str->members()) {
      if (auto* tn = member->type()->As<ast::TypeName>()) {
        CloneDependentTypes(ctx, tn);
      }
    }
  } else {
    TINT_UNREACHABLE(ctx.dst->Diagnostics())
        << "Unhandled NamedType: '" << src_nt->TypeInfo().name << "'";
    return;
  }

  auto* dst_nt = ctx.Clone(const_cast<ast::NamedType*>(src_nt));
  ctx.dst->AST().AddConstructedType(const_cast<ast::NamedType*>(dst_nt));
  ctx.Remove(ctx.src->AST().GlobalDeclarations(), src_nt);
}

}  // namespace

PrivateGlobalsByParam::PrivateGlobalsByParam() = default;

PrivateGlobalsByParam::~PrivateGlobalsByParam() = default;

Output PrivateGlobalsByParam::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);

  // Find all the module-scope var declarations of storage class `private`.
  std::unordered_set<const ast::Variable*> global_variables;
  std::vector<ast::StructMember*> global_struct_members;
  std::vector<const ast::Variable*> global_variables_with_init;
  for (auto* var : in->AST().GlobalVariables()) {
    if (!var->is_const()) {
      auto* sem = in->Sem().Get(var);
      if (sem->StorageClass() == ast::StorageClass::kPrivate) {
        global_variables.emplace(var);

        // Make sure that all the transitive named types in use by the globals
        // are cloned and inserted at the top of the new program. This ensures
        // these types are declared before usage.
        if (auto* tn = var->type()->As<ast::TypeName>()) {
          CloneDependentTypes(ctx, tn);
        }

        // If the variable had an initializer, remember it - we'll need to
        // initialize the global structure field with this expression
        if (var->constructor()) {
          global_variables_with_init.emplace_back(var);
        }

        // Don't generate the global variable
        ctx.Remove(in->AST().GlobalDeclarations(), var);

        // Create a structure member for the global
        auto name = ctx.Clone(var->symbol());
        auto* ty = ctx.Clone(var->type());
        global_struct_members.emplace_back(ctx.dst->Member(name, ty));
      }
    }
  }

  if (global_variables.empty()) {
    // No globals found. Nothing to do.
    ctx.Clone();
    return Output(Program(std::move(out)));
  }

  // Construct a new structure that'll hold all the globals
  auto global_struct_name = ctx.dst->Symbols().New("Globals");
  auto globals_var_name = ctx.dst->Symbols().New("globals");
  ctx.dst->Structure(global_struct_name, std::move(global_struct_members));

  // Add 'Globals' var declaration to the start of each entry point,
  // initializing the fields if they had an initializer.
  // Add a 'Globals' pointer as a new first function parameter to all non-entry
  // points.
  for (auto* func : in->AST().Functions()) {
    auto* globals_ty = ctx.dst->create<ast::TypeName>(global_struct_name);
    if (func->IsEntryPoint()) {
      // Declare the globals variable
      auto* decl = ctx.dst->Decl(ctx.dst->Var(globals_var_name, globals_ty));
      ctx.InsertFront(func->body()->statements(), decl);

      // Initialize the global variable
      for (auto* var : global_variables_with_init) {
        auto name = ctx.Clone(var->symbol());
        auto* globals = ctx.dst->Expr(globals_var_name);
        auto* global = ctx.dst->MemberAccessor(globals, name);
        auto* init = ctx.Clone(var->constructor());
        auto* assignment = ctx.dst->Assign(global, init);
        ctx.InsertFront(func->body()->statements(), assignment);
      }
    } else {
      auto* param = ctx.dst->Param(
          globals_var_name,
          ctx.dst->ty.pointer(globals_ty, ast::StorageClass::kFunction));
      ctx.InsertFront(func->params(), param);
    }
  }

  ctx.ReplaceAll([&](ast::CallExpression* call_expr) -> ast::Expression* {
    if (auto* call = in->Sem().Get(call_expr)) {
      if (call->Target()->Is<sem::Function>()) {
        ast::Expression* globals = ctx.dst->Expr(globals_var_name);
        if (call->Stmt()->Function()->IsEntryPoint()) {
          globals = ctx.dst->AddressOf(globals);
        }

        ast::ExpressionList args;
        args.emplace_back(globals);
        for (auto* arg : call_expr->params()) {
          args.emplace_back(ctx.Clone(arg));
        }

        auto* func = ctx.Clone(call_expr->func());
        return ctx.dst->create<ast::CallExpression>(func, std::move(args));
      }
    }
    return nullptr;
  });

  ctx.ReplaceAll([&](ast::IdentifierExpression* ident) -> ast::Expression* {
    if (auto* vu = in->Sem().Get<sem::VariableUser>(ident)) {
      auto* var = vu->Variable()->Declaration();
      if (global_variables.count(var)) {
        // Replace with member access on the Globals var / parameter
        ast::Expression* globals = ctx.dst->Expr(globals_var_name);
        // If we're in an entry point 'globals' is a var of type Globals,
        // otherwise it's a pointer that needs dereferencing.
        if (!vu->Stmt()->Function()->IsEntryPoint()) {
          globals = ctx.dst->Deref(globals);
        }
        auto name = ctx.Clone(var->symbol());
        return ctx.dst->MemberAccessor(globals, name);
      }
    }
    return nullptr;
  });

  ctx.Clone();

  return Output(Program(std::move(out)));
}

}  // namespace transform
}  // namespace tint
