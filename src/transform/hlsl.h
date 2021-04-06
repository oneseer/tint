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

#ifndef SRC_TRANSFORM_HLSL_H_
#define SRC_TRANSFORM_HLSL_H_

#include <string>

#include "src/ast/internal_decoration.h"
#include "src/transform/transform.h"

namespace tint {

// Forward declarations
class CloneContext;

namespace transform {

/// Hlsl is a transform used to sanitize a Program for use with the Hlsl writer.
/// Passing a non-sanitized Program to the Hlsl writer will result in undefined
/// behavior.
class Hlsl : public Transform {
 public:
  class Intrinsic : public Castable<Intrinsic, ast::InternalDecoration> {
   public:
    enum Type {
      /// `intrinsic_get_dimensions(X, Y)` -> `X.GetDimensions(Y)`
      kGetDimensions,
    };

    /// Constructor
    explicit Intrinsic(Type ty);
    /// Destructor
    ~Intrinsic() override;

    /// @return a short decription of the internal decoration which will be
    /// displayed as `[[internal(<name>)]]`
    std::string Name() const override;

    /// Performs a deep clone of this object using the CloneContext `ctx`.
    /// @param ctx the clone context
    /// @return the newly cloned object
    Intrinsic* Clone(CloneContext* ctx) const override;

    Type const type;
  };

  /// Constructor
  Hlsl();
  ~Hlsl() override;

  /// Runs the transform on `program`, returning the transformation result.
  /// @param program the source program to transform
  /// @param data optional extra transform-specific data
  /// @returns the transformation result
  Output Run(const Program* program, const DataMap& data = {}) override;

 private:
  /// Calculates runtime-sized array length of the RWByteAddressBuffer storage
  /// buffer, stores this is a private global variable, and replaces all calls
  /// to arrayLength() with these constants.
  void PatchRuntimeArrayLengths(CloneContext& ctx) const;

  /// Hoists the array and structure initializers to a constant variable,
  /// declared just before the statement of usage. See crbug.com/tint/406 for
  /// more details
  void PromoteInitializersToConstVar(CloneContext& ctx) const;

  /// Add an empty shader entry point if none exist in the module.
  void AddEmptyEntryPoint(CloneContext& ctx) const;
};

}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_HLSL_H_
