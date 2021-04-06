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

#ifndef SRC_TRANSFORM_PIECEWISE_CONSTRUCT_H_
#define SRC_TRANSFORM_PIECEWISE_CONSTRUCT_H_

#include <utility>

#include "src/transform/transform.h"

namespace tint {

// Forward declarations
class CloneContext;

namespace transform {

/// PiecewiseConstruct is a transform used to replace structure construction
/// with individual field assignments.
/// Example:
///
/// Input:
///
/// ```
/// struct S {
///   a : f32;
///   b : i32;
///   c : u32;
/// };
///
/// fn main() -> void {
///   var v : S = S(1.0, 2, 3u);
/// }
/// ```
///
/// Output:
///
/// ```
/// struct S {
///   a : f32;
///   b : i32;
///   c : u32;
/// };
///
/// fn main() -> void {
///   var tint_symbol_1 : S;
///   tint_symbol_1.a = 1.0;
///   tint_symbol_1.b = 2;
///   tint_symbol_1.c = 3u;
///   var v : S = tint_symbol_1;
/// }
/// ```
class PiecewiseConstruct : public Transform {
 public:
  /// Constructor
  PiecewiseConstruct();
  ~PiecewiseConstruct() override;

  /// Runs the transform on `program`, returning the transformation result.
  /// @param program the source program to transform
  /// @param data optional extra transform-specific data
  /// @returns the transformation result
  Output Run(const Program* program, const DataMap& data = {}) override;
};

}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_PIECEWISE_CONSTRUCT_H_
