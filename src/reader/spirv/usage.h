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

class SamplerUsage;
;
class TextureUsage;

/// Records the
class Usage {
 public:
  virtual ~Usage();

  /// @returns true if this usage is a sampler usage.
  virtual bool IsSampler() const { return false; }
  /// @returns this object as a sampler usage.
  virtual SamplerUsage* AsSampler() { return nullptr; }
  /// @returns this object as a sampler usage.
  virtual const SamplerUsage* AsSampler() const { return nullptr; }

  /// @returns true if this usage is a texture usage.
  virtual bool IsTexture() const { return false; }
  /// @returns this object as a texture usage.
  virtual TextureUsage* AsTexture() { return nullptr; }
  /// @returns this object as a texture usage.
  virtual const TextureUsage* AsTexture() const { return nullptr; }

  /// @returns true if this usage is internally consistent
  virtual bool IsValid() const { return false; }

  /// @returns true if the usage fully determines a WebGPU binding type.
  virtual bool IsComplete() const { return true; }

  std::ostream& operator<<(std::ostream& out) const;
};

class SamplerUsage : public Usage {
 public:
  SamplerUsage() {}
  ~SamplerUsage() override;

  bool IsSampler() const override { return true; }
  SamplerUsage* AsSampler() override { return this; }
  const SamplerUsage* AsSampler() const override { return this; }

  bool IsValid() const override { return true; }

  std::ostream& operator<<(std::ostream& out) const;

 private:
  bool is_comparison_sampler_ = false;
};

class TextureUsage : public Usage {
 public:
  TextureUsage() {}
  ~TextureUsage() override;

  bool IsTexture() const override { return true; }
  TextureUsage* AsTexture() override { return this; }
  const TextureUsage* AsTexture() const override { return this; }

  bool IsValid() const override;
  bool IsComplete() const override;

  std::ostream& operator<<(std::ostream& out) const;

 private:
  /// @returns true if this is a storage texture usage.
  bool NeedsStorage() const {
    return needs_storage_read_ || needs_storage_write_;
  }

  bool needs_sampled_ = false;
  bool needs_multisampled_ = false;  // This implies it's sampled as well.
  bool needs_storage_read_ = false;
  bool needs_storage_write_ = false;
};

inline std::ostream& operator<<(std::ostream& out, const Usage& u) {
  return u.operator<<(out);
}

inline std::ostream& operator<<(std::ostream& out, const TextureUsage& u) {
  return u.operator<<(out);
}

inline std::ostream& operator<<(std::ostream& out, const SamplerUsage& u) {
  return u.operator<<(out);
}

}  // namespace spirv
}  // namespace reader
}  // namespace tint

#endif  // SRC_READER_SPIRV_USAGE_H_
