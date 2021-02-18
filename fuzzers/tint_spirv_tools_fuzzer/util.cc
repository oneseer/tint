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

#include <fstream>
#include <iostream>

#include "fuzzers/tint_spirv_tools_fuzzer/util.h"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {
namespace util {
namespace {

const char* kMutatorErrorDir = "errors/mutator/";

const char* kSpvErrorDir = "errors/spv/";
const char* kSpvErrorType = "SPV -> WGSL";

const char* kWgslErrorDir = "errors/wgsl/";
const char* kWgslErrorType = "WGSL -> WGSL";

void LogError(uint32_t index,
              const std::string& type,
              const std::string& message,
              const std::string& path,
              const uint8_t* data,
              size_t size,
              const std::string* wgsl) {
  std::cout << index << " | " << type << ": " << message << std::endl;

  auto prefix = path + std::to_string(index);
  std::ofstream(prefix + ".log") << message << std::endl;

  WriteBinary(prefix + ".spv", data, size);

  if (wgsl) {
    std::ofstream(prefix + ".wgsl") << *wgsl << std::endl;
  }
}

}  // namespace

spvtools::MessageConsumer GetBufferMessageConsumer(std::stringstream* buffer) {
  return [buffer](spv_message_level_t level, const char*,
                  const spv_position_t& position, const char* message) {
    std::string status;
    switch (level) {
      case SPV_MSG_FATAL:
      case SPV_MSG_INTERNAL_ERROR:
      case SPV_MSG_ERROR:
        status = "ERROR";
        break;
      case SPV_MSG_WARNING:
      case SPV_MSG_INFO:
      case SPV_MSG_DEBUG:
        status = "INFO";
        break;
    }
    *buffer << status << " " << position.line << ":" << position.column << ":"
            << position.index << ": " << message << std::endl;
  };
}

void LogMutatorError(const Mutator& mutator) {
  static uint32_t mutator_count = 0;
  mutator.LogErrors(kMutatorErrorDir, mutator_count++);
}

void LogWgslError(const std::string& message,
                  const uint8_t* data,
                  size_t size,
                  const std::string& wgsl) {
  static uint32_t wgsl_count = 0;
  LogError(wgsl_count++, kWgslErrorType, message, kWgslErrorDir, data, size,
           &wgsl);
}

void LogSpvError(const std::string& message, const uint8_t* data, size_t size) {
  static uint32_t spv_count = 0;
  LogError(spv_count++, kSpvErrorType, message, kSpvErrorDir, data, size,
           nullptr);
}

bool ReadBinary(const std::string& path, std::vector<uint32_t>* out) {
  if (!out) {
    return false;
  }

  std::ifstream file(path, std::ios::binary | std::ios::ate);
  if (!file) {
    return false;
  }

  auto size = file.tellg();
  if (!file) {
    return false;
  }

  file.seekg(0);
  if (!file) {
    return false;
  }

  std::vector<char> binary(static_cast<size_t>(size));
  if (!file.read(binary.data(), size)) {
    return false;
  }

  const auto* data = reinterpret_cast<uint32_t*>(binary.data());
  auto binary_size = binary.size() / sizeof(uint32_t);
  out->assign(data, data + binary_size);
  return true;
}

bool WriteBinary(const std::string& path, const std::vector<uint32_t>& binary) {
  return WriteBinary(path, reinterpret_cast<const uint8_t*>(binary.data()),
                     binary.size() * sizeof(uint32_t));
}

bool WriteBinary(const std::string& path, const uint8_t* data, size_t size) {
  std::ofstream spv(path, std::ios::binary);
  return spv && spv.write(reinterpret_cast<const char*>(data),
                          static_cast<std::streamsize>(size));
}

}  // namespace util
}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint
