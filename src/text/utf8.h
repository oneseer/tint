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

#ifndef SRC_TEXT_TEXT_H_
#define SRC_TEXT_TEXT_H_

#include <cstdint>
#include <memory>
#include <string>

namespace tint::text {

class UTF8 {
 public:
  using String = std::string;
  using View = std::string_view;

  /// Destructor
  virtual ~UTF8();

  /// @param str the input string
  /// @param count the number of graphemes for the given string
  /// @returns true on success, false on error
  virtual bool Measure(View str, size_t& count) = 0;

  /// @param in the input string view
  /// @param out the output normalized string
  /// @returns true on success, false on error
  virtual bool Normalize(View in, String& out) = 0;

  static std::unique_ptr<UTF8> CreateICU();
};

}  // namespace tint::text

#endif  // SRC_TEXT_TEXT_H_
