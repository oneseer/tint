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

#include "fuzzers/tint_spirv_tools_fuzzer/context.h"

#include <fstream>

namespace tint {
namespace fuzzers {

Context::Context()
    : mutator_count_(0),
      spv_count_(0),
      wgsl_count_(0),
      mutator_cache_(nullptr),
      cli_params_() {}

void Context::LogError(uint32_t index,
                       const std::string& type,
                       const std::string& message,
                       const std::string& path,
                       const uint8_t* data,
                       size_t size,
                       const std::string* wgsl) {
  std::cout << index << " | " << type << ": " << message << std::endl;

  auto prefix = path + std::to_string(index);
  std::ofstream(prefix + ".log") << message << std::endl;

  std::ofstream spv(prefix + ".spv", std::ios::binary);
  spv.write(reinterpret_cast<const char*>(data),
            static_cast<std::streamsize>(size));

  if (wgsl) {
    std::ofstream(prefix + ".wgsl") << *wgsl << std::endl;
  }
}

void Context::LogMutatorError(const Mutator& mutator) {
  mutator.LogErrors(kMutatorErrorDir, mutator_count_++);
}

void Context::LogWgslError(const std::string& message,
                           const uint8_t* data,
                           size_t size,
                           const std::string& wgsl) {
  LogError(wgsl_count_++, kWgslErrorType, message, kWgslErrorDir, data, size,
           &wgsl);
}

void Context::LogSpvError(const std::string& message,
                          const uint8_t* data,
                          size_t size) {
  LogError(spv_count_++, kSpvErrorType, message, kSpvErrorDir, data, size,
           nullptr);
}

Context* Context::Get() {
  static auto* context = new Context;
  return context;
}

void Context::Initialize(CliParams cli_params) {
  mutator_cache_ =
      std::make_unique<MutatorCache>(cli_params.mutator_cache_size);
  cli_params_ = std::move(cli_params);
}

}  // namespace fuzzers
}  // namespace tint
