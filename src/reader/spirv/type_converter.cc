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

#include "src/reader/spirv/type_converter.h"
#include "src/type_manager.h"

namespace tint {
namespace reader {
namespace spirv {

TypeConverter::TypeConverter(const FailStream& fs) : fail_stream_(fs) {}

TypeConverter::~TypeConverter() = default;

ast::type::Type* TypeConverter::Convert(uint32_t type_id) {
  Fail() << "unknown SPIR-V type id: " << type_id;
  return nullptr;
}

}  // namespace spirv
}  // namespace reader
}  // namespace tint
