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

#include "src/wgpu/webgpu_parts.h"

namespace tint {
namespace wgpu {
VertexStateDescriptor::VertexStateDescriptor() = default;
VertexStateDescriptor::~VertexStateDescriptor() = default;
VertexStateDescriptor::VertexStateDescriptor(const VertexStateDescriptor&) =
    default;
VertexStateDescriptor::VertexStateDescriptor(
    std::vector<VertexBufferLayoutDescriptor> vertexBuffers)
    : vertexBuffers(std::move(vertexBuffers)) {}
VertexBufferLayoutDescriptor::VertexBufferLayoutDescriptor() = default;
VertexBufferLayoutDescriptor::~VertexBufferLayoutDescriptor() = default;
VertexBufferLayoutDescriptor::VertexBufferLayoutDescriptor(
    const VertexBufferLayoutDescriptor&) = default;
VertexBufferLayoutDescriptor::VertexBufferLayoutDescriptor(
    uint64_t arrayStride,
    InputStepMode stepMode,
    std::vector<VertexAttributeDescriptor> attributes)
    : arrayStride(arrayStride),
      stepMode(stepMode),
      attributes(std::move(attributes)) {}
}  // namespace wgpu
}  // namespace tint
