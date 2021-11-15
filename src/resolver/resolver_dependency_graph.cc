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

#define DUMP_DEPENDENCY_GRAPH 0

namespace tint {
namespace resolver {
namespace {

// Forward declaration
struct Global;

/// Dependency describes a use of a global from another global
struct Dependency {
  /// The global being referenced
  const Global* global = nullptr;
  /// The source of the symbol that creates the reference to #global
  Source source;
  /// A string describing how the global is referenced. e.g. 'calls'
  const char* action = nullptr;

  /// Equality operator
  bool operator==(const Dependency& d) const { return global == d.global; }
  /// Hashing function
  struct Hasher {
    inline std::size_t operator()(const Dependency& d) const {
      return utils::Hash(d.global);
    }
  };
};

/// Global describes a module-scope variable, type or function.
struct Global {
  explicit Global(const ast::Node* n) : node(n) {}

  /// The declaration ast::Node
  const ast::Node* node;
  /// A list of dependencies that this global depends on
  utils::UniqueVector<Dependency, Dependency::Hasher> deps;
};

/// A map of global name to Global
using GlobalMap = std::unordered_map<Symbol, Global*>;

/// Raises an ICE that a global ast::Node declaration type was not handled by
/// this system.
void UnhandledDecl(diag::List& diagnostics, const ast::Node* node) {
  TINT_UNREACHABLE(Resolver, diagnostics)
      << "unhandled global declaration: " << node->TypeInfo().name;
}

/// Raises an error diagnostic with the given message and source.
void AddError(diag::List& diagnostics,
              const std::string& msg,
              const Source& source) {
  diagnostics.add_error(diag::System::Resolver, msg, source);
}

/// Raises a node diagnostic with the given message and source.
void AddNote(diag::List& diagnostics,
             const std::string& msg,
             const Source& source) {
  diagnostics.add_note(diag::System::Resolver, msg, source);
}

/// DependencyScanner is used to traverse a module to build the list of
/// global-to-global dependencies.
struct DependencyScanner {
  /// Constructor
  /// @param syms the program symbol table
  /// @param diags diagnostic messages, appended with any errors found
  /// @param g the map of globals which will be updated with dependency
  /// information
  DependencyScanner(const SymbolTable& syms, diag::List& diags, GlobalMap& g)
      : symbols(syms), diagnostics(diags), globals(g) {}

  /// Walks the global declarations, determining the dependencies of each global
  /// and adding these to each global's Global::deps field.
  void Run() {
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
        AddTypeDependency(var->type);
        if (var->constructor) {
          TraverseExpression(var->constructor);
        }
        continue;
      }
      UnhandledDecl(diagnostics, global->node);
    }
  }

 private:
  /// Traverses the function determining global dependencies.
  void TraverseFunction(const ast::Function* func) {
    locals_stack.Push();
    TINT_DEFER(locals_stack.Pop());

    for (auto* param : func->params) {
      locals_stack.Set(param->symbol, param);
      AddTypeDependency(param->type);
    }
    TraverseStatement(func->body);
    AddTypeDependency(func->return_type);
  }

  /// Traverses the statements determining global dependencies.
  void TraverseStatements(const ast::StatementList& stmts) {
    for (auto* s : stmts) {
      TraverseStatement(s);
    }
  }

  /// Traverses the statement determining global dependencies.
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
      locals_stack.Push();
      TINT_DEFER(locals_stack.Pop());
      TraverseStatements(b->statements);
      return;
    }
    if (auto* r = stmt->As<ast::CallStatement>()) {
      TraverseExpression(r->expr);
      return;
    }
    if (auto* l = stmt->As<ast::ForLoopStatement>()) {
      locals_stack.Push();
      TINT_DEFER(locals_stack.Pop());
      TraverseStatement(l->initializer);
      TraverseExpression(l->condition);
      TraverseStatement(l->initializer);
      return;
    }
    if (auto* l = stmt->As<ast::LoopStatement>()) {
      locals_stack.Push();
      TINT_DEFER(locals_stack.Pop());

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
      locals_stack.Set(v->variable->symbol, v->variable);
      AddTypeDependency(v->variable->type);
      TraverseExpression(v->variable->constructor);
      return;
    }
    if (stmt->IsAnyOf<ast::BreakStatement, ast::ContinueStatement,
                      ast::DiscardStatement, ast::FallthroughStatement>()) {
      return;
    }

    AddError(diagnostics,
             "unknown statement type: " + std::string(stmt->TypeInfo().name),
             stmt->source);
  }

  /// Traverses the expression determining global dependencies.
  void TraverseExpression(const ast::Expression* root) {
    if (!root) {
      return;
    }
    ast::TraverseExpressions(
        root, diagnostics, [&](const ast::Expression* expr) {
          if (auto* ident = expr->As<ast::IdentifierExpression>()) {
            if (!locals_stack.Get(ident->symbol)) {
              AddGlobalDependency(ident->symbol, ident->source, "identifier",
                                  "references");
            }
          }
          if (auto* call = expr->As<ast::CallExpression>()) {
            if (call->target.name) {
              AddGlobalDependency(call->target.name->symbol, call->source,
                                  "function", "calls");
            }
            if (call->target.type) {
              AddTypeDependency(call->target.type);
            }
          }
          return ast::TraverseAction::Descend;
        });
  }

  /// Adds the type dependency to the currently processed global
  void AddTypeDependency(const ast::Type* ty) {
    if (auto* tn = ty->As<ast::TypeName>()) {
      AddGlobalDependency(tn->name, tn->source, "type", "references");
    }
  }

  /// Adds the dependency to the currently processed global
  void AddGlobalDependency(Symbol name,
                           Source source,
                           const char* use,
                           const char* action) {
    auto dep_it = globals.find(name);
    if (dep_it != globals.end()) {
      current_global->deps.add(Dependency{dep_it->second, source, action});
    } else if (sem::ParseIntrinsicType(symbols.NameFor(name)) !=
               sem::IntrinsicType::kNone) {
      // Resolved to intrinsic.
    } else {
      AddError(
          diagnostics,
          "unknown " + std::string(use) + ": '" + symbols.NameFor(name) + "'",
          source);
    }
  }

  using VariableMap = std::unordered_map<Symbol, const ast::Variable*>;
  const SymbolTable& symbols;
  diag::List& diagnostics;
  GlobalMap& globals;

  ScopeStack<const ast::Variable*> locals_stack;
  Global* current_global = nullptr;
};

/// The global dependency analysis system
struct DependencyAnalysis {
 public:
  /// Constructor
  DependencyAnalysis(const SymbolTable& s, diag::List& d)
      : symbols(s), diagnostics(d) {}

  /// Performs global dependency analysis on the module, emitting any errors to
  /// #diagnostics.
  /// @returns true if analysis found no errors, otherwise false.
  bool Run(const ast::Module& module) {
    // Collect all the named globals from the AST module
    GatherGlobals(module);

    // Traverse the named globals to build the dependency graph
    DetermineDependencies();

    // Sort the globals into dependency order
    SortGlobals();

#if DUMP_DEPENDENCY_GRAPH
    DumpDependencyGraph();
#endif

    // Prevent out-of-order declarations.
    ErrorOnOutOfOrderDeclarations();

    return !diagnostics.contains_errors();
  }

 private:
  /// @param node the ast::Node of the global declaration
  /// @returns the symbol of the global declaration node
  /// @note will raise an ICE if the node is not a type, function or variable
  /// declaration
  Symbol SymbolOf(const ast::Node* node) {
    if (auto* td = node->As<ast::TypeDecl>()) {
      return td->name;
    }
    if (auto* func = node->As<ast::Function>()) {
      return func->symbol;
    }
    if (auto* var = node->As<ast::Variable>()) {
      return var->symbol;
    }
    UnhandledDecl(diagnostics, node);
    return {};
  }

  /// @param node the ast::Node of the global declaration
  /// @returns the name of the global declaration node
  /// @note will raise an ICE if the node is not a type, function or variable
  /// declaration
  std::string NameOf(const ast::Node* node) {
    return symbols.NameFor(SymbolOf(node));
  }

  /// @param node the ast::Node of the global declaration
  /// @returns a string representation of the global declaration kind
  /// @note will raise an ICE if the node is not a type, function or variable
  /// declaration
  std::string KindOf(const ast::Node* node) {
    if (node->Is<ast::Struct>()) {
      return "struct";
    }
    if (node->Is<ast::Alias>()) {
      return "alias";
    }
    if (node->Is<ast::Function>()) {
      return "function";
    }
    if (auto* var = node->As<ast::Variable>()) {
      return var->is_const ? "let" : "var";
    }
    UnhandledDecl(diagnostics, node);
    return {};
  }

  /// Traverses `module`, collecting all the global declarations and populating
  /// the #globals and #declaration_order fields.
  void GatherGlobals(const ast::Module& module) {
    for (auto* node : module.GlobalDeclarations()) {
      auto* global = allocator.Create(node);
      globals.emplace(SymbolOf(node), global);
      declaration_order.emplace_back(global);
    }
  }

  /// Walks the global declarations, determining the dependencies of each global
  /// and adding these to each global's Global::deps field.
  void DetermineDependencies() {
    DependencyScanner(symbols, diagnostics, globals).Run();
  }

  /// Performs a depth-first traversal of `root`'s dependencies, calling `enter`
  /// as the function decends into each dependency and `exit` when bubbling back
  /// up towards the root.
  /// @param enter is a function with the signature: `bool(Dependency)`. The
  /// `enter` function returns true if TraverseDependencies() should traverse
  /// the dependency, otherwise it will be skipped.
  /// @param exit is a function with the signature: `bool(Global*)`. The `exit`
  /// function is only called if the corresponding `enter` call returned true.
  template <typename ENTER, typename EXIT>
  void TraverseDependencies(const Global* root, ENTER&& enter, EXIT&& exit) {
    struct Entry {
      Dependency dep;
      size_t dep_index;
    };

    for (auto& root_dep : root->deps) {
      if (!enter(root_dep)) {
        continue;
      }
      std::vector<Entry> stack{Entry{root_dep, 0}};
      while (true) {
        auto& entry = stack.back();
        auto* global = entry.dep.global;
        if (entry.dep_index >= global->deps.size()) {
          exit(global);
          stack.pop_back();
          if (stack.empty()) {
            break;
          }
          stack.back().dep_index++;
        } else {
          auto& dep = global->deps[entry.dep_index];
          if (enter(dep)) {
            stack.push_back(Entry{dep, 0});
          } else {
            entry.dep_index++;
          }
        }
      }
    }
  }

  /// SortGlobals sorts the globals into dependency order, erroring if cyclic
  /// dependencies are found. The sorted dependencies are assigned to #sorted.
  void SortGlobals() {
    if (diagnostics.contains_errors()) {
      return;  // This code assumes there are no undeclared identifiers.
    }

    std::unordered_set<const Global*> visited;
    for (auto* global : declaration_order) {
      utils::UniqueVector<Dependency, Dependency::Hasher> stack;
      TraverseDependencies(
          global,
          [&](const Dependency& dep) {  // Enter
            if (!stack.add(dep)) {
              CyclicDependencyFound(dep.global, stack);
              return false;
            }
            if (sorted.contains(dep.global->node)) {
              return false;  // Visited this global already.
            }
            return true;
          },
          [&](const Global* g) {  // Exit
            sorted.add(g->node);
            stack.pop_back();
          });

      sorted.add(global->node);
    }
  }

  // TODO(crbug.com/tint/1266): Errors if there are any uses of globals before
  // their declaration. Out-of-order declarations was added to the WGSL
  // specification with https://github.com/gpuweb/gpuweb/pull/2244, but Mozilla
  // have objections to this change so this feature is currently disabled via
  // this function.
  void ErrorOnOutOfOrderDeclarations() {
    if (diagnostics.contains_errors()) {
      // Might have already errored about cyclic dependencies. No need to report
      // out-of-order errors as well.
      return;
    }
    std::unordered_set<const Global*> seen;
    for (auto* global : declaration_order) {
      for (auto& dep : global->deps) {
        if (!seen.count(dep.global)) {
          auto name = NameOf(dep.global->node);
          AddError(diagnostics,
                   KindOf(dep.global->node) + " '" + name +
                       "' used before it has been declared",
                   dep.source);
          AddNote(diagnostics,
                  KindOf(dep.global->node) + " '" + name + "' declared here",
                  dep.global->node->source);
        }
      }
      seen.emplace(global);
    }
  }

  /// CyclicDependencyFound() emits an error diagnostic for a cyclic dependency.
  /// @param root is the root of the cyclic dependency, which must be found in
  /// `stack`.
  /// @param stack is the dependency stack that contains a loop
  void CyclicDependencyFound(const Global* root,
                             const std::vector<Dependency>& stack) {
    std::stringstream msg;
    msg << "cyclic dependency found: ";
    constexpr size_t kLoopNotStarted = ~0u;
    size_t loop_start = kLoopNotStarted;
    for (size_t i = 0; i < stack.size(); i++) {
      auto& e = stack[i];
      if (loop_start == kLoopNotStarted && e.global == root) {
        loop_start = i;
      }
      if (loop_start != kLoopNotStarted) {
        msg << "'" << NameOf(e.global->node) << "' -> ";
      }
    }
    msg << "'" << NameOf(root->node) << "'";
    AddError(diagnostics, msg.str(), root->node->source);
    for (size_t i = loop_start; i < stack.size(); i++) {
      auto& from = stack[i];
      auto& dep = (i + 1 < stack.size()) ? stack[i + 1] : stack[loop_start];
      AddNote(diagnostics,
              KindOf(from.global->node) + " '" + NameOf(from.global->node) +
                  "' " + dep.action + " " + KindOf(dep.global->node) + " '" +
                  NameOf(dep.global->node) + "' here",
              dep.source);
    }
  }

#if DUMP_DEPENDENCY_GRAPH
  void DumpDependencyGraph() {
    printf("=========================\n");
    printf("------ declaration ------ \n");
    for (auto* global : declaration_order) {
      printf("%s\n", NameOf(global->node).c_str());
    }
    printf("------ dependencies ------ \n");
    for (auto* node : sorted) {
      auto symbol = SymbolOf(node);
      auto* global = globals.at(symbol);
      printf("%s depends on:\n", symbols.NameFor(symbol).c_str());
      for (auto& dep : global->deps) {
        printf("  %s\n", NameOf(dep.global->node).c_str());
      }
    }
    printf("=========================\n");
  }
#endif  // DUMP_DEPENDENCY_GRAPH

  // Program symbols
  const SymbolTable& symbols;

  // Program diagnostics
  diag::List& diagnostics;

  // Allocator of Globals
  BlockAllocator<Global> allocator;

  // Global map, keyed by name. Populated by GatherGlobals().
  GlobalMap globals;

  // Globals in declaration order. Populated by GatherGlobals().
  std::vector<Global*> declaration_order;

  // Globals in sorted dependency order. Populated by SortGlobals().
  utils::UniqueVector<const ast::Node*> sorted;
};

}  // namespace

bool Resolver::BuildDependencyGraph() {
  DependencyAnalysis da{builder_->Symbols(), builder_->Diagnostics()};
  return da.Run(builder_->AST());
}

}  // namespace resolver
}  // namespace tint
