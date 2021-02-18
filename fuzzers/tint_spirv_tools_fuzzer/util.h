// Copyright 2021 Vasyl Teliman.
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

#ifndef TINT_SPIRV_TOOLS_FUZZER_UTIL_H_
#define TINT_SPIRV_TOOLS_FUZZER_UTIL_H_

#include <sstream>
#include <vector>

#include "fuzzers/tint_spirv_tools_fuzzer/mutator.h"

#include "spirv-tools/libspirv.hpp"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {
namespace util {

/// Returns a message consumer that prints all messages into the `buffer`.
/// The `buffer` must remain in scope as long as the message consumer is.
spvtools::MessageConsumer GetBufferMessageConsumer(std::stringstream* buffer);

void LogSpvError(const std::string& message, const uint8_t* data, size_t size);

void LogWgslError(const std::string& message,
                  const uint8_t* data,
                  size_t size,
                  const std::string& wgsl);

void LogMutatorError(const Mutator& mutator);

/// Reads SPIR-V binary from `path` into `out`. Returns `true` if successful and
/// `false` otherwise (in this case, `out` is unchanged).
bool ReadBinary(const std::string& path, std::vector<uint32_t>* out);

/// Writes `binary` into `path`. Returns `true` if successful and `false`
/// otherwise.
bool WriteBinary(const std::string& path, const std::vector<uint32_t>& binary);

bool WriteBinary(const std::string& path, const uint8_t* data, size_t size);

}  // namespace util
}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // TINT_SPIRV_TOOLS_FUZZER_UTIL_H_
