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

#include "src/rtti.h"

namespace tint {

/// @return the runtime type information for this class.
RTTI* RTTIObject::StaticRTTI() {
  static RTTI rtti;
  return &rtti;
}

bool RTTIObject::Is(RTTI* ty) const {
  for (RTTI const* rtti = GetRTTI(); rtti != nullptr; rtti = rtti->base) {
    if (rtti == ty) {
      return true;
    }
  }
  return false;
}

}  // namespace tint
