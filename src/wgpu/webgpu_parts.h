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

#ifndef SRC_WGPU_WEBGPU_PARTS_H_
#define SRC_WGPU_WEBGPU_PARTS_H_
#include <cstdint>
#include <vector>

namespace tint {
namespace wgpu {
enum class VertexFormat {
  UChar2 = 0x00000000,
  UChar4 = 0x00000001,
  Char2 = 0x00000002,
  Char4 = 0x00000003,
  UChar2Norm = 0x00000004,
  UChar4Norm = 0x00000005,
  Char2Norm = 0x00000006,
  Char4Norm = 0x00000007,
  UShort2 = 0x00000008,
  UShort4 = 0x00000009,
  Short2 = 0x0000000A,
  Short4 = 0x0000000B,
  UShort2Norm = 0x0000000C,
  UShort4Norm = 0x0000000D,
  Short2Norm = 0x0000000E,
  Short4Norm = 0x0000000F,
  Half2 = 0x00000010,
  Half4 = 0x00000011,
  Float = 0x00000012,
  Float2 = 0x00000013,
  Float3 = 0x00000014,
  Float4 = 0x00000015,
  UInt = 0x00000016,
  UInt2 = 0x00000017,
  UInt3 = 0x00000018,
  UInt4 = 0x00000019,
  Int = 0x0000001A,
  Int2 = 0x0000001B,
  Int3 = 0x0000001C,
  Int4 = 0x0000001D,
};

enum class InputStepMode {
  Vertex = 0x00000000,
  Instance = 0x00000001,
};

struct VertexAttributeDescriptor {
  VertexFormat format;
  uint64_t offset;
  uint32_t shaderLocation;
};

struct VertexBufferLayoutDescriptor {
  VertexBufferLayoutDescriptor();
  VertexBufferLayoutDescriptor(
      uint64_t inArrayStride,
      InputStepMode inStepMode,
      std::vector<VertexAttributeDescriptor> inAttributes);
  VertexBufferLayoutDescriptor(const VertexBufferLayoutDescriptor& other);
  VertexBufferLayoutDescriptor(VertexBufferLayoutDescriptor&& other);
  VertexBufferLayoutDescriptor& operator=(VertexBufferLayoutDescriptor other);
  ~VertexBufferLayoutDescriptor();

  friend void swap(VertexBufferLayoutDescriptor& first,
                   VertexBufferLayoutDescriptor& second);

  uint64_t arrayStride = 0;
  InputStepMode stepMode = InputStepMode::Vertex;
  std::vector<VertexAttributeDescriptor> attributes;
};

struct VertexStateDescriptor {
  VertexStateDescriptor();
  VertexStateDescriptor(
      std::vector<VertexBufferLayoutDescriptor> inVertexBuffers);
  VertexStateDescriptor(const VertexStateDescriptor& other);
  VertexStateDescriptor(VertexStateDescriptor&& other);
  VertexStateDescriptor& operator=(VertexStateDescriptor other);
  ~VertexStateDescriptor();

  friend void swap(VertexStateDescriptor& first, VertexStateDescriptor& second);

  std::vector<VertexBufferLayoutDescriptor> vertexBuffers;
};

}  // namespace wgpu
}  // namespace tint

#endif  // SRC_WGPU_WEBGPU_PARTS_H_
