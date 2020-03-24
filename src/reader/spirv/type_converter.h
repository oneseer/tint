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

#ifndef SRC_READER_SPIRV_TYPE_CONVERTER_H_
#define SRC_READER_SPIRV_TYPE_CONVERTER_H_

#include <cstdint>
#include <unordered_map>

#include "src/ast/type/type.h"
#include "src/reader/spirv/fail_stream.h"

namespace tint {
namespace reader {
namespace spirv {

/// A converter from SPIR-V type IDs to Tint types.
class TypeConverter {
 public:
  /// Creates a new type converter.
  /// TODO(dneto): Pass a representation of the module.
  /// @param fail_stream the error reporting stream.
  explicit TypeConverter(const FailStream& fail_stream);
  /// Destructor
  ~TypeConverter();

  /// Converts a SPIR-V type to a Tint AST type.
  /// On failure, logs an error and returns null.
  /// @param type_id the SPIR-V ID of a type
  /// @returns a Tint AST pipeline stage
  ast::type::Type* Convert(uint32_t type_id);

 private:
  /// Registers a failure and returns a stream for log diagnostics.
  /// @returns a failure stream
  FailStream Fail() { return fail_stream_.Fail(); }

  // Maps a SPIR-V type ID to a Tint type.
  std::unordered_map<uint32_t, ast::type::Type*> id_to_type_;

  FailStream fail_stream_;
};

}  // namespace spirv
}  // namespace reader
}  // namespace tint

#endif  // SRC_READER_SPIRV_TYPE_CONVERTER_H_
