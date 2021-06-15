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

#include "src/transform/fold_constants.h"

#include <unordered_map>
#include <utility>
#include <vector>

#include "src/program_builder.h"

namespace tint {

namespace {

using i32 = ProgramBuilder::i32;
using u32 = ProgramBuilder::u32;
using f32 = ProgramBuilder::f32;

/// A Value is a sequence of scalars
struct Value {
  enum class Type {
    i32,  //
    u32,
    f32,
    bool_
  };

  /// @returns the Type for the given ast::Type*
  static Type AstToType(ast::Type* t) {
    if (t->Is<ast::I32>()) {
      return Type::i32;
    } else if (t->Is<ast::U32>()) {
      return Type::u32;
    } else if (t->Is<ast::F32>()) {
      return Type::f32;
    } else if (t->Is<ast::Bool>()) {
      return Type::bool_;
    }
    TINT_ASSERT(false && "Invalid type");
    return {};
  }

  /// @returns a ast::Type* for the given Type
  static ast::Type* TypeToAst(ProgramBuilder& b, Type type) {
    switch (type) {
      case Type::i32:
        return b.ty.i32();
      case Type::u32:
        return b.ty.u32();
      case Type::f32:
        return b.ty.f32();
      case Type::bool_:
        return b.ty.bool_();
    }
    TINT_ASSERT(false && "Invalid type");
    return {};
  }

  union Scalar {
    ProgramBuilder::i32 i32;
    ProgramBuilder::u32 u32;
    ProgramBuilder::f32 f32;
    bool bool_;

    Scalar(ProgramBuilder::i32 v) : i32(v) {}  // NOLINT
    Scalar(ProgramBuilder::u32 v) : u32(v) {}  // NOLINT
    Scalar(ProgramBuilder::f32 v) : f32(v) {}  // NOLINT
    Scalar(bool v) : bool_(v) {}               // NOLINT
  };

  using Elems = std::vector<Scalar>;

  Type type;
  Elems elems;

  Value() {}

  Value(ProgramBuilder::i32 v) : type(Type::i32), elems{v} {}  // NOLINT
  Value(ProgramBuilder::u32 v) : type(Type::u32), elems{v} {}  // NOLINT
  Value(ProgramBuilder::f32 v) : type(Type::f32), elems{v} {}  // NOLINT
  Value(bool v) : type(Type::bool_), elems{v} {}               // NOLINT

  explicit Value(Type t, Elems e = {}) : type(t), elems(std::move(e)) {}

  bool Valid() const { return elems.size() != 0; }
  operator bool() const { return Valid(); }

  void Append(const Value& value) {
    TINT_ASSERT(value.type == type);
    elems.insert(elems.end(), value.elems.begin(), value.elems.end());
  }

  Value Cast(Type ty) const {
    switch (ty) {
      case Type::i32:
        return Cast<i32>(ty);
      case Type::u32:
        return Cast<u32>(ty);
      case Type::f32:
        return Cast<f32>(ty);
      case Type::bool_:
        return Cast<bool>(ty);
    }
  }

  ast::ConstructorExpression* Build(ProgramBuilder& b) const {
    auto build = [&](size_t i) {
      switch (type) {
        case Type::i32:
          return b.Expr(elems[i].i32);
        case Type::u32:
          return b.Expr(elems[i].u32);
        case Type::f32:
          return b.Expr(elems[i].f32);
        case Type::bool_:
          return b.Expr(elems[i].bool_);
      }
    };

    if (elems.size() == 1) {
      return build(0);
    } else {
      ast::ExpressionList values(elems.size());
      for (size_t i = 0; i < elems.size(); i++) {
        values[i] = build(i);
      }
      return b.vec(TypeToAst(b, type), static_cast<uint32_t>(values.size()),
                   values);
    }
  }

 private:
  template <typename T>
  Value Cast(Type ty) const {
    Elems cast;
    cast.reserve(elems.size());
    for (auto& elem : elems) {
      switch (type) {
        case Type::i32:
          cast.emplace_back(static_cast<T>(elem.i32));
          break;
        case Type::u32:
          cast.emplace_back(static_cast<T>(elem.u32));
          break;
        case Type::f32:
          cast.emplace_back(static_cast<T>(elem.f32));
          break;
        case Type::bool_:
          cast.emplace_back(static_cast<T>(elem.bool_));
          break;
      }
    }
    return Value(ty, cast);
  }
};

/// Type that maps `ast::Expression*` to `Value`
using ExprToValue = std::unordered_map<const ast::Expression*, Value>;

/// Adds mapping of `expr` to `value` to `expr_to_value`
/// @returns true if add succeded
bool AddExpr(ExprToValue& expr_to_value,
             const ast::Expression* expr,
             Value value) {
  auto r = expr_to_value.emplace(expr, std::move(value));
  return r.second;
}

/// @returns the `Value` in `expr_to_value` at `expr`, leaving it in the map, or
/// invalid Value if not in map
Value PeekExpr(ExprToValue& expr_to_value, ast::Expression* expr) {
  auto iter = expr_to_value.find(expr);
  if (iter != expr_to_value.end()) {
    return iter->second;
  }
  return {};
}

/// @returns the `Value` in `expr_to_value` at `expr`, removing it from the map,
/// or invalid Value if not in map
Value TakeExpr(ExprToValue& expr_to_value, ast::Expression* expr) {
  auto iter = expr_to_value.find(expr);
  if (iter != expr_to_value.end()) {
    auto result = std::move(iter->second);
    expr_to_value.erase(iter);
    return result;
  }
  return {};
}

/// Folds a `ScalarConstructorExpression` into a `Value`
Value Fold(const ast::ScalarConstructorExpression* scalar_ctor) {
  auto* lit = scalar_ctor->literal();
  if (auto* int_lit = lit->As<ast::SintLiteral>()) {
    return {int_lit->value_as_i32()};
  } else if (auto* uint_lit = lit->As<ast::UintLiteral>()) {
    return {uint_lit->value_as_u32()};
  } else if (auto* float_lit = lit->As<ast::FloatLiteral>()) {
    return {float_lit->value()};
  } else if (auto* bool_lit = lit->As<ast::BoolLiteral>()) {
    return {bool_lit->IsTrue() ? true : false};
  }
  TINT_ASSERT(false && "Unreachable");
  return {};
}

/// Folds a `TypeConstructorExpression` into a `Value` if possible.
/// @returns a valid `Value` with 1 element for scalars, and 2/3/4 elements for
/// vectors.
Value Fold(const ast::TypeConstructorExpression* type_ctor,
           ExprToValue& expr_to_value) {
  auto& ctor_exprs = type_ctor->values();
  auto* type = type_ctor->type();
  auto* vec = type->As<ast::Vector>();

  // For now, only fold scalars and vectors
  if (!type->is_scalar() && !vec) {
    return {};
  }

  auto* elem_type = vec ? vec->type() : type;
  int result_size = vec ? static_cast<int>(vec->size()) : 1;

  // For zero value init, return 0s
  if (ctor_exprs.empty()) {
    if (elem_type->Is<ast::I32>()) {
      return Value(Value::Type::i32, Value::Elems(result_size, 0));
    } else if (elem_type->Is<ast::U32>()) {
      return Value(Value::Type::u32, Value::Elems(result_size, 0u));
    } else if (elem_type->Is<ast::F32>()) {
      return Value(Value::Type::f32, Value::Elems(result_size, 0.0f));
    } else if (elem_type->Is<ast::Bool>()) {
      return Value(Value::Type::bool_, Value::Elems(result_size, false));
    }
  }

  // If not all ctor_exprs are foldable, we can't fold this node
  for (auto* cv : ctor_exprs) {
    if (!PeekExpr(expr_to_value, cv)) {
      return {};
    }
  }

  // Build value for type_ctor from each child value by casting to
  // type_ctor's type.
  Value new_value(Value::AstToType(elem_type));
  for (auto* cv : ctor_exprs) {
    new_value.Append(TakeExpr(expr_to_value, cv).Cast(new_value.type));
  }

  // Splat single-value initializers
  if (new_value.elems.size() == 1) {
    auto first_value = new_value;
    for (int i = 0; i < result_size - 1; ++i) {
      new_value.Append(first_value);
    }
  }

  return new_value;
}

/// @returns a `ConstructorExpression` to replace `expr` with, or nullptr if we
/// shouldn't replace it.
ast::ConstructorExpression* Build(CloneContext& ctx,
                                  const ast::Expression* expr,
                                  const Value& value) {
  // If original ctor expression had no init values, don't replace the
  // expression
  if (auto* ctor = expr->As<ast::TypeConstructorExpression>()) {
    if (ctor->values().size() == 0) {
      return nullptr;
    }
  }

  return value.Build(*ctx.dst);
}
}  // namespace

namespace transform {

FoldConstants::FoldConstants() = default;

FoldConstants::~FoldConstants() = default;

Output FoldConstants::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);

  ExprToValue expr_to_value;

  // Visit inner expressions before outer expressions
  for (auto* node : ctx.src->ASTNodes().Objects()) {
    if (auto* scalar_ctor = node->As<ast::ScalarConstructorExpression>()) {
      Value v = Fold(scalar_ctor);
      if (v) {
        AddExpr(expr_to_value, scalar_ctor, std::move(v));
      }
    }
    if (auto* type_ctor = node->As<ast::TypeConstructorExpression>()) {
      Value v = Fold(type_ctor, expr_to_value);
      if (v) {
        AddExpr(expr_to_value, type_ctor, std::move(v));
      }
    }
  }

  for (auto& kvp : expr_to_value) {
    if (auto* ctor_expr = Build(ctx, kvp.first, kvp.second)) {
      ctx.Replace(kvp.first, ctor_expr);
    }
  }

  ctx.Clone();

  return Output(Program(std::move(out)));
}

}  // namespace transform
}  // namespace tint
