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

#include "src/transform/multiplanar_external_texture_transform.h"

#include <string>
#include <vector>

#include "src/ast/function.h"
#include "src/program_builder.h"
#include "src/sem/call.h"
#include "src/sem/variable.h"

TINT_INSTANTIATE_TYPEINFO(tint::transform::MultiplanarExternalTextureTransform);
TINT_INSTANTIATE_TYPEINFO(
    tint::transform::MultiplanarExternalTextureTransform::NewBindingPoints);

namespace tint {
namespace transform {

MultiplanarExternalTextureTransform::TransformSyms::TransformSyms() = default;
MultiplanarExternalTextureTransform::TransformSyms::~TransformSyms() = default;

MultiplanarExternalTextureTransform::NewBindingPoints::NewBindingPoints(
    BindingsMap bindingsMap)
    : bindingsMap(std::move(bindingsMap)) {}
MultiplanarExternalTextureTransform::NewBindingPoints::~NewBindingPoints() =
    default;

MultiplanarExternalTextureTransform::MultiplanarExternalTextureTransform() =
    default;
MultiplanarExternalTextureTransform::~MultiplanarExternalTextureTransform() =
    default;

// Within this transform, an instance of a texture_external binding is unpacked
// into two texture_2d<f32> bindings representing two possible planes of a
// single texture and a uniform buffer binding representing a struct of
// parameters. Calls to textureLoad or textureSampleLevel that contain a
// texture_external parameter will be transformed into a newly generated version
// of the function, which can perform the desired operation on a single RGBA
// plane or on seperate Y and UV planes.

void MultiplanarExternalTextureTransform::Run(CloneContext& ctx,
                                              const DataMap& inputs,
                                              DataMap&) {
  auto* newBindingPoints = inputs.Get<NewBindingPoints>();

  if (!newBindingPoints) {
    ctx.dst->Diagnostics().add_error(
        diag::System::Transform,
        "missing new binding point data for " + std::string(TypeInfo().name));
    return;
  }

  auto& sem = ctx.src->Sem();

  TransformSyms syms;

  // First, iterate through all the ast objects to find any textureLoad or
  // textureSampleLevel calls with a texture_external parameter. This isn't
  // required to be done first, but it allows us to emit textureLoadExternal and
  // textureSampleExternal functions earlier, which then allows us to place any
  // newly generated bindings neatly with the other bindings cloned from the
  // source.
  std::vector<ast::CallExpression*> callsToTransform;
  for (auto* node : ctx.src->ASTNodes().Objects()) {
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
                TINT_ICE(Transform, ctx.dst->Diagnostics())
                    << "expected textureLoad call with a texture_external "
                       "to "
                       "have 2 parameters, found "
                    << call_expr->args.size() << " parameters";
              }

              if (!syms.textureLoadExternalSym.IsValid()) {
                syms.textureLoadExternalSym =
                    ctx.dst->Symbols().New("textureLoadExternal");
              }

              callsToTransform.push_back(call_expr);
            }

            if (intrinsic->Type() == sem::IntrinsicType::kTextureSampleLevel) {
              if (call_expr->args.size() != 3) {
                TINT_ICE(Transform, ctx.dst->Diagnostics())
                    << "expected textureSampleLevel call with a "
                       "texture_external to have 3 parameters, found "
                    << call_expr->args.size() << " parameters";
              }

              if (!syms.textureSampleExternalSym.IsValid()) {
                syms.textureSampleExternalSym =
                    ctx.dst->Symbols().New("textureSampleExternal");
              }

              callsToTransform.push_back(call_expr);
            }
          }
        }
      }
    }
  }

  // Iterate through all global variables and search for an texture_external
  // bindings. When we find a texture_external binding, we replace it with a
  // texture_2d<f32> binding and create two additional bindings (1x
  // texture_2d<f32> to represent the secondary plane and 1x uniform buffer for
  // the ExternalTextureParams struct).
  for (auto* var : ctx.src->AST().GlobalVariables()) {
    if (::tint::Is<ast::ExternalTexture>(var->type)) {
      // This block emits common code and should only be run once.
      if (!syms.externalTextureParamsStruct.IsValid()) {
        // First emit the ExternalTextureParams structure.
        ast::StructMemberList memberList =
            createParamsStructMemberList(ctx, syms);

        syms.externalTextureParamsStruct =
            ctx.dst->Symbols().New("ExternalTextureParams");

        ctx.dst->Structure(
            syms.externalTextureParamsStruct, memberList,
            ast::DecorationList{ctx.dst->create<ast::StructBlockDecoration>()});

        // If a textureLoad call with a texture_external parameter was found
        // above, we emit the textureLoadExternal function here.
        if (syms.textureLoadExternalSym.IsValid()) {
          ast::VariableList varList = createTexFnExtParamsVarList(
              ctx, syms, sem::IntrinsicType::kTextureLoad);

          ast::StatementList statementList = createTexFnExtStatementList(
              ctx, syms, sem::IntrinsicType::kTextureLoad);

          ctx.dst->Func(syms.textureLoadExternalSym, varList,
                        ctx.dst->ty.vec4(ctx.dst->ty.f32()), statementList, {});
        }

        // If a textureSampleLevel call with a texture_external parameter was
        // found above, we emit the textureSampleExternal function here.
        if (syms.textureSampleExternalSym.IsValid()) {
          ast::VariableList varList = createTexFnExtParamsVarList(
              ctx, syms, sem::IntrinsicType::kTextureSampleLevel);

          ast::StatementList statementList = createTexFnExtStatementList(
              ctx, syms, sem::IntrinsicType::kTextureSampleLevel);

          ctx.dst->Func(syms.textureSampleExternalSym, varList,
                        ctx.dst->ty.vec4(ctx.dst->ty.f32()), statementList, {});
        }
      }

      // We can reuse the symbol, constructor and decorations from the original
      // texture_external binding to create a texture2d<f32> binding that
      // represents the first plane in the external texture.
      auto* newType = ctx.dst->ty.sampled_texture(ast::TextureDimension::k2d,
                                                  ctx.dst->ty.f32());
      auto clonedSrc = ctx.Clone(var->source);
      auto clonedSym = ctx.Clone(var->symbol);
      auto* clonedConstructor = ctx.Clone(var->constructor);
      ast::DecorationList clonedDecorations = ctx.Clone(var->decorations);
      auto* newVar = ctx.dst->create<ast::Variable>(
          clonedSrc, clonedSym, var->declared_storage_class,
          var->declared_access, newType, var->is_const, clonedConstructor,
          clonedDecorations);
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
        ctx.dst->Diagnostics().add_error(
            diag::System::Transform,
            "missing new binding points for texture_external at binding {" +
                std::to_string(bp.group) + "," + std::to_string(bp.binding) +
                "}");
        return;
      }

      // Symbols for the newly created bindings must be saved so they can be
      // passed as parameters later. These are placed in a map and keyed by the
      // symbol associated with the texture_external binding that corresponds
      // with the new bindings.
      NewBindingSymbols newBindingSyms;
      newBindingSyms.extTexPlane1BindingSym =
          ctx.dst->Symbols().New("ext_tex_plane_1");
      ctx.dst->AST().AddGlobalVariable(ctx.dst->create<ast::Variable>(
          newBindingSyms.extTexPlane1BindingSym, ast::StorageClass::kNone,
          ast::Access::kUndefined,
          ctx.dst->ty.sampled_texture(ast::TextureDimension::k2d,
                                      ctx.dst->ty.f32()),
          false, nullptr,
          ast::DecorationList{
              ctx.dst->create<ast::GroupDecoration>(bps.plane1.group),
              ctx.dst->create<ast::BindingDecoration>(bps.plane1.binding)}));
      newBindingSyms.extTexParamsBindingSym =
          ctx.dst->Symbols().New("ext_tex_params");
      ctx.dst->AST().AddGlobalVariable(ctx.dst->create<ast::Variable>(
          newBindingSyms.extTexParamsBindingSym, ast::StorageClass::kUniform,
          ast::Access::kUndefined,
          ctx.dst->ty.type_name("ExternalTextureParams"), false, nullptr,
          ast::DecorationList{
              ctx.dst->create<ast::GroupDecoration>(bps.params.group),
              ctx.dst->create<ast::BindingDecoration>(bps.params.binding)}));
      syms.newBindingSymbols[clonedSym] = newBindingSyms;
    }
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

    ast::Expression* extTexPlane1BindingParam =
        ctx.dst->create<ast::IdentifierExpression>(extTexPlane1BindingSym);
    ast::Expression* extTexParamsBindingParam =
        ctx.dst->create<ast::IdentifierExpression>(extTexParamsBindingSym);

    ast::IdentifierExpression* exp;
    ast::ExpressionList params;
    auto* intrinsic = sem.Get(call_expr)->Target()->As<sem::Intrinsic>();
    if (intrinsic->Type() == sem::IntrinsicType::kTextureLoad) {
      exp = ctx.dst->create<ast::IdentifierExpression>(
          syms.textureLoadExternalSym);
      auto* coordsParam = ctx.Clone(call_expr->args[1]);
      params = {extTexPlane0BindingParam, extTexPlane1BindingParam, coordsParam,
                extTexParamsBindingParam};
    } else if (intrinsic->Type() == sem::IntrinsicType::kTextureSampleLevel) {
      exp = ctx.dst->create<ast::IdentifierExpression>(
          syms.textureSampleExternalSym);
      auto* samplerParam = ctx.Clone(call_expr->args[1]);
      auto* coordsParam = ctx.Clone(call_expr->args[2]);
      params = {extTexPlane0BindingParam, extTexPlane1BindingParam,
                samplerParam, coordsParam, extTexParamsBindingParam};
    }

    auto* newCall = ctx.dst->create<ast::CallExpression>(exp, params);
    ctx.Replace(call_expr, newCall);
  }

  ctx.Clone();
}

// Constructs a StructMemberList containing all of the members for the
// ExternalTextureParams struct.
ast::StructMemberList
MultiplanarExternalTextureTransform::createParamsStructMemberList(
    CloneContext& ctx,
    TransformSyms& syms) {
  ast::StructMemberList memberList;
  syms.numPlanes = ctx.dst->Symbols().New("numPlanes");
  memberList.push_back(ctx.dst->create<ast::StructMember>(
      syms.numPlanes, ctx.dst->ty.u32(), ast::DecorationList{}));
  syms.vr = ctx.dst->Symbols().New("vr");
  memberList.push_back(ctx.dst->create<ast::StructMember>(
      syms.vr, ctx.dst->ty.f32(), ast::DecorationList{}));
  syms.ug = ctx.dst->Symbols().New("ug");
  memberList.push_back(ctx.dst->create<ast::StructMember>(
      syms.ug, ctx.dst->ty.f32(), ast::DecorationList{}));
  syms.vg = ctx.dst->Symbols().New("vg");
  memberList.push_back(ctx.dst->create<ast::StructMember>(
      syms.vg, ctx.dst->ty.f32(), ast::DecorationList{}));
  syms.ub = ctx.dst->Symbols().New("ub");
  memberList.push_back(ctx.dst->create<ast::StructMember>(
      syms.ub, ctx.dst->ty.f32(), ast::DecorationList{}));

  return memberList;
}

// Constructs a VariableList containing all the parameters for the
// textureSampleExternal and textureLoadExternal functions. This function may be
// called twice if textureLoad and textureSampleLevel calls are present in the
// same shader. The symbols created here will be in different scopes, so it's
// fine if they get reused.
ast::VariableList
MultiplanarExternalTextureTransform::createTexFnExtParamsVarList(
    CloneContext& ctx,
    TransformSyms& syms,
    sem::IntrinsicType callType) {
  ast::VariableList varList;

  if (!syms.plane0Sym.IsValid()) {
    syms.plane0Sym = ctx.dst->Symbols().New("plane0");
  }
  varList.push_back(ctx.dst->create<ast::Variable>(
      syms.plane0Sym, ast::StorageClass::kNone, ast::Access::kUndefined,
      ctx.dst->ty.sampled_texture(ast::TextureDimension::k2d,
                                  ctx.dst->ty.f32()),
      true, nullptr, ast::DecorationList{}));

  if (!syms.plane1Sym.IsValid()) {
    syms.plane1Sym = ctx.dst->Symbols().New("plane1");
  }
  varList.push_back(ctx.dst->create<ast::Variable>(
      syms.plane1Sym, ast::StorageClass::kNone, ast::Access::kUndefined,
      ctx.dst->ty.sampled_texture(ast::TextureDimension::k2d,
                                  ctx.dst->ty.f32()),
      true, nullptr, ast::DecorationList{}));

  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    syms.smpSym = ctx.dst->Symbols().New("smp");
    varList.push_back(ctx.dst->create<ast::Variable>(
        syms.smpSym, ast::StorageClass::kNone, ast::Access::kUndefined,
        ctx.dst->ty.sampler(ast::SamplerKind::kSampler), true, nullptr,
        ast::DecorationList{}));
  }

  if (!syms.coordSym.IsValid()) {
    syms.coordSym = ctx.dst->Symbols().New("coord");
  }
  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    varList.push_back(ctx.dst->create<ast::Variable>(
        syms.coordSym, ast::StorageClass::kNone, ast::Access::kUndefined,
        ctx.dst->ty.vec2(ctx.dst->ty.f32()), true, nullptr,
        ast::DecorationList{}));
  } else if (callType == sem::IntrinsicType::kTextureLoad) {
    varList.push_back(ctx.dst->create<ast::Variable>(
        syms.coordSym, ast::StorageClass::kNone, ast::Access::kUndefined,
        ctx.dst->ty.vec2(ctx.dst->ty.i32()), true, nullptr,
        ast::DecorationList{}));
  }

  if (!syms.paramsSym.IsValid()) {
    syms.paramsSym = ctx.dst->Symbols().New("params");
  }
  varList.push_back(ctx.dst->create<ast::Variable>(
      syms.paramsSym, ast::StorageClass::kNone, ast::Access::kUndefined,
      ctx.dst->ty.type_name(syms.externalTextureParamsStruct), true, nullptr,
      ast::DecorationList{}));

  return varList;
}

// Constructs a StatementList containing all the statements making up the bodies
// of the textureSampleExternal and textureLoadExternal functions.
ast::StatementList
MultiplanarExternalTextureTransform::createTexFnExtStatementList(
    CloneContext& ctx,
    TransformSyms& syms,
    sem::IntrinsicType callType) {
  ast::StatementList statementList;

  ast::CallExpression* singlePlaneCall;
  ast::CallExpression* plane0Call;
  ast::CallExpression* plane1Call;
  if (callType == sem::IntrinsicType::kTextureSampleLevel) {
    // textureSampleLevel(plane0, smp, coord.xy, 0.0);
    singlePlaneCall = ctx.dst->create<ast::CallExpression>(
        ctx.dst->create<ast::IdentifierExpression>(
            ctx.dst->Sym("textureSampleLevel")),
        ast::ExpressionList{
            ctx.dst->create<ast::IdentifierExpression>(syms.plane0Sym),
            ctx.dst->create<ast::IdentifierExpression>(syms.smpSym),
            ctx.dst->create<ast::IdentifierExpression>(syms.coordSym),
            ctx.dst->create<ast::ScalarConstructorExpression>(
                ctx.dst->create<ast::FloatLiteral>(0.0))});
    // textureSampleLevel(plane0, smp, coord.xy, 0.0);
    plane0Call = ctx.dst->create<ast::CallExpression>(
        ctx.dst->create<ast::IdentifierExpression>(
            ctx.dst->Sym("textureSampleLevel")),
        ast::ExpressionList{
            ctx.dst->create<ast::IdentifierExpression>(syms.plane0Sym),
            ctx.dst->create<ast::IdentifierExpression>(syms.smpSym),
            ctx.dst->create<ast::IdentifierExpression>(syms.coordSym),
            ctx.dst->create<ast::ScalarConstructorExpression>(
                ctx.dst->create<ast::FloatLiteral>(0.0))});
    // textureSampleLevel(plane1, smp, coord.xy, 0.0);
    plane1Call = ctx.dst->create<ast::CallExpression>(
        ctx.dst->create<ast::IdentifierExpression>(
            ctx.dst->Sym("textureSampleLevel")),
        ast::ExpressionList{
            ctx.dst->create<ast::IdentifierExpression>(syms.plane1Sym),
            ctx.dst->create<ast::IdentifierExpression>(syms.smpSym),
            ctx.dst->create<ast::IdentifierExpression>(syms.coordSym),
            ctx.dst->create<ast::ScalarConstructorExpression>(
                ctx.dst->create<ast::FloatLiteral>(0.0))});
  } else if (callType == sem::IntrinsicType::kTextureLoad) {
    // textureLoad(plane0, coords.xy, 0);
    singlePlaneCall = ctx.dst->create<ast::CallExpression>(
        ctx.dst->create<ast::IdentifierExpression>(ctx.dst->Sym("textureLoad")),
        ast::ExpressionList{
            ctx.dst->create<ast::IdentifierExpression>(syms.plane0Sym),
            ctx.dst->create<ast::IdentifierExpression>(syms.coordSym),
            ctx.dst->create<ast::ScalarConstructorExpression>(
                ctx.dst->create<ast::SintLiteral>(0))});
    // textureLoad(plane0, coords.xy, 0);
    plane0Call = ctx.dst->create<ast::CallExpression>(
        ctx.dst->create<ast::IdentifierExpression>(ctx.dst->Sym("textureLoad")),
        ast::ExpressionList{
            ctx.dst->create<ast::IdentifierExpression>(syms.plane0Sym),
            ctx.dst->create<ast::IdentifierExpression>(syms.coordSym),
            ctx.dst->create<ast::ScalarConstructorExpression>(
                ctx.dst->create<ast::SintLiteral>(0))});
    // textureLoad(plane1, coords.xy, 0);
    plane1Call = ctx.dst->create<ast::CallExpression>(
        ctx.dst->create<ast::IdentifierExpression>(ctx.dst->Sym("textureLoad")),
        ast::ExpressionList{
            ctx.dst->create<ast::IdentifierExpression>(syms.plane1Sym),
            ctx.dst->create<ast::IdentifierExpression>(syms.coordSym),
            ctx.dst->create<ast::ScalarConstructorExpression>(
                ctx.dst->create<ast::SintLiteral>(0))});
  }

  // if (params.numPlanes == 1u) {
  //    return singlePlaneCall
  // }
  statementList.push_back(ctx.dst->create<ast::IfStatement>(
      ctx.dst->create<ast::BinaryExpression>(
          ast::BinaryOp::kEqual,
          ctx.dst->create<ast::MemberAccessorExpression>(
              ctx.dst->create<ast::IdentifierExpression>(syms.paramsSym),
              ctx.dst->create<ast::IdentifierExpression>(syms.numPlanes)),
          ctx.dst->create<ast::ScalarConstructorExpression>(
              ctx.dst->create<ast::UintLiteral>(1))),
      ctx.dst->create<ast::BlockStatement>(ast::StatementList{
          ctx.dst->create<ast::ReturnStatement>(singlePlaneCall)}),
      ast::ElseStatementList{}));

  // let y = plane0Call.r -0.0625;
  Symbol ySym = ctx.dst->Symbols().New("y");
  statementList.push_back(ctx.dst->create<ast::VariableDeclStatement>(
      ctx.dst->create<ast::Variable>(
          ySym, ast::StorageClass::kNone, ast::Access::kUndefined, nullptr,
          true,
          ctx.dst->create<ast::BinaryExpression>(
              ast::BinaryOp::kSubtract,
              ctx.dst->create<ast::MemberAccessorExpression>(
                  plane0Call, ctx.dst->create<ast::IdentifierExpression>(
                                  ctx.dst->Sym("r"))),
              ctx.dst->create<ast::ScalarConstructorExpression>(
                  ctx.dst->create<ast::FloatLiteral>(0.0625))),
          ast::DecorationList{})));

  // let uv = plane1Call.rg - 0.5;
  Symbol uvSym = ctx.dst->Symbols().New("uv");
  statementList.push_back(ctx.dst->create<ast::VariableDeclStatement>(
      ctx.dst->create<ast::Variable>(
          uvSym, ast::StorageClass::kNone, ast::Access::kUndefined, nullptr,
          true,
          ctx.dst->create<ast::BinaryExpression>(
              ast::BinaryOp::kSubtract,
              ctx.dst->create<ast::MemberAccessorExpression>(
                  plane1Call, ctx.dst->create<ast::IdentifierExpression>(
                                  ctx.dst->Sym("rg"))),
              ctx.dst->create<ast::ScalarConstructorExpression>(
                  ctx.dst->create<ast::FloatLiteral>(0.5))),
          ast::DecorationList{})));

  // let u = uv.x;
  Symbol uSym = ctx.dst->Symbols().New("u");
  statementList.push_back(ctx.dst->create<ast::VariableDeclStatement>(
      ctx.dst->create<ast::Variable>(
          uSym, ast::StorageClass::kNone, ast::Access::kUndefined, nullptr,
          true,
          ctx.dst->create<ast::MemberAccessorExpression>(
              ctx.dst->create<ast::IdentifierExpression>(uvSym),
              ctx.dst->create<ast::IdentifierExpression>(ctx.dst->Sym("x"))),
          ast::DecorationList{})));

  // let v = uv.y;
  Symbol vSym = ctx.dst->Symbols().New("v");
  statementList.push_back(ctx.dst->create<ast::VariableDeclStatement>(
      ctx.dst->create<ast::Variable>(
          vSym, ast::StorageClass::kNone, ast::Access::kUndefined, nullptr,
          true,
          ctx.dst->create<ast::MemberAccessorExpression>(
              ctx.dst->create<ast::IdentifierExpression>(uvSym),
              ctx.dst->create<ast::IdentifierExpression>(ctx.dst->Sym("y"))),
          ast::DecorationList{})));

  // let r = 1.164 * y + params.vr * v;
  Symbol rSym = ctx.dst->Symbols().New("r");
  statementList.push_back(ctx.dst->create<ast::VariableDeclStatement>(
      ctx.dst->create<ast::Variable>(
          rSym, ast::StorageClass::kNone, ast::Access::kUndefined, nullptr,
          true,
          ctx.dst->create<ast::BinaryExpression>(
              ast::BinaryOp::kAdd,
              ctx.dst->create<ast::BinaryExpression>(
                  ast::BinaryOp::kMultiply,
                  ctx.dst->create<ast::ScalarConstructorExpression>(
                      ctx.dst->create<ast::FloatLiteral>(1.164)),
                  ctx.dst->create<ast::IdentifierExpression>(ySym)),
              ctx.dst->create<ast::BinaryExpression>(
                  ast::BinaryOp::kMultiply,
                  ctx.dst->create<ast::MemberAccessorExpression>(
                      ctx.dst->create<ast::IdentifierExpression>(
                          syms.paramsSym),
                      ctx.dst->create<ast::IdentifierExpression>(syms.vr)),
                  ctx.dst->create<ast::IdentifierExpression>(vSym))),
          ast::DecorationList{})));

  // let g = 1.164 * y - params.ug * u - params.vg * v;
  Symbol gSym = ctx.dst->Symbols().New("g");
  statementList.push_back(ctx.dst->create<ast::VariableDeclStatement>(
      ctx.dst->create<ast::Variable>(
          gSym, ast::StorageClass::kNone, ast::Access::kUndefined, nullptr,
          true,
          ctx.dst->create<ast::BinaryExpression>(
              ast::BinaryOp::kSubtract,
              ctx.dst->create<ast::BinaryExpression>(
                  ast::BinaryOp::kSubtract,
                  ctx.dst->create<ast::BinaryExpression>(
                      ast::BinaryOp::kMultiply,
                      ctx.dst->create<ast::ScalarConstructorExpression>(
                          ctx.dst->create<ast::FloatLiteral>(1.164)),
                      ctx.dst->create<ast::IdentifierExpression>(ySym)),
                  ctx.dst->create<ast::BinaryExpression>(
                      ast::BinaryOp::kMultiply,
                      ctx.dst->create<ast::MemberAccessorExpression>(
                          ctx.dst->create<ast::IdentifierExpression>(
                              syms.paramsSym),
                          ctx.dst->create<ast::IdentifierExpression>(syms.ug)),
                      ctx.dst->create<ast::IdentifierExpression>(uSym))),
              ctx.dst->create<ast::BinaryExpression>(
                  ast::BinaryOp::kMultiply,
                  ctx.dst->create<ast::MemberAccessorExpression>(
                      ctx.dst->create<ast::IdentifierExpression>(
                          syms.paramsSym),
                      ctx.dst->create<ast::IdentifierExpression>(syms.vg)),
                  ctx.dst->create<ast::IdentifierExpression>(vSym))),
          ast::DecorationList{})));

  // let b = 1.164 * y + params.ub * u;
  Symbol bSym = ctx.dst->Symbols().New("b");
  statementList.push_back(ctx.dst->create<ast::VariableDeclStatement>(
      ctx.dst->create<ast::Variable>(
          bSym, ast::StorageClass::kNone, ast::Access::kUndefined, nullptr,
          true,
          ctx.dst->create<ast::BinaryExpression>(
              ast::BinaryOp::kAdd,
              ctx.dst->create<ast::BinaryExpression>(
                  ast::BinaryOp::kMultiply,
                  ctx.dst->create<ast::ScalarConstructorExpression>(
                      ctx.dst->create<ast::FloatLiteral>(1.164)),
                  ctx.dst->create<ast::IdentifierExpression>(ySym)),
              ctx.dst->create<ast::BinaryExpression>(
                  ast::BinaryOp::kMultiply,
                  ctx.dst->create<ast::MemberAccessorExpression>(
                      ctx.dst->create<ast::IdentifierExpression>(
                          syms.paramsSym),
                      ctx.dst->create<ast::IdentifierExpression>(syms.ub)),
                  ctx.dst->create<ast::IdentifierExpression>(uSym))),
          ast::DecorationList{})));

  // return vec4<f32>(r, g, b, 1.0);
  statementList.push_back(ctx.dst->create<ast::ReturnStatement>(
      ctx.dst->create<ast::TypeConstructorExpression>(
          ctx.dst->create<ast::Vector>(ctx.dst->create<ast::F32>(), 4),
          ast::ExpressionList{ctx.dst->create<ast::IdentifierExpression>(rSym),
                              ctx.dst->create<ast::IdentifierExpression>(gSym),
                              ctx.dst->create<ast::IdentifierExpression>(bSym),
                              ctx.dst->create<ast::ScalarConstructorExpression>(
                                  ctx.dst->create<ast::FloatLiteral>(1.0))})));

  return statementList;
}

}  // namespace transform
}  // namespace tint
