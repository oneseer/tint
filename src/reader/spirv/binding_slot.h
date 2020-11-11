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

#ifndef SRC_READER_SPIRV_BINDNG_SLOT_H_
#define SRC_READER_SPIRV_BINDNG_SLOT_H_

#include <ostream>

namespace tint {
namespace reader {
namespace spirv {

/// A BindingSlot is the address of a resource binding, from the shader's
/// perspective.
struct BindingSlot {
  BindingSlot() {}
  BindingSlot(uint32_t s, uint32_t b) : set(s), binding(b) {}
  BindingSlot(const BindingSlot&) = default;
  uint32_t set = 0;      // Like SPIR-V DescriptorSet
  uint32_t binding = 0;  // Like SPIR-V Binding

  /// Equality operator for BindingSlot.
  /// @param rhs right-hand side of comparison
  /// @returns true if lhs equals rhs
  bool operator==(const BindingSlot& rhs) {
    return (this->set == rhs.set) && (this->binding == rhs.binding);
  }

  /// Inequality operator for BindingSlot.
  /// @param rhs right-hand side of comparison
  /// @returns true if lhs does not equal rhs
  bool operator!=(const BindingSlot& rhs) { return !((*this) == rhs); }

  /// Less-than comparator for BindingSlot.
  /// @param rhs right-hand side of comparison
  /// @returns true if lhs is less than rhs
  bool operator<(const BindingSlot& rhs) {
    return (this->set < rhs.set) ||
           ((this->set == rhs.set) && (this->binding < rhs.binding));
  }
};

/// Emits the given BindingSlot to the output stream.
/// @param out the output stream
/// @param bs the BindingSlot object to be emitted
/// @returns the modified stream
std::ostream& operator<<(std::ostream& out, const BindingSlot& bs);

}  // namespace spirv
}  // namespace reader
}  // namespace tint

#endif  // SRC_READER_SPIRV_BINDNG_SLOT_H_
