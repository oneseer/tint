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

#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>

#include "fuzzers/tint_common_fuzzer.h"
#include "fuzzers/tint_spirv_tools_fuzzer/cli.h"
#include "fuzzers/tint_spirv_tools_fuzzer/context.h"
#include "fuzzers/tint_spirv_tools_fuzzer/spirv_fuzz_mutator.h"
#include "fuzzers/tint_spirv_tools_fuzzer/spirv_opt_mutator.h"
#include "fuzzers/tint_spirv_tools_fuzzer/spirv_reduce_mutator.h"
#include "fuzzers/tint_spirv_tools_fuzzer/util.h"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {
namespace {

extern "C" int LLVMFuzzerInitialize(int* argc, char*** argv) {
  Context::Get()->Initialize(ParseCliParams(*argc, *argv));
  return 0;
}

std::unique_ptr<Mutator> CreateMutator(const std::vector<uint32_t>& binary,
                                       unsigned seed) {
  auto context = Context::Get();
  auto mutator_type = context->GetMutatorType();
  if (mutator_type == MutatorType::kAll) {
    std::vector<MutatorType> types = {MutatorType::kFuzz, MutatorType::kReduce,
                                      MutatorType::kOpt};
    std::mt19937 rng(seed);
    mutator_type =
        types[std::uniform_int_distribution<size_t>(0, types.size() - 1)(rng)];
  }

  switch (mutator_type) {
    case MutatorType::kFuzz:
      return std::make_unique<SpirvFuzzMutator>(
          context->GetTargetEnv(), binary, seed, context->GetDonors(),
          context->IsEnableAllPasses(), context->GetRepeatedPassStrategy(),
          context->IsValidateAfterEachPass(),
          context->GetTransformationBatchSize());
    case MutatorType::kReduce:
      return std::make_unique<SpirvReduceMutator>(
          context->GetTargetEnv(), binary, seed,
          context->GetReductionsBatchSize(), context->IsEnableAllReductions(),
          context->IsValidateAfterEachReduction());
    case MutatorType::kOpt:
      return std::make_unique<SpirvOptMutator>(
          context->GetTargetEnv(), seed, binary,
          context->IsValidateAfterEachOpt(), context->IsEnableAllOpts());
    default:
      assert(false && "All mutator types must be handled above");
      return nullptr;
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
    util::LogMutatorError(*mutator);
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
    util::LogSpvError(spv_to_wgsl.GetErrors(), data, size);
    return 0;
  }

  const auto* writer =
      static_cast<const writer::wgsl::Generator*>(spv_to_wgsl.GetWriter());

  assert(writer && writer->error().empty() && "Unreachable");

  auto wgsl = writer->result();
  CommonFuzzer fuzzer(InputFormat::kWGSL, OutputFormat::kWGSL);
  fuzzer.EnableInspector();
  if (fuzzer.Run(reinterpret_cast<const uint8_t*>(wgsl.data()), wgsl.size())) {
    util::LogWgslError(fuzzer.GetErrors(), data, size, wgsl);
    return 0;
  }

  std::clog << "success" << std::endl;
  return 0;
}

}  // namespace
}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint
