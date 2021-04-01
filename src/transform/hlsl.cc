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

#include "src/transform/hlsl.h"

#include <unordered_map>
#include <utility>

#include "src/ast/call_statement.h"
#include "src/ast/variable_decl_statement.h"
#include "src/program_builder.h"
#include "src/semantic/array.h"
#include "src/semantic/call.h"
#include "src/semantic/expression.h"
#include "src/semantic/function.h"
#include "src/semantic/member_accessor_expression.h"
#include "src/semantic/statement.h"
#include "src/semantic/struct.h"
#include "src/semantic/variable.h"
#include "src/utils/hash.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::Hlsl::Intrinsic);

namespace tint {
namespace transform {

namespace {

template <typename K, typename V, typename CREATE, typename H>
V GetOrCreate(std::unordered_map<K, V, H>& map, K key, CREATE&& create) {
  auto it = map.find(key);
  if (it != map.end()) {
    return it->second;
  }
  V value = create();
  map.emplace(key, value);
  return value;
}

uint32_t ScalarWidth(type::Type* ty) {
  // TODO(bclayton): Assumes 32-bit elements
  return 4;
}

uint32_t MatrixColumnStride(type::Matrix* mat) {
  return ScalarWidth(mat->type()) * ((mat->rows() == 2) ? 2 : 4);
}

}  // namespace

Hlsl::Intrinsic::Intrinsic(Type ty) : type(ty) {}
Hlsl::Intrinsic::~Intrinsic() = default;
std::string Hlsl::Intrinsic::Name() const {
  switch (type) {
    case kGetDimensions:
      return "hlsl_intrinsic_get_dimensions";
    case kLoadU32:
      return "hlsl_intrinsic_load_u32";
    case kLoadF32:
      return "hlsl_intrinsic_load_f32";
    case kLoadI32:
      return "hlsl_intrinsic_load_i32";
    case kLoadVec2U32:
      return "hlsl_intrinsic_load_vec2_u32";
    case kLoadVec2F32:
      return "hlsl_intrinsic_load_vec2_f32";
    case kLoadVec2I32:
      return "hlsl_intrinsic_load_vec2_i32";
    case kLoadVec3U32:
      return "hlsl_intrinsic_load_vec3_u32";
    case kLoadVec3F32:
      return "hlsl_intrinsic_load_vec3_f32";
    case kLoadVec3I32:
      return "hlsl_intrinsic_load_vec3_i32";
    case kLoadVec4U32:
      return "hlsl_intrinsic_load_vec4_u32";
    case kLoadVec4F32:
      return "hlsl_intrinsic_load_vec4_f32";
    case kLoadVec4I32:
      return "hlsl_intrinsic_load_vec4_i32";
    case kStoreU32:
      return "hlsl_intrinsic_store_u32";
    case kStoreF32:
      return "hlsl_intrinsic_store_f32";
    case kStoreI32:
      return "hlsl_intrinsic_store_i32";
    case kStoreVec2U32:
      return "hlsl_intrinsic_store_vec2_u32";
    case kStoreVec2F32:
      return "hlsl_intrinsic_store_vec2_f32";
    case kStoreVec2I32:
      return "hlsl_intrinsic_store_vec2_i32";
    case kStoreVec3U32:
      return "hlsl_intrinsic_store_vec3_u32";
    case kStoreVec3F32:
      return "hlsl_intrinsic_store_vec3_f32";
    case kStoreVec3I32:
      return "hlsl_intrinsic_store_vec3_i32";
    case kStoreVec4U32:
      return "hlsl_intrinsic_store_vec4_u32";
    case kStoreVec4F32:
      return "hlsl_intrinsic_store_vec4_f32";
    case kStoreVec4I32:
      return "hlsl_intrinsic_store_vec4_i32";
  }
}

Hlsl::Intrinsic* Hlsl::Intrinsic::Clone(CloneContext* ctx) const {
  return ctx->dst->ASTNodes().Create<Hlsl::Intrinsic>(type);
}

Hlsl::Hlsl() = default;
Hlsl::~Hlsl() = default;

Transform::Output Hlsl::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);
  PatchRuntimeArrayLengths(ctx);
  SimplifyStorageAccess(ctx);
  PromoteArrayInitializerToConstVar(ctx);
  ctx.Clone();
  return Output{Program(std::move(out))};
}

void Hlsl::PatchRuntimeArrayLengths(CloneContext& ctx) const {
  auto& sem = ctx.src->Sem();

  // maybe_emit_get_dimensions_intrinsic() emits the function decorated with
  // Intrinsic::kGetDimensions that is ignored by the HLSL writer, but keeps
  // validation happy. This is only emitted once for the entrie program.
  Symbol get_dimensions_intrinsic;
  auto maybe_emit_get_dimensions_intrinsic = [&] {
    if (!get_dimensions_intrinsic.IsValid()) {
      get_dimensions_intrinsic = ctx.dst->Symbols().New();
      auto* func = ctx.dst->create<ast::Function>(
          get_dimensions_intrinsic, ast::VariableList{}, ctx.dst->ty.void_(),
          nullptr,
          ast::DecorationList{
              ctx.dst->ASTNodes().Create<Intrinsic>(Intrinsic::kGetDimensions)},
          ast::DecorationList{});
      ctx.dst->AST().AddFunction(func);
    }
    return get_dimensions_intrinsic;
  };

  // ArrayUsage describes a runtime array usage.
  // It is used as a key by the array_length_by_usage map.
  struct ArrayUsage {
    ast::BlockStatement const* const block;
    ast::Expression const* const expr;
    bool operator==(const ArrayUsage& rhs) const {
      return block == rhs.block && expr == rhs.expr;
    }
    struct Hasher {
      inline std::size_t operator()(const ArrayUsage& u) const {
        return utils::Hash(u.block, u.expr);
      }
    };
  };
  std::unordered_map<ArrayUsage, Symbol, ArrayUsage::Hasher>
      array_length_by_usage;

  // Find all the arrayLength() calls...
  for (auto* node : ctx.src->ASTNodes().Objects()) {
    if (auto* call_expr = node->As<ast::CallExpression>()) {
      auto* call = sem.Get(call_expr);
      if (auto* intrinsic = call->Target()->As<semantic::Intrinsic>()) {
        if (intrinsic->Type() == semantic::IntrinsicType::kArrayLength) {
          // We're dealing with an arrayLength() call

          // Generate Intrinsic::kGetDimensions if we haven't already
          auto get_dimensions = maybe_emit_get_dimensions_intrinsic();

          // https://gpuweb.github.io/gpuweb/wgsl.html#array-types states:
          //
          // * The last member of the structure type defining the store type for
          //   a variable in the storage storage class may be a runtime-sized
          //   array.
          // * A runtime-sized array must not be used as the store type or
          //   contained within a store type in any other cases.
          // * The type of an expression must not be a runtime-sized array type.
          //   arrayLength()
          //
          // We can assume that the arrayLength() call has a single argument of
          // the form: arrayLength(X.Y) where X is an expression that resolves
          // to the storage buffer structure, and Y is the runtime sized array.
          auto* array_expr = call_expr->params()[0];
          auto* accessor = array_expr->As<ast::MemberAccessorExpression>();
          if (!accessor) {
            TINT_ICE(ctx.dst->Diagnostics())
                << "arrayLength() expected ast::MemberAccessorExpression, got "
                << array_expr->TypeInfo().name;
            return;
          }
          auto* storage_buffer_expr = accessor->structure();
          auto* storage_buffer_type = sem.Get(storage_buffer_expr)
                                          ->Type()
                                          ->UnwrapAll()
                                          ->As<type::Struct>();
          if (!storage_buffer_type) {
            TINT_ICE(ctx.dst->Diagnostics())
                << "arrayLength(X.Y) expected X to be type::Struct, got "
                << sem.Get(storage_buffer_expr)
                       ->Type()
                       ->UnwrapAll()
                       ->TypeInfo()
                       .name;
            return;
          }

          // Find the current statement block
          auto* block = call->Stmt()->Block();
          if (!block) {
            TINT_ICE(ctx.dst->Diagnostics())
                << "arrayLength() statement is outside a BlockStatement ";
            return;
          }

          // Check to see if we've calculated the array length for this array in
          // this statement block already
          ArrayUsage usage{block, storage_buffer_expr};
          auto& array_length = array_length_by_usage[usage];
          if (!array_length.IsValid()) {
            // First time this array length is used for this block.
            // Let's calculate it.

            // Semantic info for the storage buffer structure
            auto* storage_buffer_type_sem =
                ctx.src->Sem().Get(storage_buffer_type);
            // Semantic info for the runtime array structure member
            auto* array_member_sem = storage_buffer_type_sem->Members().back();

            // Construct the variable that'll hold the result of
            // RWByteAddressBuffer.GetDimensions()
            auto* get_dimensions_result =
                ctx.dst->create<ast::VariableDeclStatement>(ctx.dst->Var(
                    ctx.dst->Symbols().New(), ctx.dst->ty.u32(),
                    ast::StorageClass::kFunction, ctx.dst->Expr(0u)));

            // Call storage_buffer.GetDimensions(get_dimensions_result)
            auto* call_get_dims =
                ctx.dst->create<ast::CallStatement>(ctx.dst->Call(
                    // Intrinsic::kGetDimensions(X, ARGS...) is
                    // translated to:
                    //  X.GetDimensions(ARGS..) by the writer
                    get_dimensions, ctx.Clone(storage_buffer_expr),
                    get_dimensions_result->variable()->symbol()));

            // Calculate actual array length
            //                total_storage_buffer_size - array_offset
            // array_length = ----------------------------------------
            //                             array_stride
            array_length = ctx.dst->Symbols().New();
            uint32_t array_offset = array_member_sem->Offset();
            uint32_t array_stride = array_member_sem->Size();
            auto* array_length_var =
                ctx.dst->create<ast::VariableDeclStatement>(ctx.dst->Var(
                    array_length, ctx.dst->ty.u32(),
                    ast::StorageClass::kFunction,
                    ctx.dst->Div(
                        ctx.dst->Sub(
                            get_dimensions_result->variable()->symbol(),
                            array_offset),
                        array_stride)));

            // Insert the array length calculations at the top of the block
            ctx.InsertBefore(block->statements(), *block->begin(),
                             get_dimensions_result);
            ctx.InsertBefore(block->statements(), *block->begin(),
                             call_get_dims);
            ctx.InsertBefore(block->statements(), *block->begin(),
                             array_length_var);
          }

          // Replace the call to arrayLength() with the array length variable
          ctx.Replace(call_expr, ctx.dst->Expr(array_length));
        }
      }
    }
  }
}

Hlsl::Intrinsic* Hlsl::IntrinsicLoadFor(ProgramBuilder* builder,
                                        type::Type* ty) const {
  if (ty->Is<type::I32>()) {
    return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadI32);
  }
  if (ty->Is<type::U32>()) {
    return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadU32);
  }
  if (ty->Is<type::F32>()) {
    return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadF32);
  }
  if (auto* vec = ty->As<type::Vector>()) {
    switch (vec->size()) {
      case 2:
        if (vec->type()->Is<type::I32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec2I32);
        }
        if (vec->type()->Is<type::U32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec2U32);
        }
        if (vec->type()->Is<type::F32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec2F32);
        }
        break;
      case 3:
        if (vec->type()->Is<type::I32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec3I32);
        }
        if (vec->type()->Is<type::U32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec3U32);
        }
        if (vec->type()->Is<type::F32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec3F32);
        }
        break;
      case 4:
        if (vec->type()->Is<type::I32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec4I32);
        }
        if (vec->type()->Is<type::U32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec4U32);
        }
        if (vec->type()->Is<type::F32>()) {
          return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kLoadVec4F32);
        }
        break;
    }
  }
  return nullptr;
}

Hlsl::Intrinsic* Hlsl::IntrinsicStoreFor(ProgramBuilder* builder,
                                         type::Type* ty) const {
  if (ty->Is<type::I32>()) {
    return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kStoreI32);
  }
  if (ty->Is<type::U32>()) {
    return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kStoreU32);
  }
  if (ty->Is<type::F32>()) {
    return builder->ASTNodes().Create<Intrinsic>(Intrinsic::kStoreF32);
  }
  if (auto* vec = ty->As<type::Vector>()) {
    switch (vec->size()) {
      case 2:
        if (vec->type()->Is<type::I32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec2U32);
        }
        if (vec->type()->Is<type::U32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec2F32);
        }
        if (vec->type()->Is<type::F32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec2I32);
        }
        break;
      case 3:
        if (vec->type()->Is<type::I32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec3U32);
        }
        if (vec->type()->Is<type::U32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec3F32);
        }
        if (vec->type()->Is<type::F32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec3I32);
        }
        break;
      case 4:
        if (vec->type()->Is<type::I32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec4U32);
        }
        if (vec->type()->Is<type::U32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec4F32);
        }
        if (vec->type()->Is<type::F32>()) {
          return builder->ASTNodes().Create<Intrinsic>(
              Intrinsic::kStoreVec4I32);
        }
        break;
    }
  }
  return nullptr;
}

void Hlsl::SimplifyStorageAccess(CloneContext& ctx) const {
  auto& sem = ctx.src->Sem();

  struct StorageBufferAccess {
    semantic::Expression const* var = nullptr;  // Root storage buffer variable
    ast::Expression* offset = nullptr;
    type::Type* type = nullptr;
    operator bool() const { return var; }
  };

  std::unordered_map<ast::Expression*, StorageBufferAccess> accesses;
  std::vector<ast::Expression*> expression_order;
  auto add_accesss = [&](ast::Expression* expr, StorageBufferAccess&& access) {
    accesses.emplace(expr, std::move(access));
    expression_order.emplace_back(expr);
  };

  struct Store {
    ast::AssignmentStatement* assignment;
    StorageBufferAccess target;
  };

  std::vector<Store> stores;

  auto take_access = [&](ast::Expression* node) {
    auto lhs_it = accesses.find(node);
    if (lhs_it == accesses.end()) {
      return StorageBufferAccess{};
    }
    auto access = lhs_it->second;
    accesses.erase(node);
    return access;
  };

  struct TypePair {
    type::Type* first;
    type::Type* second;
    bool operator==(const TypePair& rhs) const {
      return first == rhs.first && second == rhs.second;
    }
    struct Hasher {
      inline std::size_t operator()(const TypePair& u) const {
        return utils::Hash(u.first, u.second);
      }
    };
  };

  std::unordered_map<TypePair, Symbol, TypePair::Hasher> load_funcs;
  std::function<Symbol(Cloneable*, type::Type*, type::Type*)> load_func;
  load_func = [&](Cloneable* insert_after, type::Type* buf_ty,
                  type::Type* el_ty) {
    return GetOrCreate(load_funcs, TypePair{buf_ty, el_ty}, [&] {
      ast::VariableList params = {
          ctx.dst->Var("buf", ctx.Clone(buf_ty), ast::StorageClass::kNone),
          ctx.dst->Var("offset", ctx.dst->ty.u32(), ast::StorageClass::kNone),
      };

      ast::Function* func = nullptr;
      if (auto* intrinsic = IntrinsicLoadFor(ctx.dst, el_ty)) {
        func = ctx.dst->create<ast::Function>(
            ctx.dst->Symbols().New(), params, ctx.Clone(el_ty), nullptr,
            ast::DecorationList{intrinsic}, ast::DecorationList{});
      } else {
        ast::ExpressionList values;
        if (auto* mat_ty = el_ty->As<type::Matrix>()) {
          auto* vec_ty = ctx.dst->create<type::Vector>(
              ctx.Clone(mat_ty->type()), mat_ty->rows());
          Symbol func = load_func(insert_after, buf_ty, vec_ty);
          for (uint32_t i = 0; i < mat_ty->columns(); i++) {
            auto* offset =
                ctx.dst->Add("offset", i * MatrixColumnStride(mat_ty));
            values.emplace_back(ctx.dst->Call(func, "buf", offset));
          }
        } else if (auto* str_ty = el_ty->As<type::Struct>()) {
          auto* str = sem.Get(str_ty);
          for (auto* member : str->Members()) {
            auto* offset = ctx.dst->Add("offset", member->Offset());
            Symbol func = load_func(insert_after, buf_ty,
                                    member->Declaration()->type()->UnwrapAll());
            values.emplace_back(ctx.dst->Call(func, "buf", offset));
          }
        }
        func = ctx.dst->create<ast::Function>(
            ctx.dst->Symbols().New(), params, ctx.Clone(el_ty),
            ctx.dst->Block(ctx.dst->create<ast::ReturnStatement>(
                ctx.dst->create<ast::TypeConstructorExpression>(
                    ctx.Clone(el_ty), values))),
            ast::DecorationList{}, ast::DecorationList{});
      }
      ctx.InsertAfter(ctx.src->AST().GlobalDeclarations(), insert_after, func);
      return func->symbol();
    });
  };

  std::unordered_map<TypePair, Symbol, TypePair::Hasher> store_funcs;
  std::function<Symbol(Cloneable*, type::Type*, type::Type*)> store_func;
  store_func = [&](Cloneable* insert_after, type::Type* buf_ty,
                   type::Type* el_ty) {
    return GetOrCreate(store_funcs, TypePair{buf_ty, el_ty}, [&] {
      ast::VariableList params{
          ctx.dst->Var("buf", ctx.Clone(buf_ty), ast::StorageClass::kNone),
          ctx.dst->Var("offset", ctx.dst->ty.u32(), ast::StorageClass::kNone),
          ctx.dst->Var("value", ctx.Clone(el_ty), ast::StorageClass::kNone),
      };
      ast::Function* func = nullptr;
      if (auto* intrinsic = IntrinsicStoreFor(ctx.dst, el_ty)) {
        func = ctx.dst->create<ast::Function>(
            ctx.dst->Symbols().New(), params, ctx.dst->ty.void_(), nullptr,
            ast::DecorationList{intrinsic}, ast::DecorationList{});

      } else {
        ast::StatementList body;
        if (auto* mat_ty = el_ty->As<type::Matrix>()) {
          auto* vec_ty = ctx.dst->create<type::Vector>(
              ctx.Clone(mat_ty->type()), mat_ty->rows());
          Symbol func = store_func(insert_after, buf_ty, vec_ty);
          for (uint32_t i = 0; i < mat_ty->columns(); i++) {
            auto* offset =
                ctx.dst->Add("offset", i * MatrixColumnStride(mat_ty));
            auto* access = ctx.dst->IndexAccessor("value", i);
            auto* call = ctx.dst->Call(func, "buf", offset, access);
            body.emplace_back(ctx.dst->create<ast::CallStatement>(call));
          }
        } else if (auto* str_ty = el_ty->As<type::Struct>()) {
          auto* str = sem.Get(str_ty);
          for (auto* member : str->Members()) {
            auto* offset = ctx.dst->Add("offset", member->Offset());
            auto* access = ctx.dst->MemberAccessor(
                "value", ctx.Clone(member->Declaration()->symbol()));
            Symbol func =
                store_func(insert_after, buf_ty,
                           member->Declaration()->type()->UnwrapAll());
            auto* call = ctx.dst->Call(func, "buf", offset, access);
            body.emplace_back(ctx.dst->create<ast::CallStatement>(call));
          }
        }
        func = ctx.dst->create<ast::Function>(
            ctx.dst->Symbols().New(), params, ctx.dst->ty.void_(),
            ctx.dst->Block(body), ast::DecorationList{}, ast::DecorationList{});
      }

      ctx.InsertAfter(ctx.src->AST().GlobalDeclarations(), insert_after, func);
      return func->symbol();
    });
  };

  for (auto* node : ctx.src->ASTNodes().Objects()) {
    if (auto* ident = node->As<ast::IdentifierExpression>()) {
      // X
      auto* expr = sem.Get(ident);
      if (auto* var = expr->As<semantic::VariableUser>()) {
        if (var->Variable()->StorageClass() == ast::StorageClass::kStorage) {
          // Variable to a storage buffer
          add_accesss(ident, {
                                 var,
                                 nullptr,
                                 var->Type()->UnwrapAll(),
                             });
          continue;
        }
      }
    }

    if (auto* accessor = node->As<ast::MemberAccessorExpression>()) {
      // X.Y
      auto* accessor_sem = sem.Get(accessor);
      auto swizzle = accessor_sem->Swizzle();
      switch (swizzle.size()) {
        case 0: {
          if (auto access = take_access(accessor->structure())) {
            auto* str_ty = access.type->As<type::Struct>();
            auto* member =
                sem.Get(str_ty)->FindMember(accessor->member()->symbol());
            auto offset = member->Offset();
            add_accesss(accessor,
                        {
                            access.var,
                            access.offset ? ctx.dst->Add(access.offset, offset)
                                          : ctx.dst->Expr(offset),
                            member->Declaration()->type()->UnwrapAll(),
                        });
          }
          break;
        }
        case 1: {
          if (auto access = take_access(accessor->structure())) {
            auto* vec_ty = access.type->As<type::Vector>();
            auto* offset =
                ctx.dst->Mul(ScalarWidth(vec_ty->type()), swizzle[0]);
            add_accesss(accessor,
                        {
                            access.var,
                            access.offset ? ctx.dst->Add(access.offset, offset)
                                          : ctx.dst->Expr(offset),
                            vec_ty->type()->UnwrapAll(),
                        });
          }
          break;
        }
      }
      continue;
    }

    if (auto* accessor = node->As<ast::ArrayAccessorExpression>()) {
      if (auto access = take_access(accessor->array())) {
        // X[Y]
        if (auto* arr_ty = access.type->As<type::Array>()) {
          auto stride = sem.Get(arr_ty)->Stride();
          auto* offset = ctx.dst->Mul(
              stride,
              ctx.dst->Construct<ProgramBuilder::u32>(accessor->idx_expr()));
          add_accesss(accessor,
                      {
                          access.var,
                          access.offset ? ctx.dst->Add(access.offset, offset)
                                        : ctx.dst->Expr(offset),
                          arr_ty->type()->UnwrapAll(),
                      });
          continue;
        }
        if (auto* vec_ty = access.type->As<type::Vector>()) {
          auto* offset = ctx.dst->Mul(
              ScalarWidth(vec_ty->type()),
              ctx.dst->Construct<ProgramBuilder::u32>(accessor->idx_expr()));
          add_accesss(accessor,
                      {
                          access.var,
                          access.offset ? ctx.dst->Add(access.offset, offset)
                                        : ctx.dst->Expr(offset),
                          vec_ty->type()->UnwrapAll(),
                      });
          continue;
        }
        if (auto* mat_ty = access.type->As<type::Matrix>()) {
          auto* offset = ctx.dst->Mul(
              MatrixColumnStride(mat_ty),
              ctx.dst->Construct<ProgramBuilder::u32>(accessor->idx_expr()));
          auto* vec_ty = ctx.dst->create<type::Vector>(
              ctx.Clone(mat_ty->type()->UnwrapAll()), mat_ty->rows());
          add_accesss(accessor,
                      {
                          access.var,
                          access.offset ? ctx.dst->Add(access.offset, offset)
                                        : ctx.dst->Expr(offset),
                          vec_ty,
                      });
          continue;
        }
      }
    }

    if (auto* assign = node->As<ast::AssignmentStatement>()) {
      // X = Y
      if (auto lhs = take_access(assign->lhs())) {
        stores.emplace_back(Store{assign, lhs});
      }
    }

    if (auto* call_expr = node->As<ast::CallExpression>()) {
      auto* call = sem.Get(call_expr);
      if (auto* intrinsic = call->Target()->As<semantic::Intrinsic>()) {
        if (intrinsic->Type() == semantic::IntrinsicType::kArrayLength) {
          // arrayLength(X)
          // Don't convert X into a load, this actually requires the real
          // reference.
          take_access(call_expr->params()[0]);
        }
      }
    }
  }

  // All remaining accesses are loads, transform these into calls to the
  // corresponding load function
  for (auto* expr : expression_order) {
    auto access_it = accesses.find(expr);
    if (access_it == accesses.end()) {
      continue;
    }

    auto access = access_it->second;

    auto* buf = access.var->Declaration();
    auto* offset = access.offset ? ctx.Clone(access.offset) : ctx.dst->Expr(0u);
    auto* buf_ty = access.var->Type()->UnwrapAll();
    auto* el_ty = access.type->UnwrapAll();
    auto* insert_after = ctx.src->AST().DeclarationOf(access.var->Type());
    Symbol func = load_func(insert_after, buf_ty, el_ty);

    auto* load = ctx.dst->Call(func, ctx.Clone(buf), offset);

    ctx.Replace(expr, load);
  }

  for (auto store : stores) {
    auto* buf = store.target.var->Declaration();
    auto* offset = store.target.offset ? ctx.Clone(store.target.offset)
                                       : ctx.dst->Expr(0u);
    auto* buf_ty = store.target.var->Type()->UnwrapAll();
    auto* el_ty = store.target.type->UnwrapAll();
    auto* value = store.assignment->rhs();
    auto* insert_after = ctx.src->AST().DeclarationOf(store.target.var->Type());
    Symbol func = store_func(insert_after, buf_ty, el_ty);

    auto* call = ctx.dst->Call(func, ctx.Clone(buf), offset, ctx.Clone(value));

    ctx.Replace(store.assignment, ctx.dst->create<ast::CallStatement>(call));
  }
}

void Hlsl::PromoteArrayInitializerToConstVar(CloneContext& ctx) const {
  // Scan the AST nodes for array initializers which need to be promoted to
  // their own constant declaration.

  // Note: Correct handling of arrays-of-arrays is guaranteed due to the
  // depth-first traversal of the ast::Node::Clone() methods:
  //
  // The inner-most array initializers are traversed first, and they are hoisted
  // to const variables declared just above the statement of use. The outer
  // array initializer will then be hoisted, inserting themselves between the
  // inner array declaration and the statement of use. This pattern applies
  // correctly to any nested depth.
  //
  // Depth-first traversal of the AST is guaranteed because AST nodes are fully
  // immutable and require their children to be constructed first so their
  // pointer can be passed to the parent's constructor.

  for (auto* src_node : ctx.src->ASTNodes().Objects()) {
    if (auto* src_init = src_node->As<ast::TypeConstructorExpression>()) {
      auto* src_sem_expr = ctx.src->Sem().Get(src_init);
      if (!src_sem_expr) {
        TINT_ICE(ctx.dst->Diagnostics())
            << "ast::TypeConstructorExpression has no semantic expression node";
        continue;
      }
      auto* src_sem_stmt = src_sem_expr->Stmt();
      if (!src_sem_stmt) {
        // Expression is outside of a statement. This usually means the
        // expression is part of a global (module-scope) constant declaration.
        // These must be constexpr, and so cannot contain the type of
        // expressions that must be sanitized.
        continue;
      }
      auto* src_stmt = src_sem_stmt->Declaration();

      if (auto* src_var_decl = src_stmt->As<ast::VariableDeclStatement>()) {
        if (src_var_decl->variable()->constructor() == src_init) {
          // This statement is just a variable declaration with the array
          // initializer as the constructor value. This is what we're
          // attempting to transform to, and so ignore.
          continue;
        }
      }

      if (auto* src_array_ty = src_sem_expr->Type()->As<type::Array>()) {
        // Create a new symbol for the constant
        auto dst_symbol = ctx.dst->Symbols().New();
        // Clone the array type
        auto* dst_array_ty = ctx.Clone(src_array_ty);
        // Clone the array initializer
        auto* dst_init = ctx.Clone(src_init);
        // Construct the constant that holds the array
        auto* dst_var = ctx.dst->Const(dst_symbol, dst_array_ty, dst_init);
        // Construct the variable declaration statement
        auto* dst_var_decl =
            ctx.dst->create<ast::VariableDeclStatement>(dst_var);
        // Construct the identifier for referencing the constant
        auto* dst_ident = ctx.dst->Expr(dst_symbol);

        // Insert the constant before the usage
        ctx.InsertBefore(src_sem_stmt->Block()->statements(), src_stmt,
                         dst_var_decl);
        // Replace the inlined array with a reference to the constant
        ctx.Replace(src_init, dst_ident);
      }
    }
  }
}

}  // namespace transform
}  // namespace tint
