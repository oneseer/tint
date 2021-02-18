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
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include "fuzzers/tint_common_fuzzer.h"
#include "fuzzers/tint_spirv_tools_fuzzer/context.h"
#include "fuzzers/tint_spirv_tools_fuzzer/spirv_fuzz_mutator.h"
#include "fuzzers/tint_spirv_tools_fuzzer/spirv_reduce_mutator.h"
#include "source/opt/build_module.h"

namespace tint {
namespace fuzzers {
namespace {

const auto kDefaultTargetEnv = SPV_ENV_VULKAN_1_1;

bool ParseCliParam(const char* param,
                   const char* expected_name,
                   std::string* out) {
  auto name_size = strlen(expected_name);
  auto param_size = strlen(param);
  if (strncmp(param, expected_name, name_size) == 0 && param_size > name_size &&
      param[name_size] == '=') {
    out->assign(param + name_size + 1, param + param_size);
    return true;
  }
  return false;
}

extern "C" int LLVMFuzzerInitialize(int* argc, char*** argv) {
  std::string donors_file_arg;
  std::string fuzzer_cache_size_arg;
  std::string transformation_batch_size_arg;
  std::string reductions_batch_size_arg;
  std::string repeated_pass_strategy_arg;
  std::string enable_all_passes_arg;
  std::string enable_all_reductions_arg;
  std::string validate_all_passes_arg;
  std::string validate_all_reductions_arg;

  struct Params {
    const char* name;
    std::string* value;
  };

  Params params[] = {
      {"--donors", &donors_file_arg},
      {"--fuzzer_cache_size", &fuzzer_cache_size_arg},
      {"--transformation_batch_size", &transformation_batch_size_arg},
      {"--reductions_batch_size", &reductions_batch_size_arg},
      {"--repeated_pass_strategy", &repeated_pass_strategy_arg},
      {"--enable_all_passes", &enable_all_passes_arg},
      {"--enable_all_reductions_arg", &enable_all_reductions_arg},
      {"--validate_all_passes", &validate_all_passes_arg},
      {"--validate_all_reductions", &validate_all_reductions_arg}};

  for (int i = *argc - 1; i >= 1; --i) {
    for (auto& param : params) {
      if (ParseCliParam((*argv)[i], param.name, param.value)) {
        std::swap((*argv)[i], (*argv)[--*argc]);
        break;
      }
    }
  }

  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> donors;
  if (!donors_file_arg.empty()) {
    std::ifstream fin(donors_file_arg);
    if (!fin) {
      std::cout << "Can't open donors file" << std::endl;
      exit(0);
    }

    for (std::string file_name; fin >> file_name;) {
      donors.emplace_back([file_name] {
        std::ifstream file(file_name, std::ios::binary | std::ios::ate);
        auto size = file.tellg();
        file.seekg(0);
        std::vector<char> binary(static_cast<size_t>(size));
        file.read(binary.data(), size);
        const auto* data = reinterpret_cast<uint32_t*>(binary.data());
        auto binary_size = binary.size() / sizeof(uint32_t);
        return spvtools::BuildModule(
            kDefaultTargetEnv,
            spvtools::fuzz::fuzzerutil::kSilentMessageConsumer, data,
            binary_size);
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
      std::cout << "Invalid repeated pass strategy" << std::endl;
      exit(0);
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

  uint32_t reductions_batch_size = 3;
  if (!reductions_batch_size_arg.empty()) {
    reductions_batch_size =
        static_cast<uint32_t>(std::stoul(reductions_batch_size_arg));
  }

  bool enable_all_passes = false;
  if (!enable_all_passes_arg.empty()) {
    if (enable_all_passes_arg != "true" && enable_all_passes_arg != "false") {
      std::cout << "Invalid value for enable_all_passes" << std::endl;
      exit(0);
    }
    enable_all_passes = enable_all_passes_arg == "true";
  }

  bool enable_all_reductions = false;
  if (!enable_all_reductions_arg.empty()) {
    if (enable_all_reductions_arg != "true" &&
        enable_all_reductions_arg != "false") {
      std::cout << "Invalid value for enable_all_reductions" << std::endl;
      exit(0);
    }
    enable_all_reductions = enable_all_reductions_arg == "true";
  }

  bool validate_all_passes = true;
  if (!validate_all_passes_arg.empty()) {
    if (validate_all_passes_arg != "true" &&
        validate_all_passes_arg != "false") {
      std::cout << "Invalid value for validate_all_passes" << std::endl;
      exit(0);
    }
    validate_all_passes = validate_all_passes_arg == "true";
  }

  bool validate_all_reductions = true;
  if (!validate_all_reductions_arg.empty()) {
    if (validate_all_reductions_arg != "true" &&
        validate_all_reductions_arg != "false") {
      std::cout << "Invalid value for validate_all_reductions" << std::endl;
      exit(0);
    }
    validate_all_reductions = validate_all_reductions_arg == "true";
  }

  Context::Get()->Initialize(
      fuzzer_cache_size, transformation_batch_size, reductions_batch_size,
      std::move(donors), repeated_pass_strategy, enable_all_passes,
      enable_all_reductions, validate_all_passes, validate_all_reductions);
  return 0;
}

std::unique_ptr<Mutator> CreateMutator(const std::vector<uint32_t>& binary,
                                       unsigned seed) {
  std::mt19937 rng(seed);
  auto context = Context::Get();
  if (std::uniform_int_distribution<>(0, 1)(rng)) {
    return std::make_unique<SpirvFuzzMutator>(
        kDefaultTargetEnv, binary, seed, context->GetDonors(),
        context->IsEnableAllPasses(), context->GetRepeatedPassStrategy(),
        context->IsValidateAfterEachPass(),
        context->GetTransformationBatchSize());
  } else {
    return std::make_unique<SpirvReduceMutator>(
        kDefaultTargetEnv, binary, seed, context->GetReductionsBatchSize(),
        context->IsEnableAllReductions(),
        context->IsValidateAfterEachReduction());
  }
}

extern "C" size_t LLVMFuzzerCustomMutator(uint8_t* data,
                                          size_t size,
                                          size_t max_size,
                                          unsigned seed) {
  const auto num_words = size / sizeof(uint32_t);
  const auto* words = reinterpret_cast<const uint32_t*>(data);
  std::vector<uint32_t> binary(words, words + num_words);

  auto* mutator_cache = Context::Get()->GetMutatorCache();

  if (!mutator_cache->Get(binary)) {
    mutator_cache->Put(binary, CreateMutator(binary, seed));
  }

  auto* mutator = mutator_cache->Get(binary);
  assert(mutator && "Mutator must be present in the cache");

  std::clog << "mutator start" << std::endl;
  auto result = mutator->Mutate();
  std::clog << "mutator end" << std::endl;

  if (result.GetStatus() == Mutator::Status::kInvalid) {
    std::clog << "Mutator returned bad result" << std::endl;
    Context::Get()->LogMutatorError(*mutator);
    mutator_cache->Remove(binary);
    return 0;
  }

  if (!result.IsChanged()) {
    mutator_cache->Remove(binary);
    return 0;
  }

  auto mutated = mutator->GetBinary();
  auto mutated_bytes_size = mutated.size() * sizeof(uint32_t);
  if (mutated_bytes_size > max_size) {
    std::clog << "Fuzzed result is too big: " << mutated_bytes_size
              << std::endl;
    mutator_cache->Remove(binary);
    return 0;
  }

  if (result.GetStatus() == Mutator::Status::kComplete) {
    // We want to make sure we can access the fuzzer the next time we mutate
    // |fuzzed|.
    mutator_cache->Put(mutated, mutator_cache->Remove(binary));
  } else {
    // Either the module is too big or the transformation limit reached, or
    // the fuzzer is stuck. Either way, we don't want to keep it around.
    mutator_cache->Remove(binary);
  }

  const auto* mutated_bytes = reinterpret_cast<const uint8_t*>(mutated.data());
  std::move(mutated_bytes, mutated_bytes + mutated_bytes_size, data);
  return mutated_bytes_size;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  std::clog << "testing" << std::endl;
  if (size == 0) {
    return 0;
  }

  CommonFuzzer spv_to_wgsl(InputFormat::kSpv, OutputFormat::kWGSL);
  spv_to_wgsl.EnableInspector();
  if (spv_to_wgsl.Run(data, size)) {
    Context::Get()->LogSpvError(spv_to_wgsl.GetErrors(), data, size);
    return 0;
  }

  const auto* writer =
      static_cast<const writer::wgsl::Generator*>(spv_to_wgsl.GetWriter());

  assert(writer && writer->error().empty() && "Unreachable");

  auto wgsl = writer->result();
  CommonFuzzer fuzzer(InputFormat::kWGSL, OutputFormat::kWGSL);
  fuzzer.EnableInspector();
  if (fuzzer.Run(reinterpret_cast<const uint8_t*>(wgsl.data()), wgsl.size())) {
    Context::Get()->LogWgslError(fuzzer.GetErrors(), data, size, wgsl);
    return 0;
  }

  std::clog << "success" << std::endl;
  return 0;
}

}  // namespace
}  // namespace fuzzers
}  // namespace tint
