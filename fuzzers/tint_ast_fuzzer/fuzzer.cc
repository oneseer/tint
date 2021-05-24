// Copyright 2021 Vasyl Teliman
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

#include <cstddef>
#include <cstdint>

#include "fuzzers/tint_ast_fuzzer/mt_rng.h"
#include "fuzzers/tint_ast_fuzzer/mutator.h"
#include "fuzzers/tint_ast_fuzzer/protobufs/tint_ast_fuzzer.h"
#include "fuzzers/tint_common_fuzzer.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {
namespace {

[[noreturn]] void TintInternalCompilerErrorReporter(
    const tint::diag::List& diagnostics) {
  auto printer = tint::diag::Printer::create(stderr, true);
  tint::diag::Formatter{}.format(diagnostics, printer.get());
  __builtin_trap();
}

extern "C" size_t LLVMFuzzerCustomMutator(uint8_t* data,
                                          size_t size,
                                          size_t max_size,
                                          unsigned seed) {
  tint::SetInternalCompilerErrorReporter(TintInternalCompilerErrorReporter);

  protobufs::MutatorState mutator_state;
  TINT_ASSERT(mutator_state.ParseFromArray(data, static_cast<int>(size)));

  tint::Source::File file("test.wgsl", mutator_state.program());
  auto program = reader::wgsl::Parse(&file);
  TINT_ASSERT(program.IsValid());

  auto* mutation_sequence = mutator_state.has_mutation_sequence()
                                ? mutator_state.mutable_mutation_sequence()
                                : nullptr;

  MtRng mt_rng(seed);
  ProbabilityContext probability_context(&mt_rng);
  auto result = Mutate(std::move(program), &probability_context, false, 5,
                       mutation_sequence);

  TINT_ASSERT(result.IsValid());
  writer::wgsl::Generator generator(&result);
  TINT_ASSERT(generator.Generate());
  *mutator_state.mutable_program() = generator.result();

  if (mutator_state.ByteSizeLong() > max_size) {
    return 0;
  }

  TINT_ASSERT(mutator_state.SerializeToArray(data, static_cast<int>(max_size)));
  return mutator_state.ByteSizeLong();
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (size == 0) {
    return 0;
  }

  protobufs::MutatorState mutator_state;
  TINT_ASSERT(mutator_state.ParseFromArray(data, static_cast<int>(size)));

  CommonFuzzer fuzzer(InputFormat::kWGSL, OutputFormat::kWGSL);
  fuzzer.EnableInspector();
  return fuzzer.Run(
      reinterpret_cast<const uint8_t*>(mutator_state.program().data()),
      mutator_state.program().size());
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
