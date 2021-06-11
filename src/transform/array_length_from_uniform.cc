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

#include "src/transform/array_length_from_uniform.h"

#include <utility>

#include "src/ast/struct_block_decoration.h"
#include "src/program_builder.h"
#include "src/sem/call.h"
#include "src/sem/variable.h"

namespace tint {
namespace transform {

ArrayLengthFromUniform::ArrayLengthFromUniform() = default;
ArrayLengthFromUniform::~ArrayLengthFromUniform() = default;

Output ArrayLengthFromUniform::Run(const Program* in, const DataMap&) {
  ProgramBuilder out;
  CloneContext ctx(&out, in);

  auto& sem = ctx.src->Sem();

  // Create a UBO that will receive the size of each storage buffer in the
  // module.
  // TODO(jrprice): Only add this if necessary.
  // TODO(jrprice): Can we assume max 32 buffers for MSL?
  // TODO(jrprice): Take group/binding number from Dawn
  const char* kArrayLengthsMemberName = "lengths";
  auto* array_length_struct = ctx.dst->Structure(
      ctx.dst->Sym(),
      {ctx.dst->Member(kArrayLengthsMemberName,
                       ctx.dst->ty.array(ctx.dst->ty.u32(), 32))},
      ast::DecorationList{ctx.dst->create<ast::StructBlockDecoration>()});
  auto* array_length_ubo = ctx.dst->Global(
      ctx.dst->Sym(), ctx.dst->ty.Of(array_length_struct),
      ast::StorageClass::kUniform,
      ast::DecorationList{ctx.dst->create<ast::GroupDecoration>(0),
                          ctx.dst->create<ast::BindingDecoration>(30)});

  // Find all calls to the arrayLength() intrinsic.
  for (auto* node : ctx.src->ASTNodes().Objects()) {
    auto* call_expr = node->As<ast::CallExpression>();
    if (!call_expr) {
      continue;
    }

    auto* call = sem.Get(call_expr);
    auto* intrinsic = call->Target()->As<sem::Intrinsic>();
    if (!intrinsic || intrinsic->Type() != sem::IntrinsicType::kArrayLength) {
      continue;
    }

    // Get the storage buffer that contains the runtime array.
    // TODO(jrprice): This assumes InlinePointerLets + Simplify.
    auto* param = call_expr->params()[0]->As<ast::UnaryOpExpression>();
    if (!param || param->op() != ast::UnaryOp::kAddressOf) {
      TINT_ICE(ctx.dst->Diagnostics())
          << "expected form of arrayLength argument to be &var.array";
      break;
    }
    auto* accessor = param->expr()->As<ast::MemberAccessorExpression>();
    if (!accessor) {
      TINT_ICE(ctx.dst->Diagnostics())
          << "expected form of arrayLength argument to be &var.array";
      break;
    }
    auto* storage_buffer_expr = accessor->structure();
    auto* storage_buffer_sem =
        sem.Get(storage_buffer_expr)->As<sem::VariableUser>();
    if (!storage_buffer_sem) {
      TINT_ICE(ctx.dst->Diagnostics())
          << "expected form of arrayLength argument to be &var.array";
      break;
    }

    // Get the binding number of the storage buffer.
    // TODO(jrprice): This assumes group is not relevant.
    auto& var_decos =
        storage_buffer_sem->Variable()->Declaration()->decorations();
    auto* binding = ast::GetDecoration<ast::BindingDecoration>(var_decos);
    if (!storage_buffer_sem) {
      TINT_ICE(ctx.dst->Diagnostics())
          << "missing binding attribute on storage buffer variable";
      break;
    }

    // Load the total storage buffer size from the UBO.
    auto* total_storage_buffer_size = ctx.dst->IndexAccessor(
        ctx.dst->MemberAccessor(array_length_ubo->symbol(),
                                kArrayLengthsMemberName),
        binding->value());

    // Calculate actual array length
    //                total_storage_buffer_size - array_offset
    // array_length = ----------------------------------------
    //                             array_stride
    auto* storage_buffer_type =
        storage_buffer_sem->Type()->UnwrapRef()->As<sem::Struct>();
    auto* array_member_sem = storage_buffer_type->Members().back();
    uint32_t array_offset = array_member_sem->Offset();
    uint32_t array_stride = array_member_sem->Size();
    auto* array_length = ctx.dst->Div(
        ctx.dst->Sub(total_storage_buffer_size, array_offset), array_stride);

    ctx.Replace(call_expr, array_length);
  }

  ctx.Clone();

  return Output{Program(std::move(out))};
}

}  // namespace transform
}  // namespace tint
