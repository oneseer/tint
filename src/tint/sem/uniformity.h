// Copyright 2022 The Tint Authors.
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

#ifndef SRC_TINT_SEM_UNIFORMITY_H_
#define SRC_TINT_SEM_UNIFORMITY_H_

#include <bitset>

#include "src/tint/sem/limits.h"

namespace tint::sem::uniformity {

enum class Level {
  kInvocation,  // No uniformity
  kQuad,        // Same as kSubgroup for some backends
  kSubgroup,    // Broadcast uniformity
  kWorkgroup,   // Workgroup uniformity
  kConstant,    // Absolute uniformity
};

/// Info describes control flow or value uniformity.
struct Info {
  /// Each i'th set bit indicates that function's i'th parameter influences the
  /// uniformity of this node.
  std::bitset<limits::kMaxParameters> parameters;

  /// The maximum guaranteed uniformity of the node.
  /// The actual uniformity can be calculated by taking the minimum of this
  /// value and the uniformity of all function arguments that have a bit set
  /// in #parameters.
  Level level;
};

/// Equality operator
/// @param a the first Info
/// @param b the first Info
/// @returns true if the Infos are equal
inline bool operator==(const Info& a, const Info& b) {
  return a.parameters == b.parameters && a.level == b.level;
}

}  // namespace tint::sem::uniformity

namespace std {

/// Custom std::hash specialization for tint::sem::uniformity::Info.
template <>
class hash<tint::sem::uniformity::Info> {
 public:
  /// @param info the tint::sem::uniformity::Info
  /// @return the Symbol internal value
  inline std::size_t operator()(const tint::sem::uniformity::Info& info) const {
    return tint::utils::Hash(info.parameters, info.level);
  }
};

}  // namespace std

#endif  // SRC_TINT_SEM_UNIFORMITY_H_
