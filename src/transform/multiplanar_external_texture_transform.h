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

#ifndef SRC_TRANSFORM_MULTIPLANAR_EXTERNAL_TEXTURE_TRANSFORM_H_
#define SRC_TRANSFORM_MULTIPLANAR_EXTERNAL_TEXTURE_TRANSFORM_H_

#include <unordered_map>
#include <utility>

#include "src/ast/struct_member.h"
#include "src/sem/binding_point.h"
#include "src/sem/intrinsic_type.h"
#include "src/transform/transform.h"

namespace tint {
namespace transform {

// BindingPoint is an alias to sem::BindingPoint
using BindingPoint = sem::BindingPoint;

// This struct identifies the binding groups and locations for new bindings to
// use when transforming a texture_external instance.
struct BindingPoints {
  BindingPoint plane1;
  BindingPoint params;
};

// This struct stores symbols for new bindings created as a result of
// transforming a texture_external instance.
struct NewBindingSymbols {
  Symbol extTexParamsBindingSym;
  Symbol extTexPlane1BindingSym;
};

///
/// Because an external texture is comprised of 1-3 texture views we can simply
/// transform external textures into the appropriate number of sampled textures.
/// This allows us to share SPIR-V/HLSL writer paths for sampled textures
/// instead of adding dedicated writer paths for external textures.
/// ExternalTextureTransform performs this transformation.
class MultiplanarExternalTextureTransform
    : public Castable<MultiplanarExternalTextureTransform, Transform> {
 public:
  using BindingsMap = std::unordered_map<BindingPoint, BindingPoints>;

  struct NewBindingPoints : public Castable<Data, transform::Data> {
    /// Constructor
    /// @param bm a map to the new binding slots to use.
    explicit NewBindingPoints(BindingsMap bm);

    /// Destructor
    ~NewBindingPoints() override;

    /// A map of new binding points to use.
    const BindingsMap bindingsMap;
  };

  /// Constructor
  MultiplanarExternalTextureTransform();
  /// Destructor
  ~MultiplanarExternalTextureTransform() override;

 private:
  // Storage for symbols associated with the transform
  struct TransformSyms {
    Symbol numPlanes;

    // Symbols associated with the externalTextureParams binding
    Symbol vr;
    Symbol ug;
    Symbol vg;
    Symbol ub;
    Symbol externalTextureParamsStruct;

    // Symbols for the params of the textureSampleExternal call
    Symbol plane0Sym;
    Symbol plane1Sym;
    Symbol smpSym;
    Symbol coordSym;
    Symbol paramsSym;

    // Symbol for the textureLoadExternal function
    Symbol textureLoadExternalSym;
    // Symbol for the textureSampleExternal function
    Symbol textureSampleExternalSym;

    // Storage for new bindings that have been created corresponding to an
    // original texture_external binding.
    std::unordered_map<Symbol, NewBindingSymbols> newBindingSymbols;

    TransformSyms();
    ~TransformSyms();
  };

 protected:
  /// Runs the transform using the CloneContext built for transforming a
  /// program. Run() is responsible for calling Clone() on the CloneContext.
  /// @param ctx the CloneContext primed with the input program and
  /// ProgramBuilder
  /// @param inputs optional extra transform-specific input data
  /// @param outputs optional extra transform-specific output data
  void Run(CloneContext& ctx, const DataMap& inputs, DataMap& outputs) override;
  ast::StructMemberList createParamsStructMemberList(CloneContext& ctx,
                                                     TransformSyms& syms);
  ast::VariableList createTexFnExtParamsVarList(CloneContext& ctx,
                                                TransformSyms& syms,
                                                sem::IntrinsicType callType);
  ast::StatementList createTexFnExtStatementList(CloneContext& ctx,
                                                 TransformSyms& syms,
                                                 sem::IntrinsicType callType);
};

}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_MULTIPLANAR_EXTERNAL_TEXTURE_TRANSFORM_H_
