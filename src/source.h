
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

#ifndef SRC_SOURCE_H_
#define SRC_SOURCE_H_

#include <stddef.h>

#include <string>
#include <vector>

namespace tint {

/// Source describes a source file character range.
class Source {
 public:
  /// File describes a source file, including path and content.
  class File {
   public:
    File(const std::string file_content, const std::string file_path = "")
        : content(file_content), path(file_path), lines(split_lines(content)) {}

    const std::string content;
    const std::string path;
    const std::vector<std::string> lines;  // content split by lines

   private:
    static std::vector<std::string> split_lines(const std::string& str);
  };

  /// Location holds a 1-based line and column index.
  class Location {
   public:
    size_t line = 0;
    size_t column = 0;
  };

  /// Range holds a Location interval.
  class Range {
   public:
    inline Range() = default;
    inline Range(const Location loc) : begin(loc), end(loc) {}

    Location begin;
    Location end;
  };

  inline Source() = default;
  inline Source(const Range& rng, File const* f = nullptr)
      : range(rng), file(f) {}

  Range range;
  File const* file = nullptr;
};

}  // namespace tint

#endif  // SRC_SOURCE_H_
