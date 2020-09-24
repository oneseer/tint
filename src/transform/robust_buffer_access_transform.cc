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

#include "src/transform/robust_buffer_access_transform.h"

namespace tint {
namespace transform {

RobustBufferAccessTransform::RobustBufferAccessTransform(Context* ctx,
                                                         ast::Module* mod)
    : ctx_(ctx), mod_(mod) {}

RobustBufferAccessTransform::~RobustBufferAccessTransform() = default;

bool RobustBufferAccessTransform::Run() {
  return true;
}

}  // namespace transform
}  // namespace tint
