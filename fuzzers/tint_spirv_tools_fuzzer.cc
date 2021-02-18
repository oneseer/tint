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

#include <cstdint>
#include <fstream>
#include <iostream>
#include <list>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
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

struct FuzzerAndErrors {
  std::unique_ptr<std::stringstream> errors;
  std::unique_ptr<spvtools::fuzz::Fuzzer> fuzzer;
  std::unique_ptr<spvtools::ValidatorOptions> validator_options;
};

class FuzzerCache {
 public:
  using Key = std::vector<uint32_t>;
  using Value = FuzzerAndErrors;

  explicit FuzzerCache(size_t max_size)
      : map_(), entries_(), max_size_(max_size) {}

  Value* Get(const Key& key) {
    auto it = map_.find(key);
    if (it == map_.end()) {
      return nullptr;
    }
    UpdateUsage(it);
    return &entries_.front().second;
  }

  void Put(const Key& key, Value value) {
    auto it = map_.find(key);
    if (it != map_.end()) {
      it->second->second = std::move(value);
      UpdateUsage(it);
    } else {
      if (map_.size() == max_size_) {
        Remove(*entries_.back().first);
      }

      entries_.emplace_front(nullptr, std::move(value));
      auto pair = map_.emplace(key, entries_.begin());
      assert(pair.second && "The key must be unique");
      entries_.front().first = &pair.first->first;
    }
  }

  void Remove(const Key& key) {
    auto it = map_.find(key);
    if (it != map_.end()) {
      entries_.erase(it->second);
      map_.erase(it);
    }
  }

 private:
  struct KeyHash {
    size_t operator()(const Key& key) const {
      return std::hash<std::u32string>()({key.begin(), key.end()});
    }
  };

  using Entry = std::pair<const Key*, Value>;
  using Map = std::unordered_map<Key, std::list<Entry>::iterator, KeyHash>;

  void UpdateUsage(Map::iterator it) {
    auto entry = std::move(*it->second);
    entries_.erase(it->second);
    entries_.push_front(std::move(entry));
    it->second = entries_.begin();
  }

  Map map_;
  std::list<Entry> entries_;
  const size_t max_size_;
};

class Context {
 public:
  uint32_t GetNextFuzzerIndex() { return fuzzer_count_++; }

  uint32_t GetNextSpvIndex() { return spv_count_++; }

  uint32_t GetNextWgslIndex() { return wgsl_count_++; }

  FuzzerCache* GetFuzzerCache() { return fuzzer_cache_.get(); }

  uint32_t GetTransformationBatchSize() const {
    return transformation_batch_size_;
  }

  const std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier>& GetDonors()
      const {
    return donors_;
  }

  spvtools::fuzz::RepeatedPassStrategy GetRepeatedPassStrategy() const {
    return repeated_pass_strategy_;
  }

  bool IsEnableAllPasses() const { return enable_all_passes_; }

  bool IsValidateAfterEachPass() const { return validate_after_each_pass_; }

  void Initialize(
      size_t fuzzer_cache_size,
      uint32_t transformation_batch_size,
      std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors,
      spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy,
      bool enable_all_passes,
      bool validate_after_each_pass) {
    fuzzer_cache_ = std::make_unique<FuzzerCache>(fuzzer_cache_size);
    transformation_batch_size_ = transformation_batch_size;
    donors_ = std::move(donors);
    repeated_pass_strategy_ = repeated_pass_strategy;
    enable_all_passes_ = enable_all_passes;
    validate_after_each_pass_ = validate_after_each_pass;
  }

  static Context* Get() {
    static auto* context = new Context;
    return context;
  }

 private:
  Context()
      : fuzzer_count_(0),
        spv_count_(0),
        wgsl_count_(0),
        fuzzer_cache_(nullptr),
        transformation_batch_size_(),
        repeated_pass_strategy_(spvtools::fuzz::RepeatedPassStrategy::kSimple),
        enable_all_passes_(false),
        validate_after_each_pass_(true) {}

  // These fields are used during the logging to count the number of bugs found
  // in the components of the fuzzer.

  // Equal to the number of bugs found in the spirv-fuzz.
  uint32_t fuzzer_count_;

  // Equal to the number of bugs found during the SPV-WGSL conversion.
  uint32_t spv_count_;

  // Equal to the number of bugs found during the WGSL-WGSL conversion.
  uint32_t wgsl_count_;

  // Caches fuzzers to enable incremental fuzzing.
  std::unique_ptr<FuzzerCache> fuzzer_cache_;

  // Number of transformations to apply in a single call to Fuzzer::Run.
  uint32_t transformation_batch_size_;

  // Donor shaders used during fuzzing.
  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors_;

  // Recommendation strategy used during fuzzing.
  spvtools::fuzz::RepeatedPassStrategy repeated_pass_strategy_;

  // If true - don't try to apply fuzzer passes at random.
  bool enable_all_passes_;

  // Whether the IR context should be validated after each fuzzer pass.
  bool validate_after_each_pass_;
};

class ErrorContext {
 public:
  ErrorContext() = delete;

  static ErrorContext Fuzzer(
      Context* context,
      std::string message,
      const std::vector<uint32_t>& binary,
      const spvtools::fuzz::protobufs::TransformationSequence& transformations)
      NODISCARD {
    const auto* data = reinterpret_cast<const uint8_t*>(binary.data());
    auto size = binary.size() * sizeof(uint32_t);
    return ErrorContext(kFuzzerErrorType, kFuzzerErrorDir, std::move(message),
                        context->GetNextFuzzerIndex(), nullptr, data, size,
                        &transformations);
  }

  static ErrorContext Spv(Context* context,
                          std::string message,
                          const uint8_t* data,
                          size_t size) NODISCARD {
    return ErrorContext(kSpvErrorType, kSpvErrorDir, std::move(message),
                        context->GetNextSpvIndex(), nullptr, data, size,
                        nullptr);
  }

  static ErrorContext Wgsl(Context* context,
                           std::string message,
                           const uint8_t* data,
                           size_t size,
                           const std::string& wgsl) NODISCARD {
    return ErrorContext(kWgslErrorType, kWgslErrorDir, std::move(message),
                        context->GetNextWgslIndex(), &wgsl, data, size,
                        nullptr);
  }

  void Dump() {
    std::cout << index_ << " | " << type_ << ": " << message_ << std::endl;

    auto prefix = path_ + std::to_string(index_);
    std::ofstream(prefix + ".log") << message_ << std::endl;

    std::ofstream spv(prefix + ".spv", std::ios::binary);
    std::copy(data_, data_ + size_, std::ostream_iterator<uint8_t>(spv));

    if (wgsl_) {
      std::ofstream(prefix + ".wgsl") << *wgsl_ << std::endl;
    }

    if (transformations_) {
      google::protobuf::util::JsonOptions options;
      options.add_whitespace = true;
      std::string data;
      google::protobuf::util::MessageToJsonString(*transformations_, &data,
                                                  options);
      std::ofstream(prefix + ".transformations.json") << data << std::endl;
    }
  }

 private:
  ErrorContext(
      std::string type,
      std::string path,
      std::string message,
      uint32_t index,
      const std::string* wgsl,
      const uint8_t* data,
      size_t size,
      const spvtools::fuzz::protobufs::TransformationSequence* transformations)
      : type_(std::move(type)),
        path_(std::move(path)),
        message_(std::move(message)),
        index_(index),
        wgsl_(wgsl),
        data_(data),
        size_(size),
        transformations_(transformations) {}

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
  const spvtools::fuzz::protobufs::TransformationSequence* transformations_;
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

std::unique_ptr<spvtools::opt::IRContext> BuildIRContext(
    const std::vector<uint32_t>& binary,
    const spvtools::ValidatorOptions& validator_options) {
  const spv_target_env kSpvTargetEnv = SPV_ENV_VULKAN_1_1;

  std::unique_ptr<spvtools::opt::IRContext> ir_context;
  assert(spvtools::fuzz::fuzzerutil::BuildIRContext(
      kSpvTargetEnv, spvtools::fuzz::fuzzerutil::kSilentMessageConsumer, binary,
      validator_options, &ir_context));

  return ir_context;
}

FuzzerAndErrors CreateFuzzer(const std::vector<uint32_t>& binary,
                             unsigned seed) {
  using namespace spvtools::fuzz;

  auto validator_options = std::make_unique<spvtools::ValidatorOptions>();
  auto ir_context = BuildIRContext(binary, *validator_options);

  auto transformation_context = std::make_unique<TransformationContext>(
      std::make_unique<FactManager>(ir_context.get()), *validator_options);

  auto fuzzer_context = std::make_unique<FuzzerContext>(
      std::make_unique<PseudoRandomGenerator>(seed),
      FuzzerContext::GetMinFreshId(ir_context.get()));

  auto errors = std::make_unique<std::stringstream>();
  auto fuzzer = std::make_unique<Fuzzer>(
      std::move(ir_context), std::move(transformation_context),
      std::move(fuzzer_context), GetBufferMessageConsumer(errors.get()),
      Context::Get()->GetDonors(), Context::Get()->IsEnableAllPasses(),
      Context::Get()->GetRepeatedPassStrategy(),
      Context::Get()->IsValidateAfterEachPass(), *validator_options);

  return {std::move(errors), std::move(fuzzer), std::move(validator_options)};
}

bool ParseCliParam(const char* param, const char* expected_name,
                   std::string* out) {
  auto name_size = strlen(expected_name);
  auto param_size = strlen(param);
  if (strncmp(param, expected_name, name_size) == 0 && param_size > name_size &&
      param[name_size] == '=') {
    const char* out_start = param + name_size + 1;
    const char* out_end = strchr(out_start, ' ');
    out->assign(out_start, out_end ? out_end : param + param_size);
    return true;
  }
  return false;
}

extern "C" int LLVMFuzzerInitialize(int* argc, char*** argv) {
  std::string donors_file_arg;
  std::string fuzzer_cache_size_arg;
  std::string transformation_batch_size_arg;
  std::string repeated_pass_strategy_arg;
  std::string enable_all_passes_arg;
  std::string validate_all_passes_arg;

  struct Params {
    const char* name;
    std::string* value;
  };

  Params params[] = {
      {"-donors", &donors_file_arg},
      {"-fuzzer_cache_size", &fuzzer_cache_size_arg},
      {"-transformation_batch_size", &transformation_batch_size_arg},
      {"-repeated_pass_strategy", &repeated_pass_strategy_arg},
      {"-enable_all_passes", &enable_all_passes_arg},
      {"-validate_all_passes", &validate_all_passes_arg}
  };

  for (int i = 0; i < *argc; ++i) {
    for (auto& param : params) {
      if (ParseCliParam((*argv)[i], param.name, param.value)) {
        break;
      }
    }
  }

  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors;
  if (!donors_file_arg.empty()) {
    std::ifstream fin(donors_file_arg);
    for (std::string file_name; fin >> file_name;) {
      donors.emplace_back([file_name] {
        std::ifstream file(file_name, std::ios::binary | std::ios::ate);
        auto size = file.tellg();
        file.seekg(0);
        std::vector<char> binary(static_cast<size_t>(size));
        file.read(binary.data(), size);
        const auto* data = reinterpret_cast<uint32_t*>(binary.data());
        auto binary_size = binary.size() / sizeof(uint32_t);
        return BuildIRContext({data, data + binary_size}, {});
      });
    }
  }

  auto repeated_pass_strategy = spvtools::fuzz::RepeatedPassStrategy::kSimple;
  if (!repeated_pass_strategy_arg.empty()) {
    if (repeated_pass_strategy_arg == "simple") {
      repeated_pass_strategy = spvtools::fuzz::RepeatedPassStrategy::kSimple;
    } else if (repeated_pass_strategy_arg == "looped") {
      repeated_pass_strategy =
          spvtools::fuzz::RepeatedPassStrategy::kLoopedWithRecommendations;
    } else if (repeated_pass_strategy_arg == "random") {
      repeated_pass_strategy =
          spvtools::fuzz::RepeatedPassStrategy::kRandomWithRecommendations;
    } else {
      assert(false && "Invalid repeated pass strategy");
    }
  }

  uint32_t fuzzer_cache_size = 20;
  if (!fuzzer_cache_size_arg.empty()) {
    fuzzer_cache_size =
        static_cast<uint32_t>(std::stoul(fuzzer_cache_size_arg));
  }

  uint32_t transformation_batch_size = 3;
  if (!transformation_batch_size_arg.empty()) {
    transformation_batch_size =
        static_cast<uint32_t>(std::stoul(transformation_batch_size_arg));
  }

  bool enable_all_passes = false;
  if (!enable_all_passes_arg.empty()) {
    assert((enable_all_passes_arg == "true" || enable_all_passes_arg == "false")
           && "Invalid value for enable_all_passes");
    enable_all_passes = enable_all_passes_arg == "true";
  }

  bool validate_all_passes = true;
  if (!validate_all_passes_arg.empty()) {
    assert((validate_all_passes_arg == "true" || validate_all_passes_arg == "false")
               && "Invalid value for enable_all_passes");
    validate_all_passes = validate_all_passes_arg == "true";
  }

  Context::Get()->Initialize(
      fuzzer_cache_size, transformation_batch_size, std::move(donors),
      repeated_pass_strategy, enable_all_passes, validate_all_passes);
  return 0;
}

extern "C" size_t LLVMFuzzerCustomMutator(uint8_t* data,
                                          size_t size,
                                          size_t max_size,
                                          unsigned seed) {
  using spvtools::fuzz::Fuzzer;

  const auto num_words = size / sizeof(uint32_t);
  const auto* words = reinterpret_cast<const uint32_t*>(data);
  std::vector<uint32_t> binary(words, words + num_words);

  auto* fuzzer_cache = Context::Get()->GetFuzzerCache();

  if (!fuzzer_cache->Get(binary)) {
    fuzzer_cache->Put(binary, CreateFuzzer(binary, seed));
  }

  auto* fuzzer_and_errors = fuzzer_cache->Get(binary);
  assert(fuzzer_and_errors && "The fuzzer must be present in the cache");

  std::clog << "fuzzer start" << std::endl;
  auto result = fuzzer_and_errors->fuzzer->Run(
      Context::Get()->GetTransformationBatchSize());
  std::clog << "fuzzer end" << std::endl;

  if (result.status == Fuzzer::Status::kFuzzerPassLedToInvalidModule) {
    std::clog << "Fuzzer returned bad result" << std::endl;
    std::vector<uint32_t> fuzzed;
    fuzzer_and_errors->fuzzer->GetIRContext()->module()->ToBinary(&fuzzed,
                                                                  true);
    ErrorContext::Fuzzer(Context::Get(), fuzzer_and_errors->errors->str(),
                         fuzzed,
                         fuzzer_and_errors->fuzzer->GetTransformationSequence())
        .Dump();
    fuzzer_cache->Remove(binary);
    return 0;
  }

  if (!result.is_changed) {
    assert(result.status != Fuzzer::Status::kComplete &&
           "kComplete always comes with is_changed");
    fuzzer_cache->Remove(binary);
    return 0;
  }

  std::vector<uint32_t> fuzzed;
  fuzzer_and_errors->fuzzer->GetIRContext()->module()->ToBinary(&fuzzed, true);

  auto fuzzed_bytes_size = fuzzed.size() * sizeof(uint32_t);
  if (fuzzed_bytes_size > max_size) {
    std::clog << "Fuzzed result is too big: " << fuzzed_bytes_size << std::endl;
    fuzzer_cache->Remove(binary);
    return 0;
  }

  if (result.status == Fuzzer::Status::kComplete) {
    // We want to make sure we can access the fuzzer the next time we mutate
    // |fuzzed|.
    auto moved_fuzzer_and_errors = std::move(*fuzzer_and_errors);
    moved_fuzzer_and_errors.errors->str("");
    fuzzer_cache->Remove(binary);
    fuzzer_cache->Put(fuzzed, std::move(moved_fuzzer_and_errors));
  } else {
    // Either the module is too big or the transformation limit reached, or
    // the fuzzer is stuck. Either way, we don't want to keep it around.
    fuzzer_cache->Remove(binary);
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
