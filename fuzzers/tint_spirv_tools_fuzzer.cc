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

#include <atomic>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <memory>
#include <vector>

#ifdef __clang__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wzero-as-null-pointer-constant"
#pragma clang diagnostic ignored "-Wreserved-id-macro"
#pragma clang diagnostic ignored "-Wsign-conversion"
#pragma clang diagnostic ignored "-Wextra-semi-stmt"
#pragma clang diagnostic ignored "-Winconsistent-missing-destructor-override"
#pragma clang diagnostic ignored "-Wnewline-eof"
#pragma clang diagnostic ignored "-Wold-style-cast"
#pragma clang diagnostic ignored "-Wweak-vtables"
#pragma clang diagnostic ignored "-Wsuggest-destructor-override"
#endif

#include "source/fuzz/fuzzer.h"
#include "source/fuzz/protobufs/spirvfuzz_protobufs.h"
#include "source/fuzz/pseudo_random_generator.h"

#ifdef __clang__
#pragma clang diagnostic pop
#endif

#ifdef __clang__
#define NODISCARD __attribute__((warn_unused_result))
#else
#define NODISCARD
#endif

#include "fuzzers/tint_common_fuzzer.h"

namespace tint {
namespace fuzzers {
namespace {

constexpr spv_target_env kSpvTargetEnv = SPV_ENV_VULKAN_1_1;

class Context {
 public:
  uint32_t GetNextFuzzerIndex() { return fuzzer_count_++; }

  uint32_t GetNextSpvIndex() { return spv_count_++; }

  uint32_t GetNextWgslIndex() { return wgsl_count_++; }

  static Context* Get() {
    static auto* context = new Context;
    return context;
  }

 private:
  Context() : fuzzer_count_(0), spv_count_(0), wgsl_count_(0) {}

  // These fields are used during the logging to count the number of bugs found
  // in the components of the fuzzer.

  // Equal to the number of bugs found in the spirv-fuzz.
  std::atomic_uint32_t fuzzer_count_;

  // Equal to the number of bugs found during the SPV-WGSL conversion.
  std::atomic_uint32_t spv_count_;

  // Equal to the number of bugs found during the WGSL-WGSL conversion.
  std::atomic_uint32_t wgsl_count_;
};

class ErrorContext {
 public:
  ErrorContext() = delete;

  static ErrorContext Fuzzer(Context* context, std::string message,
                             const uint8_t* data, size_t size) NODISCARD {
    return {kFuzzerErrorType, kFuzzerErrorDir, std::move(message),
            context->GetNextFuzzerIndex(), nullptr, data, size};
  }

  static ErrorContext Spv(Context* context, std::string message,
                          const uint8_t* data, size_t size) NODISCARD {
    return {kSpvErrorType, kSpvErrorDir, std::move(message),
            context->GetNextSpvIndex(), nullptr, data, size};
  }

  static ErrorContext Wgsl(
      Context* context, std::string message, const uint8_t* data, size_t size,
      const std::string& wgsl) NODISCARD {
    return {kWgslErrorType, kWgslErrorDir, std::move(message),
            context->GetNextWgslIndex(), &wgsl, data, size};
  }

  void Dump() {
    std::cout << type_ << ": " << message_ << " | " << index_ << std::endl;

    auto prefix = path_ + std::to_string(index_);
    std::ofstream(prefix + ".log") << message_ << std::endl;

    std::ofstream spv(prefix + ".spv", std::ios::binary);
    std::copy(data_, data_ + size_, std::ostream_iterator<uint8_t>(spv));

    if (wgsl_) {
      std::ofstream(prefix + ".wgsl") << *wgsl_ << std::endl;
    }
  }

 private:
  ErrorContext(std::string type, std::string path, std::string message,
               uint32_t index, const std::string* wgsl, const uint8_t* data,
               size_t size)
      : type_(std::move(type)),
        path_(std::move(path)),
        message_(std::move(message)),
        index_(index),
        wgsl_(wgsl),
        data_(data),
        size_(size) {}

  static constexpr const char* kFuzzerErrorDir = "errors/fuzzer/";
  static constexpr const char* kFuzzerErrorType = "Fuzzer";

  static constexpr const char* kSpvErrorDir = "errors/spv/";
  static constexpr const char* kSpvErrorType = "SPV -> WGSL";

  static constexpr const char* kWgslErrorDir = "errors/wgsl/";
  static constexpr const char* kWgslErrorType = "WGSL -> WGSL";

  std::string type_;
  std::string path_;
  std::string message_;
  uint32_t index_;
  const std::string* wgsl_;
  const uint8_t* data_;
  size_t size_;
};

spvtools::MessageConsumer GetBufferMessageConsumer(std::stringstream* ss) {
  return [ss](spv_message_level_t level, const char*,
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
    *ss << status << " " << position.line << ":" << position.column << ":"
        << position.index << ": " << message << std::endl;
  };
}

extern "C" size_t LLVMFuzzerCustomMutator(uint8_t* data, size_t size,
                                          size_t max_size, unsigned seed) {
  using namespace spvtools::fuzz;
  using namespace spvtools;

  const auto num_words = size / sizeof(uint32_t);
  const auto* words = reinterpret_cast<const uint32_t*>(data);
  std::vector<uint32_t> binary(words, words + num_words);

  spvtools::ValidatorOptions validator_options;
  std::clog << "fuzzer start" << std::endl;
  std::stringstream last_error;
  auto result = Fuzzer(kSpvTargetEnv, GetBufferMessageConsumer(&last_error),
                       binary, protobufs::FactSequence(), {},
                       std::make_unique<PseudoRandomGenerator>(seed), false,
                       Fuzzer::RepeatedPassStrategy::kLoopedWithRecommendations,
                       true, validator_options)
                    .Run();
  std::clog << "fuzzer end" << std::endl;

  if (result.status != Fuzzer::FuzzerResultStatus::kComplete) {
    std::clog << "Fuzzer returned bad result" << std::endl;
    ErrorContext::Fuzzer(Context::Get(), last_error.str(), data, size).Dump();
    return 0;
  }

  const auto& fuzzed = result.transformed_binary;
  auto fuzzed_bytes_size = fuzzed.size() * sizeof(uint32_t);
  if (fuzzed_bytes_size > max_size) {
    std::clog << "Fuzzed result is too big: " << fuzzed_bytes_size << std::endl;
    return 0;
  }

  const auto* fuzzed_bytes = reinterpret_cast<const uint8_t*>(fuzzed.data());
  std::move(fuzzed_bytes, fuzzed_bytes + fuzzed_bytes_size, data);
  return fuzzed_bytes_size;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  std::clog << "testing" << std::endl;
  if (size == 0) {
    return 0;
  }

  CommonFuzzer spv_to_wgsl(InputFormat::kSpv, OutputFormat::kWGSL);
  spv_to_wgsl.EnableInspector();
  if (spv_to_wgsl.Run(data, size)) {
    ErrorContext::Spv(Context::Get(), spv_to_wgsl.GetErrors(), data, size)
        .Dump();
    return 0;
  }

  const auto* writer =
      static_cast<const writer::wgsl::Generator*>(spv_to_wgsl.GetWriter());

  assert(writer && writer->error().empty() && "Unreachable");

  auto wgsl = writer->result();
  CommonFuzzer fuzzer(InputFormat::kWGSL, OutputFormat::kWGSL);
  fuzzer.EnableInspector();
  if (fuzzer.Run(reinterpret_cast<const uint8_t*>(wgsl.data()), wgsl.size())) {
    ErrorContext::Wgsl(Context::Get(), fuzzer.GetErrors(), data, size, wgsl)
        .Dump();
  }

  std::clog << "success" << std::endl;
  return 0;
}

}  // namespace
}  // namespace fuzzers
}  // namespace tint
