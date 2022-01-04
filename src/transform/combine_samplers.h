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

#ifndef SRC_TRANSFORM_COMBINE_SAMPLERS_H_
#define SRC_TRANSFORM_COMBINE_SAMPLERS_H_

#include <unordered_map>

#include "src/sem/variable.h"
#include "src/transform/transform.h"

namespace tint {
namespace transform {

typedef std::unordered_map<sem::TextureSamplerPair, const ast::Variable*>
    CombinedTextureSamplerMap;

class CombineSamplers : public Castable<CombineSamplers, Transform> {
 public:
  /// Constructor
  CombineSamplers();

  /// Destructor
  ~CombineSamplers() override;

 protected:
  /// Runs the transform using the CloneContext built for transforming a
  /// program. Run() is responsible for calling Clone() on the CloneContext.
  /// @param ctx the CloneContext primed with the input program and
  /// ProgramBuilder
  /// @param inputs optional extra transform-specific input data
  /// @param outputs optional extra transform-specific output data
  void Run(CloneContext& ctx, const DataMap& inputs, DataMap& outputs) override;

 private:
  CombinedTextureSamplerMap global_combined_texture_samplers_;
  std::unordered_map<const sem::Function*, CombinedTextureSamplerMap>
      function_combined_texture_samplers_;
  const ast::Variable* dummy_sampler_ = nullptr;
  const ast::Type* CreateCombinedASTTypeFor(CloneContext& ctx,
                                            const sem::Type* texture_type,
                                            const sem::Type* sampler_type);
};

}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_COMBINE_SAMPLERS_H_
