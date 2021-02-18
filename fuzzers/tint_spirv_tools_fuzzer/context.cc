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
      transformation_batch_size_(),
      donors_(),
      repeated_pass_strategy_(spvtools::fuzz::RepeatedPassStrategy::kSimple),
      enable_all_passes_(false),
      validate_after_each_pass_(true) {}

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

void Context::Initialize(
    size_t fuzzer_cache_size,
    uint32_t transformation_batch_size,
    uint32_t reductions_batch_size,
    std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors,
    spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy,
    bool enable_all_passes,
    bool enable_all_reductions,
    bool validate_after_each_pass,
    bool validate_after_each_reduction) {
  mutator_cache_ = std::make_unique<MutatorCache>(fuzzer_cache_size);
  transformation_batch_size_ = transformation_batch_size;
  reductions_batch_size_ = reductions_batch_size;
  donors_ = std::move(donors);
  repeated_pass_strategy_ = repeated_pass_strategy;
  enable_all_passes_ = enable_all_passes;
  enable_all_reductions_ = enable_all_reductions;
  validate_after_each_pass_ = validate_after_each_pass;
  validate_after_each_reduction_ = validate_after_each_reduction;
}

}  // namespace fuzzers
}  // namespace tint
