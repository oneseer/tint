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

#ifndef SRC_TRANSFORM_RENAMER_H_
#define SRC_TRANSFORM_RENAMER_H_

#include "src/transform/transform.h"

namespace tint {
namespace transform {

/// Renamer is a Transform that renames all the symbols in a program.
class Renamer : public Transform {
 public:
  /// Data holds information about shader usage and constant buffer offsets.
  struct Data : public Castable<Data, transform::Data> {
    /// Constructor
    Data();

    /// Copy constructor
    Data(const Data&);

    /// Destructor
    ~Data() override;

    std::unordered_map<std::string, std::string> const remappings;
  };

  /// Method is an enumerator of renaming methods that can be used
  enum class Method {
    /// Every symbol will be replaced with an identifier containing a
    /// monotonically incrementing integer.
    kMonotonic,
  };

  /// Configuration options for the transform
  struct Config {
    /// The method used for renaming symbols
    Method method;
  };

  /// Constructor
  /// @param config the configuration for the transform
  Renamer(const Config& config);
  /// Destructor
  ~Renamer() override;

  /// Runs the transform on `program`, returning the transformation result.
  /// @param program the source program to transform
  /// @returns the transformation result
  Output Run(const Program* program) override;

 private:
  Config const cfg_;
};

}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_RENAMER_H_
