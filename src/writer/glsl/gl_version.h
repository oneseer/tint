// Copyright 2022 The Tint Authors.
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

#ifndef SRC_WRITER_GLSL_GL_VERSION_H_
#define SRC_WRITER_GLSL_GL_VERSION_H_

namespace tint::writer::glsl {

/// A structure representing the version of GL to be generated.
struct GLVersion {
  /// Is this version desktop GLSL, or GLSL ES?
  enum class Standard {
    Desktop,
    ES,
  };
  /// Constructor
  /// @param standard_ Desktop or ES
  /// @param major_ the major version
  /// @param minor_ the minor version
  GLVersion(Standard standard_, uint32_t major_, uint32_t minor_)
      : standard(standard_), major(major_), minor(minor_) {}

  /// @returns true if this version is GLSL ES
  bool IsES() const { return standard == Standard::ES; }

  /// @returns true if this version is Desktop GLSL
  bool IsDesktop() const { return standard == Standard::Desktop; }

  /// Desktop or ES
  Standard standard;

  /// Major GLSL version
  uint32_t major;

  /// Minor GLSL version
  uint32_t minor;
};

}  // namespace tint::writer::glsl

#endif  // SRC_WRITER_GLSL_GL_VERSION_H_
