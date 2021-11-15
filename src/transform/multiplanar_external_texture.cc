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

#include "src/transform/multiplanar_external_texture.h"

#include <string>
#include <vector>

#include "src/ast/function.h"
#include "src/program_builder.h"
#include "src/sem/call.h"
#include "src/sem/variable.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::MultiplanarExternalTexture);
TINT_INSTANTIATE_TYPEINFO(
    tint::transform::MultiplanarExternalTexture::NewBindingPoints);

namespace tint {
namespace transform {
namespace {

/// This struct stores symbols for new bindings created as a result of
/// transforming a texture_external instance.
struct NewBindingSymbols {
  Symbol extTexParamsBindingSym;
  Symbol extTexPlane1BindingSym;
};
}  // namespace

/// State holds the current transform state
struct MultiplanarExternalTexture::State {
  /// Symbol for the ExternalTextureParams struct
  Symbol externalTextureParamsStructSym;

  /// Symbol for the textureLoadExternal function
  Symbol textureLoadExternalSym;
  /// Symbol for the textureSampleExternal function
  Symbol textureSampleExternalSym;

  /// Storage for new bindings that have been created corresponding to an
  /// original texture_external binding.
  std::unordered_map<Symbol, NewBindingSymbols> newBindingSymbols;

  /// A vector containing textureSampleLevel and/or textureLoad calls with a
  /// texture_external parameter that require transform
  std::vector<ast::CallExpression*> callsToTransform;
  /// A vector containing texture_external bindings that require transform
  std::vector<ast::Variable*> bindingsToTransform;
};

MultiplanarExternalTexture::NewBindingPoints::NewBindingPoints(
    BindingsMap inputBindingsMap)
    : bindingsMap(std::move(inputBindingsMap)) {}
MultiplanarExternalTexture::NewBindingPoints::~NewBindingPoints() = default;

MultiplanarExternalTexture::MultiplanarExternalTexture() = default;
MultiplanarExternalTexture::~MultiplanarExternalTexture() = default;

// Within this transform, an instance of a texture_external binding is unpacked
// into two texture_2d<f32> bindings representing two possible planes of a
// single texture and a uniform buffer binding representing a struct of
// parameters. Calls to textureLoad or textureSampleLevel that contain a
// texture_external parameter will be transformed into a newly generated version
// of the function, which can perform the desired operation on a single RGBA
// plane or on seperate Y and UV planes.
void MultiplanarExternalTexture::Run(CloneContext& ctx,
                                     const DataMap& inputs,
                                     DataMap&) {
  State state;
  auto& b = *ctx.dst;

  auto* newBindingPoints = inputs.Get<NewBindingPoints>();

  if (!newBindingPoints) {
    b.Diagnostics().add_error(
        diag::System::Transform,
        "missing new binding point data for " + std::string(TypeInfo().name));
    return;
  }

  auto& sem = ctx.src->Sem();

  // For each texture_external binding, we replace it with a texture_2d<f32>
  // binding and create two additional bindings (one texture_2d<f32> to
  // represent the secondary plane and one uniform buffer for the
  // ExternalTextureParams struct).
  ctx.ReplaceAll([&](const ast::Variable* var) -> const ast::Variable* {
    if (::tint::Is<ast::ExternalTexture>(var->type)) {
      // If we find a texture_external binding, we know we must emit the
      // ExternalTextureParams struct.
      if (!state.externalTextureParamsStructSym.IsValid()) {
        ast::StructMemberList memberList = {
            b.Member("numPlanes", b.ty.u32()), b.Member("vr", b.ty.f32()),
            b.Member("ug", b.ty.f32()), b.Member("vg", b.ty.f32()),
            b.Member("ub", b.ty.f32())};

        state.externalTextureParamsStructSym =
            b.Symbols().New("ExternalTextureParams");

        b.Structure(state.externalTextureParamsStructSym, memberList,
                    ast::DecorationList{b.StructBlock()});
      }

      // The binding points for the newly introduced bindings must have been
      // provided to this transform. We fetch the new binding points by
      // providing the original texture_external binding points into the
      // passed map.
      BindingPoint bp = {var->BindingPoint().group->value,
                         var->BindingPoint().binding->value};
      BindingPoints bps;
      if (newBindingPoints->bindingsMap.find(bp) !=
          newBindingPoints->bindingsMap.end()) {
        bps = newBindingPoints->bindingsMap.at(bp);
      } else {
        b.Diagnostics().add_error(
            diag::System::Transform,
            "missing new binding points for texture_external at binding {" +
                std::to_string(bp.group) + "," + std::to_string(bp.binding) +
                "}");
        return nullptr;
      }

      // Symbols for the newly created bindings must be saved so they can be
      // passed as parameters later. These are placed in a map and keyed by
      // the symbol associated with the texture_external binding that
      // corresponds with the new bindings.
      NewBindingSymbols newBindingSyms;
      newBindingSyms.extTexPlane1BindingSym =
          b.Symbols().New("ext_tex_plane_1");
      b.Global(newBindingSyms.extTexPlane1BindingSym,
               b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32()),
               b.GroupAndBinding(bps.plane1.group, bps.plane1.binding));

      newBindingSyms.extTexParamsBindingSym = b.Symbols().New("ext_tex_params");
      b.Global(newBindingSyms.extTexParamsBindingSym,
               b.ty.type_name("ExternalTextureParams"),
               ast::StorageClass::kUniform,
               b.GroupAndBinding(bps.params.group, bps.params.binding));

      // Replace the original texture_external binding with a texture_2d<f32>
      // binding.
      auto clonedSym = ctx.Clone(var->symbol);
      ast::DecorationList clonedDecorations = ctx.Clone(var->decorations);
      state.newBindingSymbols[clonedSym] = newBindingSyms;
      return b.Var(clonedSym,
                   b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32()),
                   ctx.Clone(var->constructor), clonedDecorations);
    }

    return nullptr;
  });

  // Transform the original textureLoad and textureSampleLevel calls into
  // textureLoadExternal and textureSampleExternal calls.
  ctx.ReplaceAll([&](const ast::CallExpression* expr)
                     -> const ast::CallExpression* {
    if (auto* intrinsic = sem.Get(expr)->Target()->As<sem::Intrinsic>()) {
      if (intrinsic->Parameters()[0]->Type()->Is<sem::ExternalTexture>()) {
        // TextureDimensions calls don't require a transform.
        if (intrinsic->Type() == sem::IntrinsicType::kTextureDimensions) {
          return nullptr;
        }

        const ast::Expression* extTexPlane0BindingParam =
            ctx.Clone(expr->args[0]);

        // Lookup the symbols for the new bindings using the symbol from the
        // original texture_external.
        Symbol extTexPlane1BindingSym =
            state
                .newBindingSymbols[extTexPlane0BindingParam
                                       ->As<ast::IdentifierExpression>()
                                       ->symbol]
                .extTexPlane1BindingSym;
        Symbol extTexParamsBindingSym =
            state
                .newBindingSymbols[extTexPlane0BindingParam
                                       ->As<ast::IdentifierExpression>()
                                       ->symbol]
                .extTexParamsBindingSym;

        // If valid new binding locations were not provided earlier, we would
        // have been unable to create these symbols. An error message was
        // emitted earlier, so just return early to avoid internal compiler
        // errors and retain a clean error message.
        if (!extTexPlane1BindingSym.IsValid() ||
            !extTexParamsBindingSym.IsValid()) {
          return nullptr;
        }

        ast::IdentifierExpression* exp;
        ast::ExpressionList params;

        if (intrinsic->Type() == sem::IntrinsicType::kTextureLoad) {
          if (expr->args.size() != 2) {
            TINT_ICE(Transform, b.Diagnostics())
                << "expected textureLoad call with a texture_external "
                   "to "
                   "have 2 parameters, found "
                << expr->args.size() << " parameters";
          }

          if (!state.textureLoadExternalSym.IsValid()) {
            state.textureLoadExternalSym =
                b.Symbols().New("textureLoadExternal");

            // Emit the textureLoadExternal function.
            ast::VariableList varList = {
                b.Param("plane0", b.ty.sampled_texture(
                                      ast::TextureDimension::k2d, b.ty.f32())),
                b.Param("plane1", b.ty.sampled_texture(
                                      ast::TextureDimension::k2d, b.ty.f32())),
                b.Param("coord", b.ty.vec2(b.ty.i32())),
                b.Param("params",
                        b.ty.type_name(state.externalTextureParamsStructSym))};

            ast::StatementList statementList = createTexFnExtStatementList(
                b, state, sem::IntrinsicType::kTextureLoad);

            b.Func(state.textureLoadExternalSym, varList, b.ty.vec4(b.ty.f32()),
                   statementList, {});
          }

          exp =
              b.create<ast::IdentifierExpression>(state.textureLoadExternalSym);
          params = {extTexPlane0BindingParam, b.Expr(extTexPlane1BindingSym),
                    ctx.Clone(expr->args[1]), b.Expr(extTexParamsBindingSym)};
        } else if (intrinsic->Type() ==
                   sem::IntrinsicType::kTextureSampleLevel) {
          if (expr->args.size() != 3) {
            TINT_ICE(Transform, b.Diagnostics())
                << "expected textureSampleLevel call with a "
                   "texture_external to have 3 parameters, found "
                << expr->args.size() << " parameters";
          }

          if (!state.textureSampleExternalSym.IsValid()) {
            state.textureSampleExternalSym =
                b.Symbols().New("textureSampleExternal");

            // Emit the textureSampleExternal function.
            ast::VariableList varList = {
                b.Param("plane0", b.ty.sampled_texture(
                                      ast::TextureDimension::k2d, b.ty.f32())),
                b.Param("plane1", b.ty.sampled_texture(
                                      ast::TextureDimension::k2d, b.ty.f32())),
                b.Param("smp", b.ty.sampler(ast::SamplerKind::kSampler)),
                b.Param("coord", b.ty.vec2(b.ty.f32())),
                b.Param("params",
                        b.ty.type_name(state.externalTextureParamsStructSym))};

            ast::StatementList statementList = createTexFnExtStatementList(
                b, state, sem::IntrinsicType::kTextureSampleLevel);

            b.Func(state.textureSampleExternalSym, varList,
                   b.ty.vec4(b.ty.f32()), statementList, {});
          }
          exp = b.create<ast::IdentifierExpression>(
              state.textureSampleExternalSym);
          params = {extTexPlane0BindingParam, b.Expr(extTexPlane1BindingSym),
                    ctx.Clone(expr->args[1]), ctx.Clone(expr->args[2]),
                    b.Expr(extTexParamsBindingSym)};
        }

        return b.Call(exp, params);
      }
    }

    return nullptr;
  });

  ctx.Clone();
}

// Constructs a StatementList containing all the statements making up the bodies
// of the textureSampleExternal and textureLoadExternal functions.
ast::StatementList MultiplanarExternalTexture::createTexFnExtStatementList(
    ProgramBuilder& b,
    State& state,
    sem::IntrinsicType callType) {
  using f32 = ProgramBuilder::f32;
  const ast::CallExpression* singlePlaneCall;
  const ast::CallExpression* plane0Call;
  const ast::CallExpression* plane1Call;
  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    // textureSampleLevel(plane0, smp, coord.xy, 0.0);
    singlePlaneCall =
        b.Call("textureSampleLevel", "plane0", "smp", "coord", 0.0f);
    // textureSampleLevel(plane0, smp, coord.xy, 0.0);
    plane0Call = b.Call("textureSampleLevel", "plane0", "smp", "coord", 0.0f);
    // textureSampleLevel(plane1, smp, coord.xy, 0.0);
    plane1Call = b.Call("textureSampleLevel", "plane1", "smp", "coord", 0.0f);
  } else if (callType == sem::IntrinsicType::kTextureLoad) {
    // textureLoad(plane0, coords.xy, 0);
    singlePlaneCall = b.Call("textureLoad", "plane0", "coord", 0);
    // textureLoad(plane0, coords.xy, 0);
    plane0Call = b.Call("textureLoad", "plane0", "coord", 0);
    // textureLoad(plane1, coords.xy, 0);
    plane1Call = b.Call("textureLoad", "plane1", "coord", 0);
  }

  return {
      // if (params.numPlanes == 1u) {
      //    return singlePlaneCall
      // }
      b.If(b.create<ast::BinaryExpression>(
               ast::BinaryOp::kEqual, b.MemberAccessor("params", "numPlanes"),
               b.Expr(1u)),
           b.Block(b.Return(singlePlaneCall))),
      // let y = plane0Call.r - 0.0625;
      b.Decl(b.Const("y", nullptr,
                     b.Sub(b.MemberAccessor(plane0Call, "r"), 0.0625f))),
      // let uv = plane1Call.rg - 0.5;
      b.Decl(b.Const("uv", nullptr,
                     b.Sub(b.MemberAccessor(plane1Call, "rg"), 0.5f))),
      // let u = uv.x;
      b.Decl(b.Const("u", nullptr, b.MemberAccessor("uv", "x"))),
      // let v = uv.y;
      b.Decl(b.Const("v", nullptr, b.MemberAccessor("uv", "y"))),
      // let r = 1.164 * y + params.vr * v;
      b.Decl(b.Const("r", nullptr,
                     b.Add(b.Mul(1.164f, "y"),
                           b.Mul(b.MemberAccessor("params", "vr"), "v")))),
      // let g = 1.164 * y - params.ug * u - params.vg * v;
      b.Decl(b.Const("g", nullptr,
                     b.Sub(b.Sub(b.Mul(1.164f, "y"),
                                 b.Mul(b.MemberAccessor("params", "ug"), "u")),
                           b.Mul(b.MemberAccessor("params", "vg"), "v")))),
      // let b = 1.164 * y + params.ub * u;
      b.Decl(b.Const("b", nullptr,
                     b.Add(b.Mul(1.164f, "y"),
                           b.Mul(b.MemberAccessor("params", "ub"), "u")))),
      // return vec4<f32>(r, g, b, 1.0);
      b.Return(b.vec4<f32>("r", "g", "b", 1.0f)),
  };
}

}  // namespace transform
}  // namespace tint
