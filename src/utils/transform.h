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

#include <type_traits>
#include <vector>

#include "src/traits.h"

namespace tint {
namespace utils {
namespace detail {

template <typename TRANSFORM, typename ENABLE = void>
struct CallTransformHelper {
  template <typename ELEMENT>
  inline auto operator()(TRANSFORM&& transform, ELEMENT&& el, size_t i) const {
    return transform(std::forward<ELEMENT>(el), i);
  }
};

template <typename TRANSFORM>
struct CallTransformHelper<
    TRANSFORM,
    std::enable_if_t<traits::SignatureOfT<TRANSFORM>::parameter_count == 1>> {
  template <typename ELEMENT>
  inline auto operator()(TRANSFORM&& transform, ELEMENT&& el, size_t) const {
    return transform(std::forward<ELEMENT>(el));
  }
};

}  // namespace detail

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
