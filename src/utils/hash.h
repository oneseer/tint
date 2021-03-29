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

#ifndef SRC_UTILS_HASH_H_
#define SRC_UTILS_HASH_H_

#include <bitset>
#include <functional>

namespace tint {
namespace utils {
namespace detail {

// When hashing sparse structures we want to iteratively build a hash value with
// only parts of the data. HashCombine "hashes" together an existing hash and
// hashable values.
//
// Example usage to compute the hash of a mask and values corresponding to the
// mask:
//
//    size_t hash = Hash(mask):
//    for (uint32_t i : IterateBitSet(mask)) { HashCombine(&hash, hashables[i]);
//    } return hash;
template <typename T>
void HashCombine(size_t* hash, const T& value) {
  const size_t offset = static_cast<size_t>(0x9e3779b97f4a7c16);
  *hash ^= std::hash<T>()(value) + offset + (*hash << 6) + (*hash >> 2);
}

template <typename T, typename... ARGS>
void HashCombine(size_t* hash, const T& value, const ARGS&... args) {
  HashCombine(hash, value);
  HashCombine(hash, args...);
}

}  // namespace detail

/// @returns a hash of the combined arguments. The returned hash is dependent on
/// the order of the arguments.
template <typename... ARGS>
size_t Hash(const ARGS&... args) {
  size_t hash = 102931;  // seed with an arbitrary prime
  detail::HashCombine(&hash, args...);
  return hash;
}

}  // namespace utils
}  // namespace tint

#endif  // SRC_UTILS_HASH_H_
