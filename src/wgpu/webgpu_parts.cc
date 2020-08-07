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
VertexBufferLayoutDescriptor::VertexBufferLayoutDescriptor() = default;

VertexBufferLayoutDescriptor::VertexBufferLayoutDescriptor(
    uint64_t inArrayStride,
    InputStepMode inStepMode,
    std::vector<VertexAttributeDescriptor> inAttributes)
    : arrayStride(std::move(inArrayStride)),
      stepMode(std::move(inStepMode)),
      attributes(std::move(inAttributes)) {}

VertexBufferLayoutDescriptor::VertexBufferLayoutDescriptor(
    const VertexBufferLayoutDescriptor& other)
    : arrayStride(other.arrayStride),
      stepMode(other.stepMode),
      attributes(other.attributes) {}

VertexBufferLayoutDescriptor::VertexBufferLayoutDescriptor(
    VertexBufferLayoutDescriptor&& other)
    : VertexBufferLayoutDescriptor() {
  swap(*this, other);
}

VertexBufferLayoutDescriptor& VertexBufferLayoutDescriptor::operator=(
    VertexBufferLayoutDescriptor other) {
  swap(*this, other);
  return *this;
}

void swap(VertexBufferLayoutDescriptor& first,
          VertexBufferLayoutDescriptor& second) {
  using std::swap;
  // test
  std::swap(first.arrayStride, second.arrayStride);
  std::swap(first.stepMode, second.stepMode);
  std::swap(first.attributes, second.attributes);
}

VertexBufferLayoutDescriptor::~VertexBufferLayoutDescriptor() = default;

VertexStateDescriptor::VertexStateDescriptor() = default;

VertexStateDescriptor::VertexStateDescriptor(
    std::vector<VertexBufferLayoutDescriptor> inVertexBuffers)
    : vertexBuffers(std::move(inVertexBuffers)) {}

VertexStateDescriptor::VertexStateDescriptor(const VertexStateDescriptor& other)
    : vertexBuffers(other.vertexBuffers) {}

VertexStateDescriptor::VertexStateDescriptor(VertexStateDescriptor&& other)
    : VertexStateDescriptor() {
  swap(*this, other);
}

VertexStateDescriptor& VertexStateDescriptor::operator=(
    VertexStateDescriptor other) {
  swap(*this, other);
  return *this;
}

VertexStateDescriptor::~VertexStateDescriptor() = default;

void swap(VertexStateDescriptor& first, VertexStateDescriptor& second) {
  using std::swap;

  std::swap(first.vertexBuffers, second.vertexBuffers);
}
}  // namespace wgpu
}  // namespace tint
