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

#include "src/transform/calculate_array_length.h"

#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "src/ast/call_statement.h"
#include "src/ast/disable_validation_decoration.h"
#include "src/program_builder.h"
#include "src/sem/block_statement.h"
#include "src/sem/call.h"
#include "src/sem/statement.h"
#include "src/sem/struct.h"
#include "src/sem/variable.h"
#include "src/transform/extrinsic_buffer_size_from_uniform.h"
#include "src/utils/get_or_create.h"
#include "src/utils/hash.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::CalculateArrayLength);
TINT_INSTANTIATE_TYPEINFO(
    tint::transform::CalculateArrayLength::BufferSizeIntrinsic);
TINT_INSTANTIATE_TYPEINFO(tint::transform::CalculateArrayLength::Result);

namespace tint {
namespace transform {

namespace {

/// ArrayUsage describes a runtime array usage.
/// It is used as a key by the array_length_by_usage map.
struct ArrayUsage {
  ast::BlockStatement const* const block;
  sem::Node const* const buffer;
  bool operator==(const ArrayUsage& rhs) const {
    return block == rhs.block && buffer == rhs.buffer;
  }
  struct Hasher {
    inline std::size_t operator()(const ArrayUsage& u) const {
      return utils::Hash(u.block, u.buffer);
    }
  };
};

template <typename F>
void IterateStorageBuffersUsedInArrayLength(CloneContext& ctx, F&& functor) {
  auto& sem = ctx.src->Sem();

  // Find all the arrayLength() calls...
  for (auto* node : ctx.src->ASTNodes().Objects()) {
    if (auto* call_expr = node->As<ast::CallExpression>()) {
      auto* call = sem.Get(call_expr);
      if (auto* intrinsic = call->Target()->As<sem::Intrinsic>()) {
        if (intrinsic->Type() == sem::IntrinsicType::kArrayLength) {
          // We're dealing with an arrayLength() call

          // https://gpuweb.github.io/gpuweb/wgsl/#array-types states:
          //
          // * The last member of the structure type defining the store type for
          //   a variable in the storage storage class may be a runtime-sized
          //   array.
          // * A runtime-sized array must not be used as the store type or
          //   contained within a store type in any other cases.
          // * An expression must not evaluate to a runtime-sized array type.
          //
          // We can assume that the arrayLength() call has a single argument of
          // the form: arrayLength(&X.Y) where X is an expression that resolves
          // to the storage buffer structure, and Y is the runtime sized array.
          auto* arg = call_expr->args[0];
          auto* address_of = arg->As<ast::UnaryOpExpression>();
          if (!address_of || address_of->op != ast::UnaryOp::kAddressOf) {
            TINT_ICE(Transform, ctx.dst->Diagnostics())
                << "arrayLength() expected pointer to member access, got "
                << address_of->TypeInfo().name;
          }
          auto* array_expr = address_of->expr;

          auto* accessor = array_expr->As<ast::MemberAccessorExpression>();
          if (!accessor) {
            TINT_ICE(Transform, ctx.dst->Diagnostics())
                << "arrayLength() expected pointer to member access, got "
                   "pointer to "
                << array_expr->TypeInfo().name;
            break;
          }
          auto* storage_buffer_expr = accessor->structure;
          auto* storage_buffer_sem = sem.Get(storage_buffer_expr);
          auto* storage_buffer_type =
              storage_buffer_sem->Type()->UnwrapRef()->As<sem::Struct>();

          if (!storage_buffer_type) {
            TINT_ICE(Transform, ctx.dst->Diagnostics())
                << "arrayLength(X.Y) expected X to be sem::Struct, got "
                << storage_buffer_type->FriendlyName(ctx.src->Symbols());
            break;
          }

          // If the storage_buffer_expr is resolves to a variable (typically
          // true) then key the array_length from the variable. If not, key off
          // the expression semantic node, which will be unique per call to
          // arrayLength().
          const sem::Node* storage_buffer_usage = storage_buffer_sem;
          const ast::Variable* storage_buffer_var = nullptr;
          if (auto* user = storage_buffer_sem->As<sem::VariableUser>()) {
            storage_buffer_var = user->Variable()->Declaration();
            storage_buffer_usage = user->Variable();
          }
          TINT_ASSERT(Transform, storage_buffer_var != nullptr);

          functor(call_expr, storage_buffer_expr, storage_buffer_type,
                  storage_buffer_var, storage_buffer_usage);
        }
      }
    }
  }
}

}  // namespace

CalculateArrayLength::BufferSizeIntrinsic::BufferSizeIntrinsic(ProgramID pid)
    : Base(pid) {}
CalculateArrayLength::BufferSizeIntrinsic::~BufferSizeIntrinsic() = default;
std::string CalculateArrayLength::BufferSizeIntrinsic::InternalName() const {
  return "intrinsic_buffer_size";
}

const CalculateArrayLength::BufferSizeIntrinsic*
CalculateArrayLength::BufferSizeIntrinsic::Clone(CloneContext* ctx) const {
  return ctx->dst->ASTNodes().Create<CalculateArrayLength::BufferSizeIntrinsic>(
      ctx->dst->ID());
}

CalculateArrayLength::Result::Result(
    UsedExtrinsicBufferSizeIndices used_extrinsic_buffer_size_indices)
    : used_extrinsic_buffer_size_indices(
          std::move(used_extrinsic_buffer_size_indices)) {}
CalculateArrayLength::Result::~Result() = default;

CalculateArrayLength::CalculateArrayLength() = default;
CalculateArrayLength::~CalculateArrayLength() = default;

void CalculateArrayLength::Run(CloneContext& ctx,
                               const DataMap&,
                               DataMap& outputs) {
  auto& sem = ctx.src->Sem();

  // get_buffer_size_intrinsic() emits the function decorated with
  // BufferSizeIntrinsic that is transformed by the HLSL writer into a call to
  // [RW]ByteAddressBuffer.GetDimensions().
  std::unordered_map<const sem::Struct*, Symbol> buffer_size_intrinsics;
  auto get_buffer_size_intrinsic = [&](const sem::Struct* buffer_type) {
    return utils::GetOrCreate(buffer_size_intrinsics, buffer_type, [&] {
      auto name = ctx.dst->Sym();
      auto* buffer_typename =
          ctx.dst->ty.type_name(ctx.Clone(buffer_type->Declaration()->name));
      auto* disable_validation = ctx.dst->Disable(
          ast::DisabledValidation::kIgnoreConstructibleFunctionParameter);
      auto* func = ctx.dst->create<ast::Function>(
          name,
          ast::VariableList{
              // Note: The buffer parameter requires the kStorage StorageClass
              // in order for HLSL to emit this as a ByteAddressBuffer.
              ctx.dst->create<ast::Variable>(
                  ctx.dst->Sym("buffer"), ast::StorageClass::kStorage,
                  ast::Access::kUndefined, buffer_typename, true, nullptr,
                  ast::DecorationList{disable_validation}),
              ctx.dst->Param("result",
                             ctx.dst->ty.pointer(ctx.dst->ty.u32(),
                                                 ast::StorageClass::kFunction)),
          },
          ctx.dst->ty.void_(), nullptr,
          ast::DecorationList{
              ctx.dst->ASTNodes().Create<BufferSizeIntrinsic>(ctx.dst->ID()),
          },
          ast::DecorationList{});
      ctx.InsertAfter(ctx.src->AST().GlobalDeclarations(),
                      buffer_type->Declaration(), func);
      return name;
    });
  };

  const char* kExtrinsicBufferSizeMemberName = "extrinsic_buffer_size";
  struct ExtrinsicBufferSizeUboInfo {
    const ast::Variable* struct_var;
    std::unordered_set<uint32_t> used_indices;
    uint32_t num_values;
  };

  std::unordered_map<sem::BindingPoint, ExtrinsicBufferSizeUboInfo>
      extrinsic_buffer_size_ubo_by_binding;

  // Find all globals with the BufferSizeFromUniform decoration used in
  // arrayLength expressions and compute the array size needed to hold the
  // uniforms.
  IterateStorageBuffersUsedInArrayLength(
      ctx, [&](const ast::CallExpression*, const ast::Expression*,
               const sem::Struct*, const ast::Variable* storage_buffer_var,
               const sem::Node*) {
        auto* dec = ast::GetDecoration<
            ExtrinsicBufferSizeFromUniform::BufferSizeFromUniform>(
            storage_buffer_var->decorations);
        if (dec != nullptr) {
          uint32_t min_num_values = dec->size_index + 1;

          auto it = extrinsic_buffer_size_ubo_by_binding.find(dec->ubo_binding);
          if (it == extrinsic_buffer_size_ubo_by_binding.end()) {
            extrinsic_buffer_size_ubo_by_binding.emplace(
                dec->ubo_binding,
                ExtrinsicBufferSizeUboInfo{
                    nullptr, {dec->size_index}, min_num_values});
          } else {
            it->second.used_indices.insert(dec->size_index);
            if (it->second.num_values < min_num_values) {
              // Change the array length to be large enough to fit the requested
              // array index.
              it->second.num_values = min_num_values;
            }
          }
        }
      });

  // get_extrinsic_buffer_size() emits an expression that indexes into
  // |ubo_binding| to get the size of a buffer.
  auto get_extrinsic_buffer_size = [&](sem::BindingPoint ubo_binding,
                                       uint32_t index) {
    auto it = extrinsic_buffer_size_ubo_by_binding.find(ubo_binding);
    TINT_ASSERT(Transform, it != extrinsic_buffer_size_ubo_by_binding.end());

    if (it->second.struct_var == nullptr) {
      auto* array_type = ctx.dst->ty.array(ctx.dst->ty.vec4(ctx.dst->ty.u32()),
                                           (it->second.num_values + 3) / 4);

      auto* buffer_size_struct = ctx.dst->Structure(
          ctx.dst->Sym(),
          ast::StructMemberList{
              ctx.dst->Member(kExtrinsicBufferSizeMemberName, array_type)},
          ast::DecorationList{ctx.dst->create<ast::StructBlockDecoration>()});

      auto* struct_var = ctx.dst->Global(
          ctx.dst->Sym(), ctx.dst->ty.Of(buffer_size_struct),
          ast::StorageClass::kUniform,
          ast::DecorationList{
              ctx.dst->create<ast::GroupDecoration>(ubo_binding.group),
              ctx.dst->create<ast::BindingDecoration>(ubo_binding.binding)});

      it->second.struct_var = struct_var;
    }

    // Index into an array<vec4<u32>, N>, where N is 1/4 number of
    // elements. We do this because UBOs require an element stride
    // that is 16-byte aligned.
    uint32_t array_index = index / 4;
    uint32_t vec_index = index % 4;
    auto* buffer_size = ctx.dst->IndexAccessor(
        ctx.dst->IndexAccessor(
            ctx.dst->MemberAccessor(it->second.struct_var,
                                    kExtrinsicBufferSizeMemberName),
            array_index),
        vec_index);

    return buffer_size;
  };

  std::unordered_map<ArrayUsage, Symbol, ArrayUsage::Hasher>
      array_length_by_usage;

  // Find all arrayLength expressions used with storage buffers,
  // and replace it with a new expression to compute the length based
  // on the size of the array.
  IterateStorageBuffersUsedInArrayLength(
      ctx, [&](const ast::CallExpression* call_expr,
               const ast::Expression* storage_buffer_expr,
               const sem::Struct* storage_buffer_type,
               const ast::Variable* storage_buffer_var,
               const sem::Node* storage_buffer_usage) {
        auto* call = sem.Get(call_expr);

        // Find the current statement block
        auto* block = call->Stmt()->Block()->Declaration();

        auto array_length = utils::GetOrCreate(
            array_length_by_usage, {block, storage_buffer_usage}, [&] {
              // First time this array length is used for this block.
              // Let's calculate it.

              // Semantic info for the runtime array structure member
              auto* array_member_sem = storage_buffer_type->Members().back();

              const auto* extrinsic_buffer_size_dec =
                  storage_buffer_var != nullptr
                      ? ast::GetDecoration<ExtrinsicBufferSizeFromUniform::
                                               BufferSizeFromUniform>(
                            storage_buffer_var->decorations)
                      : nullptr;

              const ast::Expression* buffer_size_initializer;
              if (extrinsic_buffer_size_dec) {
                buffer_size_initializer = get_extrinsic_buffer_size(
                    extrinsic_buffer_size_dec->ubo_binding,
                    extrinsic_buffer_size_dec->size_index);
              } else {
                buffer_size_initializer = ctx.dst->Expr(0u);
              }

              // Construct the variable that'll hold the result of
              // the extrinsic buffer size load or
              // RWByteAddressBuffer.GetDimensions()
              auto* buffer_size_result = ctx.dst->Decl(ctx.dst->Var(
                  ctx.dst->Sym(), ctx.dst->ty.u32(), ast::StorageClass::kNone,
                  buffer_size_initializer));

              ctx.InsertBefore(block->statements, block->statements[0],
                               buffer_size_result);

              if (!extrinsic_buffer_size_dec) {
                // Generate BufferSizeIntrinsic for this storage type if we
                // haven't already
                auto intrinsic_buffer_size =
                    get_buffer_size_intrinsic(storage_buffer_type);

                // Call storage_buffer.GetDimensions(&buffer_size_result)
                auto* call_get_dims = ctx.dst->CallStmt(ctx.dst->Call(
                    // BufferSizeIntrinsic(X, ARGS...) is
                    // translated to:
                    //  X.GetDimensions(ARGS..) by the writer
                    intrinsic_buffer_size, ctx.Clone(storage_buffer_expr),
                    ctx.dst->AddressOf(
                        ctx.dst->Expr(buffer_size_result->variable->symbol))));
                ctx.InsertBefore(block->statements, block->statements[0],
                                 call_get_dims);
              }

              // Calculate actual array length
              //                total_storage_buffer_size - array_offset
              // array_length = ----------------------------------------
              //                             array_stride
              auto name = ctx.dst->Sym();
              uint32_t array_offset = array_member_sem->Offset();
              uint32_t array_stride = array_member_sem->Size();
              auto* array_length_var = ctx.dst->Decl(ctx.dst->Const(
                  name, ctx.dst->ty.u32(),
                  ctx.dst->Div(
                      ctx.dst->Sub(buffer_size_result->variable->symbol,
                                   array_offset),
                      array_stride)));

              // Insert the array length calculations at the top of the block
              ctx.InsertBefore(block->statements, block->statements[0],
                               array_length_var);
              return name;
            });

        // Replace the call to arrayLength() with the array length variable
        ctx.Replace(call_expr, ctx.dst->Expr(array_length));
      });

  ctx.Clone();

  UsedExtrinsicBufferSizeIndices used_extrinsic_buffer_size_indices;
  for (const auto& it : extrinsic_buffer_size_ubo_by_binding) {
    used_extrinsic_buffer_size_indices.emplace(
        it.first, std::vector<uint32_t>{it.second.used_indices.begin(),
                                        it.second.used_indices.end()});
  }
  outputs.Add<Result>(used_extrinsic_buffer_size_indices);
}

}  // namespace transform
}  // namespace tint
