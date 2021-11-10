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

MultiplanarExternalTexture::TransformSyms::TransformSyms() = default;
MultiplanarExternalTexture::TransformSyms::~TransformSyms() = default;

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
  auto& b = *ctx.dst;

  auto* newBindingPoints = inputs.Get<NewBindingPoints>();

  if (!newBindingPoints) {
    b.Diagnostics().add_error(
        diag::System::Transform,
        "missing new binding point data for " + std::string(TypeInfo().name));
    return;
  }

  auto& sem = ctx.src->Sem();

  TransformSyms syms;

  // First, iterate through all the ast objects and search for objects that
  // require transformation.
  std::vector<ast::CallExpression*> callsToTransform;
  std::vector<ast::Variable*> bindingsToTransform;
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

              if (!syms.textureLoadExternalSym.IsValid()) {
                syms.textureLoadExternalSym =
                    b.Symbols().New("textureLoadExternal");
              }

              callsToTransform.push_back(call_expr);
            }

            if (intrinsic->Type() == sem::IntrinsicType::kTextureSampleLevel) {
              if (call_expr->args.size() != 3) {
                TINT_ICE(Transform, b.Diagnostics())
                    << "expected textureSampleLevel call with a "
                       "texture_external to have 3 parameters, found "
                    << call_expr->args.size() << " parameters";
              }

              if (!syms.textureSampleExternalSym.IsValid()) {
                syms.textureSampleExternalSym =
                    b.Symbols().New("textureSampleExternal");
              }

              callsToTransform.push_back(call_expr);
            }
          }
        }
      }
    }

    // Search for any texture_external bindings.
    if (auto* var = node->As<ast::Variable>()) {
      if (::tint::Is<ast::ExternalTexture>(var->type)) {
        bindingsToTransform.push_back(var);
      }
    }
  }

  // If we find that any texture_external bindings exist we must emit the
  // ExternalTextureParams struct.
  if (!bindingsToTransform.empty()) {
    ast::StructMemberList memberList = createParamsStructMemberList(b, syms);

    syms.externalTextureParamsStruct = b.Symbols().New("ExternalTextureParams");

    b.Structure(syms.externalTextureParamsStruct, memberList,
                ast::DecorationList{b.StructBlock()});
  }

  // If a textureLoad call with a texture_external parameter was found, we must
  // emit the textureLoadExternal function.
  if (syms.textureLoadExternalSym.IsValid()) {
    ast::VariableList varList =
        createTexFnExtParamsVarList(b, syms, sem::IntrinsicType::kTextureLoad);

    ast::StatementList statementList =
        createTexFnExtStatementList(b, syms, sem::IntrinsicType::kTextureLoad);

    b.Func(syms.textureLoadExternalSym, varList, b.ty.vec4(b.ty.f32()),
           statementList, {});
  }

  // If a textureSampleLevel call with a texture_external parameter was found,
  // we must emit the textureSampleExternal function.
  if (syms.textureSampleExternalSym.IsValid()) {
    ast::VariableList varList = createTexFnExtParamsVarList(
        b, syms, sem::IntrinsicType::kTextureSampleLevel);

    ast::StatementList statementList = createTexFnExtStatementList(
        b, syms, sem::IntrinsicType::kTextureSampleLevel);

    b.Func(syms.textureSampleExternalSym, varList, b.ty.vec4(b.ty.f32()),
           statementList, {});
  }

  // For each texture_external binding, we replace it with a texture_2d<f32>
  // binding and create two additional bindings (one texture_2d<f32> to
  // represent the secondary plane and one uniform buffer for the
  // ExternalTextureParams struct).
  for (auto* var : bindingsToTransform) {
    auto clonedSym = ctx.Clone(var->symbol);
    ast::DecorationList clonedDecorations = ctx.Clone(var->decorations);

    auto* newVar = b.Var(
        clonedSym, b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32()),
        ctx.Clone(var->constructor), clonedDecorations);

    ctx.Replace(var, newVar);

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

    syms.newBindingSymbols[clonedSym] = newBindingSyms;
  }

  // Transform the original textureLoad and textureSampleLevel calls into
  // textureLoadExternal and textureSampleExternal calls.
  for (auto* call_expr : callsToTransform) {
    const ast::Expression* extTexPlane0BindingParam =
        ctx.Clone(call_expr->args[0]);

    // Lookup the symbols for the new bindings using the symbol from the
    // original texture_external.
    Symbol extTexPlane1BindingSym =
        syms.newBindingSymbols
            [extTexPlane0BindingParam->As<ast::IdentifierExpression>()->symbol]
                .extTexPlane1BindingSym;
    Symbol extTexParamsBindingSym =
        syms.newBindingSymbols
            [extTexPlane0BindingParam->As<ast::IdentifierExpression>()->symbol]
                .extTexParamsBindingSym;

    ast::IdentifierExpression* exp;
    ast::ExpressionList params;
    auto* intrinsic = sem.Get(call_expr)->Target()->As<sem::Intrinsic>();
    if (intrinsic->Type() == sem::IntrinsicType::kTextureLoad) {
      exp = b.create<ast::IdentifierExpression>(syms.textureLoadExternalSym);
      params = {extTexPlane0BindingParam, b.Expr(extTexPlane1BindingSym),
                ctx.Clone(call_expr->args[1]), b.Expr(extTexParamsBindingSym)};
    } else if (intrinsic->Type() == sem::IntrinsicType::kTextureSampleLevel) {
      exp = b.create<ast::IdentifierExpression>(syms.textureSampleExternalSym);
      params = {extTexPlane0BindingParam, b.Expr(extTexPlane1BindingSym),
                ctx.Clone(call_expr->args[1]), ctx.Clone(call_expr->args[2]),
                b.Expr(extTexParamsBindingSym)};
    }

    auto* newCall = b.Call(exp, params);

    ctx.Replace(call_expr, newCall);
  }

  ctx.Clone();
}

// Constructs a StructMemberList containing all of the members for the
// ExternalTextureParams struct.
ast::StructMemberList MultiplanarExternalTexture::createParamsStructMemberList(
    ProgramBuilder& b,
    TransformSyms& syms) {
  syms.numPlanes = b.Symbols().New("numPlanes");
  syms.vr = b.Symbols().New("vr");
  syms.ug = b.Symbols().New("ug");
  syms.vg = b.Symbols().New("vg");
  syms.ub = b.Symbols().New("ub");

  return {b.Member(syms.numPlanes, b.ty.u32()), b.Member(syms.vr, b.ty.f32()),
          b.Member(syms.ug, b.ty.f32()), b.Member(syms.vg, b.ty.f32()),
          b.Member(syms.ub, b.ty.f32())};
}

// Constructs a VariableList containing all the parameters for the
// textureSampleExternal and textureLoadExternal functions. This function may be
// called twice if textureLoad and textureSampleLevel calls are present in the
// same shader. The symbols created here will be in different scopes, so it's
// fine if they get reused.
ast::VariableList MultiplanarExternalTexture::createTexFnExtParamsVarList(
    ProgramBuilder& b,
    TransformSyms& syms,
    sem::IntrinsicType callType) {
  ast::VariableList varList;
  if (!syms.plane0Sym.IsValid()) {
    syms.plane0Sym = b.Symbols().New("plane0");
  }
  varList.push_back(
      b.Param(syms.plane0Sym,
              b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32())));
  if (!syms.plane1Sym.IsValid()) {
    syms.plane1Sym = b.Symbols().New("plane1");
  }
  varList.push_back(
      b.Param(syms.plane1Sym,
              b.ty.sampled_texture(ast::TextureDimension::k2d, b.ty.f32())));

  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    syms.smpSym = b.Symbols().New("smp");
    varList.push_back(
        b.Param(syms.smpSym, b.ty.sampler(ast::SamplerKind::kSampler)));
  }

  if (!syms.coordSym.IsValid()) {
    syms.coordSym = b.Symbols().New("coord");
  }
  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    varList.push_back(b.Param(syms.coordSym, b.ty.vec2(b.ty.f32())));
  } else if (callType == sem::IntrinsicType::kTextureLoad) {
    varList.push_back(b.Param(syms.coordSym, b.ty.vec2(b.ty.i32())));
  }

  if (!syms.paramsSym.IsValid()) {
    syms.paramsSym = b.Symbols().New("params");
  }
  varList.push_back(b.Param(syms.paramsSym,
                            b.ty.type_name(syms.externalTextureParamsStruct)));

  return varList;
}

// Constructs a StatementList containing all the statements making up the bodies
// of the textureSampleExternal and textureLoadExternal functions.
ast::StatementList MultiplanarExternalTexture::createTexFnExtStatementList(
    ProgramBuilder& b,
    TransformSyms& syms,
    sem::IntrinsicType callType) {
  using f32 = ProgramBuilder::f32;
  const ast::CallExpression* singlePlaneCall;
  const ast::CallExpression* plane0Call;
  const ast::CallExpression* plane1Call;
  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    // textureSampleLevel(plane0, smp, coord.xy, 0.0);
    singlePlaneCall = b.Call("textureSampleLevel", syms.plane0Sym, syms.smpSym,
                             syms.coordSym, 0.0f);
    // textureSampleLevel(plane0, smp, coord.xy, 0.0);
    plane0Call = b.Call("textureSampleLevel", syms.plane0Sym, syms.smpSym,
                        syms.coordSym, 0.0f);
    // textureSampleLevel(plane1, smp, coord.xy, 0.0);
    plane1Call = b.Call("textureSampleLevel", syms.plane1Sym, syms.smpSym,
                        syms.coordSym, 0.0f);
  } else if (callType == sem::IntrinsicType::kTextureLoad) {
    // textureLoad(plane0, coords.xy, 0);
    singlePlaneCall = b.Call("textureLoad", syms.plane0Sym, syms.coordSym, 0);
    // textureLoad(plane0, coords.xy, 0);
    plane0Call = b.Call("textureLoad", syms.plane0Sym, syms.coordSym, 0);
    // textureLoad(plane1, coords.xy, 0);
    plane1Call = b.Call("textureLoad", syms.plane1Sym, syms.coordSym, 0);
  }

  return {
      // if (params.numPlanes == 1u) {
      //    return singlePlaneCall
      // }
      b.If(b.create<ast::BinaryExpression>(
               ast::BinaryOp::kEqual,
               b.MemberAccessor(syms.paramsSym, syms.numPlanes), b.Expr(1u)),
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
                b.Mul(b.MemberAccessor(syms.paramsSym, syms.vr), "v")))),
      // let g = 1.164 * y - params.ug * u - params.vg * v;
      b.Decl(b.Const(
          "g", nullptr,
          b.Sub(b.Sub(b.Mul(1.164f, "y"),
                      b.Mul(b.MemberAccessor(syms.paramsSym, syms.ug), "u")),
                b.Mul(b.MemberAccessor(syms.paramsSym, syms.vg), "v")))),
      // let b = 1.164 * y + params.ub * u;
      b.Decl(b.Const(
          "b", nullptr,
          b.Add(b.Mul(1.164f, "y"),
                b.Mul(b.MemberAccessor(syms.paramsSym, syms.ub), "u")))),
      // return vec4<f32>(r, g, b, 1.0);
      b.Return(b.vec4<f32>("r", "g", "b", 1.0f)),
  };
}

}  // namespace transform
}  // namespace tint
