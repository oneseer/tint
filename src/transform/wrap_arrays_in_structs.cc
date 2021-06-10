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

#include "src/transform/wrap_arrays_in_structs.h"

#include <utility>

#include "src/program_builder.h"
#include "src/sem/array.h"
#include "src/sem/expression.h"
#include "src/utils/get_or_create.h"

namespace tint {
namespace transform {
namespace {

/// WrapArray wraps the fixed-size array type in a new structure (if it hasn't
/// already been wrapped). WrapArray will recursively wrap arrays-of-arrays.
/// The new structure will be added to module-scope type declarations of
/// `ctx.dst`.
/// @param ctx the CloneContext
/// @param create_ast_type_for Transform::CreateASTTypeFor()
/// @param wrapped_arrays a map of already wrapped array types to the wrapped
/// structure name
/// @param array the array type
/// @return the name of the structure that wraps the array, or an invalid Symbol
/// if this array should not be wrapped
template <typename CREATE_AST_TYPE_FOR>
Symbol WrapArray(CloneContext& ctx,
                 CREATE_AST_TYPE_FOR&& create_ast_type_for,
                 std::unordered_map<const sem::Array*, Symbol>& wrapped_arrays,
                 const sem::Array* array) {
  if (array->IsRuntimeSized()) {
    return Symbol();  // We don't want to wrap runtime sized arrays
  }

  return utils::GetOrCreate(wrapped_arrays, array, [&] {
    // Generate a unique name for the array wrapper
    auto name = ctx.dst->Symbols().New("tint_array_wrapper");

    // Examine the element type. Is it also an array?
    ast::Type* el = nullptr;
    if (auto* el_array = array->ElemType()->As<sem::Array>()) {
      // Array of array - call WrapArray() on the element type
      auto el_typename =
          WrapArray(ctx, create_ast_type_for, wrapped_arrays, el_array);
      el = ctx.dst->create<ast::TypeName>(el_typename);
    }

    // If the element wasn't an array, just create the typical AST type for it
    if (el == nullptr) {
      el = create_ast_type_for(&ctx, array->ElemType());
    }

    // Construct the single structure field type
    ast::DecorationList decos;
    if (!array->IsStrideImplicit()) {
      decos.emplace_back(
          ctx.dst->create<ast::StrideDecoration>(array->Stride()));
    }
    auto* field_type =
        ctx.dst->create<ast::Array>(el, array->Count(), std::move(decos));

    // Structure() will create and append the ast::Struct to the
    // global declarations of `ctx.dst`. As we haven't finished building the
    // current module-scope statement or function, this will be placed
    // immediately before the usage.
    ctx.dst->Structure(name, {ctx.dst->Member("arr", field_type)});
    return name;
  });
}

}  // namespace

WrapArraysInStructs::WrapArraysInStructs() = default;

WrapArraysInStructs::~WrapArraysInStructs() = default;

Output WrapArraysInStructs::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);

  auto& sem = ctx.src->Sem();

  std::unordered_map<const sem::Array*, Symbol> wrapped_arrays;
  auto wrapper = [&](const sem::Array* array) {
    return WrapArray(ctx, CreateASTTypeFor, wrapped_arrays, array);
  };
  auto wrapper_typename = [&](const sem::Array* arr) -> ast::TypeName* {
    auto name = wrapper(arr);
    return name.IsValid() ? ctx.dst->create<ast::TypeName>(name) : nullptr;
  };

  // Replace all array types with their corresponding wrapper
  ctx.ReplaceAll([&](ast::Type* ast_type) -> ast::Type* {
    auto* type = ctx.src->TypeOf(ast_type);
    if (auto* array = type->UnwrapRef()->As<sem::Array>()) {
      if (auto* tn = wrapper_typename(array)) {
        return tn;
      }
    }
    return nullptr;
  });

  // Fix up array accessors so `a[1]` becomes `a.arr[1]`
  ctx.ReplaceAll([&](ast::ArrayAccessorExpression* accessor)
                     -> ast::ArrayAccessorExpression* {
    if (auto* array =
            As<sem::Array>(sem.Get(accessor->array())->Type()->UnwrapRef())) {
      if (wrapper(array).IsValid()) {
        // Array is wrapped in a structure emit a member accessor to get
        // to the actual array.
        auto* arr = ctx.Clone(accessor->array());
        auto* idx = ctx.Clone(accessor->idx_expr());
        auto* unwrapped = ctx.dst->MemberAccessor(arr, "arr");
        return ctx.dst->IndexAccessor(accessor->source(), unwrapped, idx);
      }
    }
    return nullptr;
  });

  // Fix up array constructors so `A(1,2)` becomes `tint_array_wrapper(A(1,2))`
  ctx.ReplaceAll([&](ast::TypeConstructorExpression* ctor) -> ast::Expression* {
    if (auto* array = As<sem::Array>(sem.Get(ctor)->Type()->UnwrapRef())) {
      if (auto* wrapper_tn = wrapper_typename(array)) {
        // Wrap the array type constructor with another constructor for
        // the wrapper
        auto* arr_tn = ctx.CloneWithoutTransform(ctor->type());
        auto* arr_ctor = ctx.dst->Construct(arr_tn, ctx.Clone(ctor->values()));
        return ctx.dst->Construct(wrapper_tn, arr_ctor);
      }
    }
    return nullptr;
  });

  ctx.Clone();

  return Output(Program(std::move(out)));
}

}  // namespace transform
}  // namespace tint
