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

// TODO: Move to traits.h

/// Implementation of C++17's std::conjunction
template <bool...>
struct BoolPack {};
template <class... ARGS>
using Conjunction = std::is_same<BoolPack<true, ARGS::value...>,
                                 BoolPack<ARGS::value..., true>>;

/// If all `ARGS` are the same as `T`, EnableIfAllSame evaluates to a valid
/// type, otherwise to an invalid type.
template <typename T, typename... ARGS>
using EnableIfAllSame =
    typename std::enable_if<Conjunction<std::is_same<ARGS, T>...>::value>::type;

/// A Value is a sequence of scalars
struct Value {
  enum class Type {
    i32,  //
    u32,
    f32,
    bool_
  };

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

  explicit Value(Type t, Elems e = {}) : type(t), elems(std::move(e)) {}

  template <typename... ARGS, typename = EnableIfAllSame<int32_t, ARGS...>>
  Value(int32_t v1, ARGS&&... args)  // NOLINT
      : type{Type::i32}, elems{v1, args...} {}

  template <typename... ARGS, typename = EnableIfAllSame<int32_t, ARGS...>>
  Value(uint32_t v1, ARGS&&... args)  // NOLINT
      : type{Type::u32}, elems{v1, args...} {}

  template <typename... ARGS, typename = EnableIfAllSame<float, ARGS...>>
  Value(float v1, ARGS&&... args)  // NOLINT
      : type{Type::f32}, elems{v1, args...} {}

  template <typename... ARGS, typename = EnableIfAllSame<bool, ARGS...>>
  Value(bool v1, ARGS&&... args)  // NOLINT
      : type{Type::bool_}, elems{v1, args...} {}

  bool Valid() const { return elems.size() != 0; }
};

/// Returns the Value::Type that maps to the ast::Type*
Value::Type AstToValueType(ast::Type* t) {
  if (t->Is<ast::I32>()) {
    return Value::Type::i32;
  } else if (t->Is<ast::U32>()) {
    return Value::Type::u32;
  } else if (t->Is<ast::F32>()) {
    return Value::Type::f32;
  } else if (t->Is<ast::Bool>()) {
    return Value::Type::bool_;
  }
  TINT_ASSERT(false && "Invalid type");
  return {};
}

/// Utility function that avoids having to switch over the tagged type of each
/// `Scalar` in a `Value`. It Calls `func`, passing in a function
/// `get_scalar(int index)` that can be used to retrieve `value`'s tagged value
/// at that index. `Func`'s prototype should match: `auto func(auto&&
/// get_value)`.
template <typename Func>
auto ApplyValue(const Value& value, Func&& func) {
  switch (value.type) {
    case Value::Type::i32: {
      auto get_scalar = [&](size_t index) { return value.elems[index].i32; };
      return func(get_scalar);
    }
    case Value::Type::u32: {
      auto get_scalar = [&](size_t index) { return value.elems[index].u32; };
      return func(get_scalar);
    }
    case Value::Type::f32: {
      auto get_scalar = [&](size_t index) { return value.elems[index].f32; };
      return func(get_scalar);
    }
    case Value::Type::bool_: {
      auto get_scalar = [&](size_t index) { return value.elems[index].bool_; };
      return func(get_scalar);
    }
  }
  TINT_ASSERT(false && "Unreachable");
  auto unused = [&](size_t) { return 0; };
  return func(unused);
}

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

/// @returns the `Value` in `expr_to_value` at `expr`, or {} if not in map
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
  auto& ctor_values = type_ctor->values();
  auto* type = type_ctor->type();
  auto* vec = type->As<ast::Vector>();

  // For now, only fold scalars and vectors
  if (!type->is_scalar() && !vec) {
    return {};
  }

  auto* elem_type = vec ? vec->type() : type;
  int result_size = vec ? static_cast<int>(vec->size()) : 1;

  // For zero value init, return 0s
  if (ctor_values.empty()) {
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

  Value new_value(AstToValueType(elem_type));
  for (auto* cv : ctor_values) {
    auto value = TakeExpr(expr_to_value, cv);
    if (!value.Valid()) {
      return {};  // Not a constant, we're done
    }

    // Cast to type
    for (size_t i = 0; i < value.elems.size(); ++i) {
      auto new_scalar =
          ApplyValue(value, [&](auto&& get_scalar) -> Value::Scalar {
            if (elem_type->Is<ast::I32>()) {
              return static_cast<i32>(get_scalar(i));
            }
            if (elem_type->Is<ast::U32>()) {
              return static_cast<u32>(get_scalar(i));
            }
            if (elem_type->Is<ast::F32>()) {
              return static_cast<f32>(get_scalar(i));
            }
            if (elem_type->Is<ast::Bool>()) {
              return static_cast<bool>(get_scalar(i));
            }
            TINT_ASSERT(false && "Unreachable");
            return {0};
          });
      new_value.elems.push_back(new_scalar);
    }
  }

  // Splat single-value initializers
  if (new_value.elems.size() == 1) {
    for (int i = 0; i < result_size - 1; ++i) {
      new_value.elems.push_back(new_value.elems[0]);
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

  auto make_ast_type = [&]() -> ast::Type* {
    switch (value.type) {
      case Value::Type::i32:
        return ctx.dst->ty.i32();
      case Value::Type::u32:
        return ctx.dst->ty.u32();
      case Value::Type::f32:
        return ctx.dst->ty.f32();
      case Value::Type::bool_:
        return ctx.dst->ty.bool_();
    }
    return nullptr;
  };

  auto make_ctor_expr = [&](auto&& get_scalar) -> ast::ConstructorExpression* {
    if (auto* type_ctor = expr->As<ast::TypeConstructorExpression>()) {
      if (auto* vec = type_ctor->type()->As<ast::Vector>()) {
        uint32_t vec_size = static_cast<uint32_t>(vec->size());

        // We'd like to construct the new vector with the same number of
        // constructor args that the original node had, but after folding
        // constants, cases like the following are problematic:
        //
        // vec3<f32> = vec3<f32>(vec2<f32>, 1.0) // vec_size=3, ctor_size=2
        //
        // In this case, creating a vec3 with 2 args is invalid, so we should
        // create it with 3. So what we do is construct with vec_size args,
        // except if the original vector was single-value initialized, in which
        // case, we only construct with one arg again.
        uint32_t ctor_size = (type_ctor->values().size() == 1) ? 1 : vec_size;

        switch (ctor_size) {
          case 1:
            return ctx.dst->vec(make_ast_type(), vec_size, get_scalar(0));
          case 2:
            return ctx.dst->vec(make_ast_type(), vec_size, get_scalar(0),
                                get_scalar(1));
          case 3:
            return ctx.dst->vec(make_ast_type(), vec_size, get_scalar(0),
                                get_scalar(1), get_scalar(2));
          case 4:
            return ctx.dst->vec(make_ast_type(), vec_size, get_scalar(0),
                                get_scalar(1), get_scalar(2), get_scalar(3));
        }
      } else if (type_ctor->type()->is_scalar()) {
        return ctx.dst->Expr(get_scalar(0));
      }
    }

    return nullptr;
  };

  return ApplyValue(value, make_ctor_expr);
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
      if (v.Valid()) {
        AddExpr(expr_to_value, scalar_ctor, std::move(v));
      }
    }
    if (auto* type_ctor = node->As<ast::TypeConstructorExpression>()) {
      Value v = Fold(type_ctor, expr_to_value);
      if (v.Valid()) {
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
