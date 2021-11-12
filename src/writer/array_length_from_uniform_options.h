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

#ifndef SRC_WRITER_ARRAY_LENGTH_FROM_UNIFORM_OPTIONS_H_
#define SRC_WRITER_ARRAY_LENGTH_FROM_UNIFORM_OPTIONS_H_

#include <unordered_map>

#include "src/sem/binding_point.h"

namespace tint {
namespace writer {

/// Options used to specify a mapping of binding points to indices into a UBO
/// from which to load buffer sizes.
struct ArrayLengthFromUniformOptions {
  /// Constructor
  ArrayLengthFromUniformOptions();
  /// Destructor
  ~ArrayLengthFromUniformOptions();
  /// Move constructor
  ArrayLengthFromUniformOptions(ArrayLengthFromUniformOptions&& rhs);

  sem::BindingPoint ubo_binding;
  std::unordered_map<sem::BindingPoint, uint32_t> bindpoint_to_size_index;
};

}  // namespace writer
}  // namespace tint

#endif  // SRC_WRITER_ARRAY_LENGTH_FROM_UNIFORM_OPTIONS_H_
