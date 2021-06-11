// Copyright 2021 The Tint Authors.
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

#ifndef SRC_TRANSFORM_MSL_H_
#define SRC_TRANSFORM_MSL_H_

#include "src/transform/transform.h"

namespace tint {
namespace transform {

/// Msl is a transform used to sanitize a Program for use with the Msl writer.
/// Passing a non-sanitized Program to the Msl writer will result in undefined
/// behavior.
class Msl : public Transform {
 public:
  /// Configuration options for the Msl sanitizer transform.
  struct Config : public Castable<Data, transform::Data> {
    /// Constructor
    /// @param array_length_ubo_idx the index to use for the array length UBO
    explicit Config(uint32_t array_length_ubo_idx);

    /// Copy constructor
    Config(const Config&);

    /// Destructor
    ~Config() override;

    /// The index to use when generating a UBO to hold storage buffer lengths.
    uint32_t array_length_ubo_index;
  };

  /// Information produced by the sanitizer that users may need to act on.
  struct Result : public Castable<Result, transform::Data> {
    /// Constructor
    /// @param needs_ssbo_lengths True if the module uses arrayLength() builtins
    explicit Result(bool needs_ssbo_lengths);

    /// Copy constructor
    Result(const Result&);

    /// Destructor
    ~Result() override;

    /// True if the module uses arrayLength() builtins.
    bool const needs_storage_buffer_lengths;
  };

  /// Constructor
  Msl();
  ~Msl() override;

  /// Runs the transform on `program`, returning the transformation result.
  /// @param program the source program to transform
  /// @param data optional extra transform-specific input data
  /// @returns the transformation result
  Output Run(const Program* program, const DataMap& data = {}) override;

 private:
  /// Pushes module-scope variables with certain storage classes into the entry
  /// point function, and passes them as function parameters to any functions
  /// that need them.
  void HandleModuleScopeVariables(CloneContext& ctx) const;
};

}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_MSL_H_
