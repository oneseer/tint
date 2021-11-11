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

/// State holds the current transform state
struct MultiplanarExternalTexture::State {
  /// Symbol for member "numPlanes" inside the ExternalTextureParams struct
  Symbol numPlanesSym;
  /// Symbol for member "vr" inside the ExternalTextureParams struct
  Symbol vrSym;
  /// Symbol for member "ug" inside the ExternalTextureParams struct
  Symbol ugSym;
  /// Symbol for member "vg" inside the ExternalTextureParams struct
  Symbol vgSym;
  /// Symbol for member "ub" inside the ExternalTextureParams struct
  Symbol ubSym;
  /// Symbol for the ExternalTextureParams struct
  Symbol externalTextureParamsStructSym;

  /// Symbol for param plane0 of the textureSampleExternal and/or
  /// textureLoadExternal functions
  Symbol plane0Sym;
  /// Symbol for param plane1 of the textureSampleExternal and/or
  /// textureLoadExternal functions
  Symbol plane1Sym;
  /// Symbol for param smp of the textureSampleExternal function
  Symbol smpSym;
  /// Symbol for param coord of the textureSampleExternal function
  Symbol coordSym;
  /// Symbol for param params of the textureSampleExternal and/or
  /// textureLoadExternal functions
  Symbol paramsSym;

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

  // First, iterate through all the ast objects and search for objects that
  // require transformation.
  for (auto* node : ctx.src->ASTNodes().Objects()) {
    // Search for any textureLoad or textureSampleLevel calls with a
    // texture_external parameter.
    if (auto* call_expr = node->As<ast::CallExpression>()) {
      if (auto* intrinsic =
              sem.Get(call_expr)->Target()->As<sem::Intrinsic>()) {
        if (auto* var = sem.Get(call_expr->args[0])->As<sem::VariableUser>()) {
          if (var->Variable()
                  ->Type()
                  ->UnwrapRef()
                  ->Is<sem::ExternalTexture>()) {
            if (intrinsic->Type() == sem::IntrinsicType::kTextureLoad) {
              if (call_expr->args.size() != 2) {
                TINT_ICE(Transform, b.Diagnostics())
                    << "expected textureLoad call with a texture_external "
                       "to "
                       "have 2 parameters, found "
                    << call_expr->args.size() << " parameters";
              }

              if (!state.textureLoadExternalSym.IsValid()) {
                state.textureLoadExternalSym =
                    b.Symbols().New("textureLoadExternal");
              }

              state.callsToTransform.push_back(call_expr);
            }

            if (intrinsic->Type() == sem::IntrinsicType::kTextureSampleLevel) {
              if (call_expr->args.size() != 3) {
                TINT_ICE(Transform, b.Diagnostics())
                    << "expected textureSampleLevel call with a "
                       "texture_external to have 3 parameters, found "
                    << call_expr->args.size() << " parameters";
              }

              if (!state.textureSampleExternalSym.IsValid()) {
                state.textureSampleExternalSym =
                    b.Symbols().New("textureSampleExternal");
              }

              state.callsToTransform.push_back(call_expr);
            }
          }
        }
      }
    }

    // Search for any texture_external bindings.
    if (auto* var = node->As<ast::Variable>()) {
      if (::tint::Is<ast::ExternalTexture>(var->type)) {
        state.bindingsToTransform.push_back(var);
      }
    }
  }

  // If we find that any texture_external bindings exist we must emit the
  // ExternalTextureParams struct.
  if (!state.bindingsToTransform.empty()) {
    ast::StructMemberList memberList = createParamsStructMemberList(b, state);

    state.externalTextureParamsStructSym =
        b.Symbols().New("ExternalTextureParams");

    b.Structure(state.externalTextureParamsStructSym, memberList,
                ast::DecorationList{b.StructBlock()});
  }

  // If a textureLoad call with a texture_external parameter was found, we must
  // emit the textureLoadExternal function.
  if (state.textureLoadExternalSym.IsValid()) {
    ast::VariableList varList =
        createTexFnExtParamsVarList(b, state, sem::IntrinsicType::kTextureLoad);

    ast::StatementList statementList =
        createTexFnExtStatementList(b, state, sem::IntrinsicType::kTextureLoad);

    b.Func(state.textureLoadExternalSym, varList, b.ty.vec4(b.ty.f32()),
           statementList, {});
  }

  // If a textureSampleLevel call with a texture_external parameter was found,
  // we must emit the textureSampleExternal function.
  if (state.textureSampleExternalSym.IsValid()) {
    ast::VariableList varList = createTexFnExtParamsVarList(
        b, state, sem::IntrinsicType::kTextureSampleLevel);

    ast::StatementList statementList = createTexFnExtStatementList(
        b, state, sem::IntrinsicType::kTextureSampleLevel);

    b.Func(state.textureSampleExternalSym, varList, b.ty.vec4(b.ty.f32()),
           statementList, {});
  }

  // For each texture_external binding, we replace it with a texture_2d<f32>
  // binding and create two additional bindings (one texture_2d<f32> to
  // represent the secondary plane and one uniform buffer for the
  // ExternalTextureParams struct).
  for (auto* var : state.bindingsToTransform) {
    auto clonedSym = ctx.Clone(var->symbol);
    ast::DecorationList clonedDecorations = ctx.Clone(var->decorations);

    ctx.Replace(var, [=, &ctx, &b] {
      return b.Var(clonedSym,
                   b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32()),
                   ctx.Clone(var->constructor), clonedDecorations);
    });

    // The binding points for the newly introduced bindings must have been
    // provided to this transform. We fetch the new binding points by
    // providing the original texture_external binding points into the
    // passed map.
    BindingPoint bp = {
        clonedDecorations[0]->As<ast::GroupDecoration>()->value,
        clonedDecorations[1]->As<ast::BindingDecoration>()->value};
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
      return;
    }

    // Symbols for the newly created bindings must be saved so they can be
    // passed as parameters later. These are placed in a map and keyed by
    // the symbol associated with the texture_external binding that
    // corresponds with the new bindings.
    NewBindingSymbols newBindingSyms;
    newBindingSyms.extTexPlane1BindingSym = b.Symbols().New("ext_tex_plane_1");
    b.Global(newBindingSyms.extTexPlane1BindingSym,
             b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32()),
             b.GroupAndBinding(bps.plane1.group, bps.plane1.binding));

    newBindingSyms.extTexParamsBindingSym = b.Symbols().New("ext_tex_params");
    b.Global(newBindingSyms.extTexParamsBindingSym,
             b.ty.type_name("ExternalTextureParams"),
             ast::StorageClass::kUniform,
             b.GroupAndBinding(bps.params.group, bps.params.binding));

    state.newBindingSymbols[clonedSym] = newBindingSyms;
  }

  // Transform the original textureLoad and textureSampleLevel calls into
  // textureLoadExternal and textureSampleExternal calls.
  for (auto* call_expr : state.callsToTransform) {
    ctx.Replace(call_expr, [=, &ctx, &b, &state] {
      const ast::Expression* extTexPlane0BindingParam =
          ctx.Clone(call_expr->args[0]);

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

      ast::IdentifierExpression* exp;
      ast::ExpressionList params;
      auto* intrinsic =
          ctx.src->Sem().Get(call_expr)->Target()->As<sem::Intrinsic>();
      if (intrinsic->Type() == sem::IntrinsicType::kTextureLoad) {
        exp = b.create<ast::IdentifierExpression>(state.textureLoadExternalSym);
        params = {extTexPlane0BindingParam, b.Expr(extTexPlane1BindingSym),
                  ctx.Clone(call_expr->args[1]),
                  b.Expr(extTexParamsBindingSym)};
      } else if (intrinsic->Type() == sem::IntrinsicType::kTextureSampleLevel) {
        exp =
            b.create<ast::IdentifierExpression>(state.textureSampleExternalSym);
        params = {extTexPlane0BindingParam, b.Expr(extTexPlane1BindingSym),
                  ctx.Clone(call_expr->args[1]), ctx.Clone(call_expr->args[2]),
                  b.Expr(extTexParamsBindingSym)};
      }

      return b.Call(exp, params);
    });
  }

  ctx.Clone();
}

// Constructs a StructMemberList containing all of the members for the
// ExternalTextureParams struct.
ast::StructMemberList MultiplanarExternalTexture::createParamsStructMemberList(
    ProgramBuilder& b,
    State& state) {
  state.numPlanesSym = b.Symbols().New("numPlanes");
  state.vrSym = b.Symbols().New("vr");
  state.ugSym = b.Symbols().New("ug");
  state.vgSym = b.Symbols().New("vg");
  state.ubSym = b.Symbols().New("ub");

  return {b.Member(state.numPlanesSym, b.ty.u32()),
          b.Member(state.vrSym, b.ty.f32()), b.Member(state.ugSym, b.ty.f32()),
          b.Member(state.vgSym, b.ty.f32()), b.Member(state.ubSym, b.ty.f32())};
}

// Constructs a VariableList containing all the parameters for the
// textureSampleExternal and textureLoadExternal functions. This function may be
// called twice if textureLoad and textureSampleLevel calls are present in the
// same shader. The symbols created here will be in different scopes, so it's
// fine if they get reused.
ast::VariableList MultiplanarExternalTexture::createTexFnExtParamsVarList(
    ProgramBuilder& b,
    State& state,
    sem::IntrinsicType callType) {
  ast::VariableList varList;
  if (!state.plane0Sym.IsValid()) {
    state.plane0Sym = b.Symbols().New("plane0");
  }
  varList.push_back(
      b.Param(state.plane0Sym,
              b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32())));
  if (!state.plane1Sym.IsValid()) {
    state.plane1Sym = b.Symbols().New("plane1");
  }
  varList.push_back(
      b.Param(state.plane1Sym,
              b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32())));

  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    state.smpSym = b.Symbols().New("smp");
    varList.push_back(
        b.Param(state.smpSym, b.ty.sampler(ast::SamplerKind::kSampler)));
  }

  if (!state.coordSym.IsValid()) {
    state.coordSym = b.Symbols().New("coord");
  }
  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    varList.push_back(b.Param(state.coordSym, b.ty.vec2(b.ty.f32())));
  } else if (callType == sem::IntrinsicType::kTextureLoad) {
    varList.push_back(b.Param(state.coordSym, b.ty.vec2(b.ty.i32())));
  }

  if (!state.paramsSym.IsValid()) {
    state.paramsSym = b.Symbols().New("params");
  }
  varList.push_back(b.Param(
      state.paramsSym, b.ty.type_name(state.externalTextureParamsStructSym)));

  return varList;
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
    singlePlaneCall = b.Call("textureSampleLevel", state.plane0Sym,
                             state.smpSym, state.coordSym, 0.0f);
    // textureSampleLevel(plane0, smp, coord.xy, 0.0);
    plane0Call = b.Call("textureSampleLevel", state.plane0Sym, state.smpSym,
                        state.coordSym, 0.0f);
    // textureSampleLevel(plane1, smp, coord.xy, 0.0);
    plane1Call = b.Call("textureSampleLevel", state.plane1Sym, state.smpSym,
                        state.coordSym, 0.0f);
  } else if (callType == sem::IntrinsicType::kTextureLoad) {
    // textureLoad(plane0, coords.xy, 0);
    singlePlaneCall = b.Call("textureLoad", state.plane0Sym, state.coordSym, 0);
    // textureLoad(plane0, coords.xy, 0);
    plane0Call = b.Call("textureLoad", state.plane0Sym, state.coordSym, 0);
    // textureLoad(plane1, coords.xy, 0);
    plane1Call = b.Call("textureLoad", state.plane1Sym, state.coordSym, 0);
  }

  return {
      // if (params.numPlanes == 1u) {
      //    return singlePlaneCall
      // }
      b.If(b.create<ast::BinaryExpression>(
               ast::BinaryOp::kEqual,
               b.MemberAccessor(state.paramsSym, state.numPlanesSym),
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
      b.Decl(b.Const(
          "r", nullptr,
          b.Add(b.Mul(1.164f, "y"),
                b.Mul(b.MemberAccessor(state.paramsSym, state.vrSym), "v")))),
      // let g = 1.164 * y - params.ug * u - params.vg * v;
      b.Decl(b.Const(
          "g", nullptr,
          b.Sub(
              b.Sub(b.Mul(1.164f, "y"),
                    b.Mul(b.MemberAccessor(state.paramsSym, state.ugSym), "u")),
              b.Mul(b.MemberAccessor(state.paramsSym, state.vgSym), "v")))),
      // let b = 1.164 * y + params.ub * u;
      b.Decl(b.Const(
          "b", nullptr,
          b.Add(b.Mul(1.164f, "y"),
                b.Mul(b.MemberAccessor(state.paramsSym, state.ubSym), "u")))),
      // return vec4<f32>(r, g, b, 1.0);
      b.Return(b.vec4<f32>("r", "g", "b", 1.0f)),
  };
}

}  // namespace transform
}  // namespace tint
