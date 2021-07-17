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

#include <random>
#include <string>
#include <utility>
#include <vector>

namespace tint {
namespace fuzzers {
namespace regex_fuzzer {

/// A function that given a set of delimiters, returns a region enclosed
/// by these delimiters.
/// @param delims - the delimiters of the enclosed region
/// @param s_init - the initial string(WGSL code) that will be mutated
/// @return a vector of pairs with all the matches where the first element of
/// the
///     pair represents the starting index of a match and the second element
///     represents its length
std::vector<std::pair<int, int>> WgslRegex(const std::string& delims,
                                           std::string& s_init);

/// A function that, given an initial string(valid WGSL code) and a set of
/// delimiters, generates a new set of strings(valid or invalid WGSL code) by
/// removing the regions delimited by these set of delimiters, swaps two
/// delimiters with a low probability).
/// @param s_init - the initial string(WGSL code) that will be mutated
/// @param Size - size of the string that will be mutated
/// @param delimiter - the delimiter that will be used to find enclosed regions
/// enclosed regions.
/// @return size of the mutated string

size_t FuzzEnclosedRegions(uint8_t* s_init,
                           size_t Size,
                           const std::string& delimiter,
                           std::mt19937&);
}  // namespace regex_fuzzer
}  // namespace fuzzers
}  // namespace tint
