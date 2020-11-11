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

#ifndef SRC_READER_SPIRV_USAGE_H_
#define SRC_READER_SPIRV_USAGE_H_

#include <ostream>

namespace tint {
namespace reader {
namespace spirv {

/// Records the
class Usage {
 public:
  Usage();
  explicit Usage(const Usage& other);
  ~Usage();

  /// @returns true if this usage is a sampler usage.
  bool IsSampler() const { return is_sampler_; }

  /// @returns true if this usage is a texture usage.
  bool IsTexture() const { return is_texture_; }

  /// @returns true if this usage is internally consistent
  bool IsValid() const;

  /// @returns true if the usage fully determines a WebGPU binding type.
  bool IsComplete() const;

  bool NeedsStorage() const {
    return needs_storage_read_ || needs_storage_write_;
  }

  std::ostream& operator<<(std::ostream& out) const;

 private:
  // Sampler properties.
  bool is_sampler_ = false;
  bool is_comparison_sampler_ = false;

  // Texture properties.
  bool is_texture_ = false;
  bool needs_sampled_ = false;
  bool needs_multisampled_ = false;  // This implies it's sampled as well.
  bool needs_storage_read_ = false;
  bool needs_storage_write_ = false;
};

inline std::ostream& operator<<(std::ostream& out, const Usage& u) {
  return u.operator<<(out);
}

}  // namespace spirv
}  // namespace reader
}  // namespace tint

#endif  // SRC_READER_SPIRV_USAGE_H_
