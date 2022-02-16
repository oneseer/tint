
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

#ifndef SRC_TINT_UTILS_VECTOR_H_
#define SRC_TINT_UTILS_VECTOR_H_

#include <vector>

namespace tint {
namespace utils {

/// @param in a vector of `IN`
/// @returns a vector of `OUT` with the elements of `in` `static_cast` to `OUT`.
template <typename OUT, typename IN>
std::vector<OUT> CastVec(const std::vector<IN*>& in) {
  std::vector<OUT> out;
  out.reserve(in.size());
  for (auto el : in) {
    out.emplace_back(static_cast<OUT>(el));
  }
  return out;
}

/// @param in a vector of `T*`
/// @returns a vector of `const T*` with the content of `in`.
template <typename T>
std::vector<const T*> ToConstPtrVec(const std::vector<T*>& in) {
  return CastVec<const T*>(in);
}

}  // namespace utils
}  // namespace tint

#endif  // SRC_TINT_UTILS_VECTOR_H_
