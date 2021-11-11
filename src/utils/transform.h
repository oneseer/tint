// Copyright 2021 The Tint Authors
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

#ifndef SRC_UTILS_TRANSFORM_H_
#define SRC_UTILS_TRANSFORM_H_

#include <algorithm>
#include <type_traits>
#include <utility>
#include <vector>

#include "src/traits.h"

namespace tint {
namespace utils {

namespace detail {

/// Traits helper for calling the TRANSFORM function with or without the
/// `size_t` argument, depending on the number of parameters of the TRANSFORM
/// function.
/// This is the default implementation, which expects TRANSFORM to have the
/// signature `R(ELEMENT, size_t)`
template <typename TRANSFORM, typename ENABLE = void>
struct CallTransformHelper {
  /// Delegates the call to `transform` passing both `el` and `i`.
  /// @param transform the transform function with the signature
  /// `R(ELEMENT, size_t)`
  /// @param el the element value
  /// @param i the element index
  /// @returns the transformed element value
  template <typename ELEMENT>
  inline auto operator()(TRANSFORM&& transform, ELEMENT&& el, size_t i) const {
    return transform(std::forward<ELEMENT>(el), i);
  }
};

/// Specialization of CallTransformHelper, which expects TRANSFORM to have the
/// signature `R(ELEMENT)`
template <typename TRANSFORM>
struct CallTransformHelper<
    TRANSFORM,
    std::enable_if_t<traits::SignatureOfT<TRANSFORM>::parameter_count == 1>> {
  /// Delegates the call to `transform` passing `el` and omitting the index.
  /// @param transform the transform function with the signature `R(ELEMENT)`
  /// @param el the element value
  /// @returns the transformed element value
  template <typename ELEMENT>
  inline auto operator()(TRANSFORM&& transform, ELEMENT&& el, size_t) const {
    return transform(std::forward<ELEMENT>(el));
  }
};

}  // namespace detail

/// Transform performs an element-wise transformation of a vector.
/// @param in the input vector.
/// @param transform the transformation function. Can have the signature:
/// `OUT(IN, size_t)` or `OUT(IN)`
/// @returns a new vector with each element of the source vector transformed by
/// `transform`.
template <typename IN,
          typename TRANSFORM,
          typename OUT = typename traits::SignatureOfT<TRANSFORM>::ret>
std::vector<OUT> Transform(const std::vector<IN>& in, TRANSFORM&& transform) {
  std::vector<OUT> out(in.size());
  for (size_t i = 0; i < out.size(); i++) {
    out[i] = detail::CallTransformHelper<TRANSFORM>()(
        std::forward<TRANSFORM>(transform), in[i], i);
  }
  return out;
}

}  // namespace utils
}  // namespace tint

#endif  // SRC_UTILS_TRANSFORM_H_
