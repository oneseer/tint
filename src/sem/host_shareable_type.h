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

#ifndef SRC_SEM_HOST_SHAREABLE_TYPE_H_
#define SRC_SEM_HOST_SHAREABLE_TYPE_H_

#include <string>

#include "src/sem/type.h"

namespace tint {
namespace sem {

/// An abstract base class for types the are host-sharable
class HostShareableType : public Castable<HostShareableType, Type> {
 public:
  /// Constructor
  HostShareableType();
  /// Move constructor
  HostShareableType(HostShareableType&&);
  ~HostShareableType() override;

  /// @returns the size in bytes of the type. This may include tail padding.
  virtual uint32_t Size() const = 0;

  /// @returns the alignment in bytes of the type. This may include tail
  /// padding.
  virtual uint32_t Align() const = 0;
};

}  // namespace sem
}  // namespace tint

#endif  // SRC_SEM_HOST_SHAREABLE_TYPE_H_
