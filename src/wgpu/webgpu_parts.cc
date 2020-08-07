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

VertexBufferLayoutDescriptor& VertexBufferLayoutDescriptor::operator=(
    const VertexBufferLayoutDescriptor& other) {
  this->arrayStride = other.arrayStride;
  this->stepMode = other.stepMode;
  this->attributes = other.attributes;
  return *this;
}

VertexBufferLayoutDescriptor& VertexBufferLayoutDescriptor::operator=(
    const VertexBufferLayoutDescriptor&& other) {
  this->arrayStride = std::move(other.arrayStride);
  this->stepMode = std::move(other.stepMode);
  this->attributes = std::move(other.attributes);
  return *this;
}

VertexBufferLayoutDescriptor::~VertexBufferLayoutDescriptor() = default;

VertexStateDescriptor::VertexStateDescriptor() = default;

VertexStateDescriptor::VertexStateDescriptor(
    std::vector<VertexBufferLayoutDescriptor> inVertexBuffers)
    : vertexBuffers(std::move(inVertexBuffers)) {}

VertexStateDescriptor::VertexStateDescriptor(const VertexStateDescriptor& other)
    : vertexBuffers(other.vertexBuffers) {}

VertexStateDescriptor& VertexStateDescriptor::operator=(
    const VertexStateDescriptor& other) {
  this->vertexBuffers = other.vertexBuffers;
  return *this;
}

VertexStateDescriptor& VertexStateDescriptor::operator=(
    const VertexStateDescriptor&& other) {
  this->vertexBuffers = std::move(other.vertexBuffers);
  return *this;
}

VertexStateDescriptor::~VertexStateDescriptor() = default;
}  // namespace wgpu
}  // namespace tint
