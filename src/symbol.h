// Copyright 2020 The Tint Authors.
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

#ifndef SRC_SYMBOL_H_
#define SRC_SYMBOL_H_

#include <string>

namespace tint {

/// A symbol in the symbol table
using Symbol = uint32_t;

namespace symbol {

/// Marker for an invalid symbol
constexpr Symbol kInvalid = static_cast<uint32_t>(-1);

}  // namespace symbol

/// Converts a symbol to a unique string representation
/// @param symbol the symbol to convert
/// @returns the string form of `symbol`
std::string SymbolToStr(const Symbol symbol);

}  // namespace tint

#endif  // SRC_SYMBOL_H_
