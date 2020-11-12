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

#ifndef SRC_TEST_HELPER_H_
#define SRC_TEST_HELPER_H_

#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "gtest/gtest.h"
#include "src/ast/block_statement.h"
#include "src/ast/discard_statement.h"
#include "src/ast/expression.h"
#include "src/ast/float_literal.h"
#include "src/ast/identifier_expression.h"
#include "src/ast/module.h"
#include "src/ast/return_statement.h"
#include "src/ast/scalar_constructor_expression.h"
#include "src/ast/sint_literal.h"
#include "src/ast/struct.h"
#include "src/ast/struct_block_decoration.h"
#include "src/ast/struct_member.h"
#include "src/ast/struct_member_offset_decoration.h"
#include "src/ast/type/bool_type.h"
#include "src/ast/type/f32_type.h"
#include "src/ast/type/i32_type.h"
#include "src/ast/type/u32_type.h"
#include "src/ast/type/void_type.h"
#include "src/ast/type_constructor_expression.h"
#include "src/ast/uint_literal.h"
#include "src/ast/variable.h"
#include "src/context.h"
#include "src/namer.h"
#include "src/type_determiner.h"

namespace tint {
namespace test {

/// Helper class for writting test which use the AST.
class ASTHelper {
 public:
  /// @param expr the expression
  /// @return expr
  std::unique_ptr<ast::Expression> make_expr(
      std::unique_ptr<ast::Expression> expr) {
    return expr;
  }

  /// @param name the identifier name
  /// @return an IdentifierExpression with the given name
  std::unique_ptr<ast::IdentifierExpression> make_expr(
      const std::string& name) {
    return std::make_unique<ast::IdentifierExpression>(name);
  }

  /// @param name the identifier name
  /// @return an IdentifierExpression with the given name
  std::unique_ptr<ast::IdentifierExpression> make_expr(const char* name) {
    return std::make_unique<ast::IdentifierExpression>(name);
  }

  /// @param value the float value
  /// @return a FloatLiteral with the given value
  std::unique_ptr<ast::ScalarConstructorExpression> make_expr(float value) {
    return std::make_unique<ast::ScalarConstructorExpression>(
        make_literal(value));
  }

  /// @param value the int value
  /// @return a SintLiteral with the given value
  std::unique_ptr<ast::ScalarConstructorExpression> make_expr(int32_t value) {
    return std::make_unique<ast::ScalarConstructorExpression>(
        make_literal(value));
  }

  /// @param value the unsigned int value
  /// @return a UintLiteral with the given value
  std::unique_ptr<ast::ScalarConstructorExpression> make_expr(uint32_t value) {
    return std::make_unique<ast::ScalarConstructorExpression>(
        make_literal(value));
  }

  std::unique_ptr<ast::BoolLitearl> make_literal(bool val) {
    return std::make_unique<ast::BoolLiteral>(&bool_type, val);
  }
  std::unique_ptr<ast::FloatLiteral> make_literal(float val) {
    return std::make_unique<ast::FloatLiteral>(&f32, val);
  }
  std::unique_ptr<ast::SintLiteral> make_literal(uint32_t val) {
    return std::make_unique<ast::UintLiteral>(&u32, val);
  }
  std::unique_ptr<ast::SintLiteral> make_literal(int32_t val) {
    return std::make_unique<ast::SintLiteral>(&i32, val);
  }

  /// Converts `arg` to an `ast::Expression` using `make_expr()`, then appends
  /// it to `list`.
  /// @param list the list to append too
  /// @param arg the arg to create
  template <typename ARG>
  void append_expr(ast::ExpressionList& list, ARG&& arg) {
    list.emplace_back(make_expr(std::forward<ARG>(arg)));
  }

  /// Converts `arg0` and `args` to `ast::Expression`s using `make_expr()`,
  /// then appends them to `list`.
  /// @param list the list to append too
  /// @param arg0 the first argument
  /// @param args the rest of the arguments
  template <typename ARG0, typename... ARGS>
  void append_expr(ast::ExpressionList& list, ARG0&& arg0, ARGS&&... args) {
    append_expr(list, std::forward<ARG0>(arg0));
    append_expr(list, std::forward<ARGS>(args)...);
  }

  /// @param ty the type
  /// @param args the arguments for the type constructor
  /// @return an `ast::TypeConstructorExpression` of type `ty`, with the values
  /// of `args` converted to `ast::Expression`s using `make_expr()`
  template <typename... ARGS>
  std::unique_ptr<ast::TypeConstructorExpression> construct(ast::type::Type& ty,
                                                            ARGS&&... args) {
    ast::ExpressionList vals;
    append_expr(vals, std::forward<ARGS>(args)...);
    return std::make_unique<ast::TypeConstructorExpression>(&ty,
                                                            std::move(vals));
  }

  /// @param name the variable name
  /// @param storage the variable storage class
  /// @param type the variable type
  /// @returns a `ast::Variable` with the given name, storage and type, that is
  /// automatically registered with the test's `TypeDeterminer`.
  std::unique_ptr<ast::Variable> make_var(const std::string& name,
                                          ast::StorageClass storage,
                                          ast::type::Type* type) {
    auto var = std::make_unique<ast::Variable>(name, storage, type);
    td.RegisterVariableForTesting(var.get());
    return var;
  }

  std::unique_ptr<ast::DecoratedVariable> make_decorated_var(
      const std::string& name,
      ast::StorageClass storage,
      ast::type::Type* type) {
    auto var = std::make_unique<ast::DecoratedVariable>(
        std::make_unique<ast::Variable>(name, storage, type));
    td.RegisterVariableForTesting(var.get());
    return var;
  }

  void set_location(ast::DecoratedVariable* var, uint32_t loc) {
    ast::VariableDecorationList decos;
    decos.push_back(std::make_unique<ast::LocationDecoration>(loc, Source{}));
    var->set_decorations(std::move(decos));
  }

  void set_builtin(ast::DecoratedVariable* var, ast::Builtin builtin) {
    ast::VariableDecorationList decos;
    decos.push_back(
        std::make_unique<ast::BuiltinDecoration>(builtin, Source{}));
    var->set_decorations(std::move(decos));
  }

  /// @param func the function name
  /// @param args the function call arguments
  /// @returns a `ast::CallExpression` to the function `func`, with the
  /// arguments of `args` converted to `ast::Expression`s using `make_expr()`.
  template <typename... ARGS>
  ast::CallExpression call_expr(const std::string& func, ARGS&&... args) {
    ast::ExpressionList params;
    append_expr(params, std::forward<ARGS>(args)...);
    return ast::CallExpression{make_expr(func), std::move(params)};
  }

  void append_struct_member(ast::StructMemberList& list,
                            const std::string& name,
                            ast::type::Type* type) {
    ast::StructMemberDecorationList decos;
    list.push_back(
        std::make_unique<ast::StructMember>(name, type, std::move(decos)));
  }

  void append_struct_member_with_offset(ast::StructMemberList& list,
                                        const std::string& name,
                                        ast::type::Type* type,
                                        uint32_t offset) {
    ast::StructMemberDecorationList decos;
    decos.push_back(
        std::make_unique<ast::StructMemberOffsetDecoration>(offset, Source{}));
    list.push_back(
        std::make_unique<ast::StructMember>(name, type, std::move(decos)));
  }

  std::unique_ptr<ast::Struct> make_struct() {
    return std::make_unique<ast::Struct>();
  }
  std::unique_ptr<ast::Struct> make_struct(ast::StructMemberList members) {
    auto* str = make_struct();
    str->set_members(std::move(member));
    return str;
  }
  std::unique_ptr<ast::Struct> make_block_struct(
      ast::StructMemberList members) {
    ast::StructDecorationList decos;
    decos.push_back(std::make_unique<ast::StructBlockDecoration>(Source{}));

    return std::make_unique<ast::Struct>(std::move(decos), std::move(members));
  }

  ast::Function* make_func(const std::string& name, ast::type::Type* ty) {
    auto func = std::make_unique<ast::Function>("my_func", ast::VariableList{},
                                                &void_type);
    auto* func_ptr = func.get();
    mod.AddFunction(std::move(func));
    return func_ptr;
  }

  void set_pipeline_stage(ast::Function* func, ast::PipelineStage stage) {
    func->add_decoration(
        std::make_unique<ast::StageDecoration>(stage, Source{}));
  }

  std::unique_ptr<ast::DiscardStatement> make_discard() {
    return std::make_unique<ast::DiscardStatement>();
  }

  std::unique_ptr<ast::BreakStatement> make_break() {
    return std::make_unique<ast::BreakStatement>();
  }

  std::unique_ptr<ast::ReturnStatement> make_return() {
    return std::make_unique<ast::ReturnStatement>();
  }
  std::unique_ptr<ast::ReturnStatement> make_return(
      std::unique_ptr<ast::Expression> expr) {
    return std::make_unique<ast::ReturnStatement>(std::move(expr));
  }

  std::unique_ptr<ast::Statement> make_stmt(
      std::unique_ptr<ast::Statement> stmt) {
    return stmt;
  }

  /// Converts `arg` to an `ast::Expression` using `make_expr()`, then appends
  /// it to `list`.
  /// @param list the list to append too
  /// @param arg the arg to create
  template <typename ARG>
  void append_stmt(ast::BlockStatement* block, ARG&& arg) {
    block->append(make_stmt(std::forward<ARG>(arg)));
  }

  /// Converts `arg0` and `args` to `ast::Expression`s using `make_expr()`,
  /// then appends them to `list`.
  /// @param list the list to append too
  /// @param arg0 the first argument
  /// @param args the rest of the arguments
  template <typename ARG0, typename... ARGS>
  void append_stmt(ast::BlockStatement* block, ARG0&& arg0, ARGS&&... args) {
    append_stmt(block, std::forward<ARG0>(arg0));
    append_stmt(block, std::forward<ARGS>(args)...);
  }

  template <typename... ARGS>
  std::unique_ptr<ast::BlockStatement> make_block(ARGS&&... args) {
    auto block = std::make_unique<ast::BlockStatement>();
    append_stmt(block.get(), std::forward<ARGS>(args)...);
    return block;
  }

  /// A boolean type
  ast::type::BoolType bool_type;
  /// A f32 type
  ast::type::F32Type f32;
  /// A i32 type
  ast::type::I32Type i32;
  /// A u32 type
  ast::type::U32Type u32;
  /// A void type
  ast::type::VoidType void_type;

  /// A context
  Context ctx;
  /// The module
  ast::Module mod;
  /// A type determiner
  TypeDeterminer td{&ctx, &mod};

  /// A namer
  Namer namer;
};

}  // namespace test
}  // namespace tint

#endif  // SRC_TEST_HELPER_H_
