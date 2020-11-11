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

#include "src/reader/spirv/usage.h"

namespace tint {
namespace reader {
namespace spirv {

Usage::Usage() {}
Usage::Usage(const Usage& other) = default;
Usage::~Usage() = default;

std::ostream& Usage::operator<<(std::ostream& out) const {
  out << "Usage(";
  if (IsSampler()) {
    out << "Sampler(";
    if (is_comparison_sampler_) {
      out << " comparison";
    }
    out << " )";
  }
  if (IsTexture()) {
    out << "Texture(";
    if (needs_sampled_) {
      out << " needs_sampled";
    }
    if (needs_multisampled_) {
      out << " ms";
    }
    if (needs_storage_read_) {
      out << " read";
    }
    if (needs_storage_write_) {
      out << " write";
    }
    out << " )";
  }
  out << ")";
  return out;
}

bool Usage::IsValid() const {
  // Check sampler state.
  if (is_comparison_sampler_ && !IsSampler()) {
    return false;
  }

  // Check texture state.
  if ((NeedsStorage() || needs_sampled_ || needs_multisampled_) &&
      !IsTexture()) {
    return false;
  }
  if (IsTexture()) {
    // Multisampled implies sampled.
    if (needs_multisampled_) {
      if (!needs_sampled_) {
        return false;
      }
    }

    // Sampled can't be storage.
    if (needs_sampled_) {
      if (NeedsStorage()) {
        return false;
      }
    }

    // Storage can't be sampled.
    if (NeedsStorage()) {
      if (needs_sampled_) {
        return false;
      }
    }

    // Can't be both read and write.  This is a restriction in WebGPU.
    if (needs_storage_read_ && needs_storage_write_) {
      return false;
    }
  }
  return true;
}

bool Usage::IsComplete() const {
  if (!IsValid()) {
    return false;
  }
  if (IsSampler()) {
    return true;
  }
  if (IsTexture()) {
    needs_sampled_ || NeedsStorage();
  }
  return false;
}

}  // namespace spirv
}  // namespace reader
}  // namespace tint
