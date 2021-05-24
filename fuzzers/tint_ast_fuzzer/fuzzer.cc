// Copyright 2021 The Tint Authors.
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

#include "src/reader/wgsl/parser.h"
#include "src/writer/wgsl/generator.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {
namespace {

struct CliParams {
  bool record_mutations = false;
  bool enable_all_mutations = false;
  uint32_t mutation_batch_size = 5;
  OutputFormat fuzzing_target = OutputFormat::kWGSL;
};

CliParams cli_params{};

const char* const kHelpMessage = R"(
This is a fuzzer for the Tint compiler that works by mutating the AST.

Below is a list of all supported parameters for this fuzzer. You may want to
run it with -help=1 to check out libfuzzer parameters.

  --record_mutations=<true|false>            Whether to record applied mutations in the
    (default: false)                         protobuf message. This is useful to debug
                                             the fuzzer and during metamorphic fuzzing.

  --enable_all_mutations=<true|false>        If `false`, the fuzzer will only apply
    (default: false)                         mutations from a randomly selected subset
                                             of mutation types. Otherwise, all mutation
                                             types will be considered.

  --mutation_batch_size=<uint32_t>           The number of mutations to apply in a single
    (default: 5)                             libfuzzer mutation session.

  --fuzzing_target=<wgsl|spv|msl|hlsl>       Specifies the shading language to target during
    (default: wgsl)                          fuzzing.

  --help                                     Show this message. Note that there is also
                                             a -help=1 parameter that will display libfuzzer's
                                             help message.
)";

extern "C" int LLVMFuzzerInitialize(int* argc, char*** argv) {
  for (int i = 1; i < *argc; ++i) {
    auto param = (*argv)[i];
    if (!strncmp(param,
                 "--record_mutations=", sizeof("--record_mutations=") - 1)) {
      if (!strcmp(param + sizeof("--record_mutations=") - 1, "true")) {
        cli_params.record_mutations = true;
      } else if (!strcmp(param + sizeof("--record_mutations=") - 1, "false")) {
        cli_params.record_mutations = false;
      } else {
        std::cout << "Invalid value for " << param << std::endl;
        std::cout << kHelpMessage << std::endl;
        exit(0);
      }
    } else if (!strncmp(param, "--enable_all_mutations=",
                        sizeof("--enable_all_mutations=") - 1)) {
      if (!strcmp(param + sizeof("--enable_all_mutations=") - 1, "true")) {
        cli_params.enable_all_mutations = true;
      } else if (!strcmp(param + sizeof("--enable_all_mutations=") - 1,
                         "false")) {
        cli_params.enable_all_mutations = false;
      } else {
        std::cout << "Invalid value for " << param << std::endl;
        std::cout << kHelpMessage << std::endl;
        exit(0);
      }
    } else if (!strncmp(param, "--mutation_batch_size=",
                        sizeof("--mutation_batch_size=") - 1)) {
      auto value =
          strtoul(param + sizeof("--mutation_batch_size=") - 1, nullptr, 10);
      if (value > std::numeric_limits<uint32_t>::max()) {
        std::cout << "Invalid value for " << param << std::endl;
        std::cout << kHelpMessage << std::endl;
        exit(0);
      }
      cli_params.mutation_batch_size = static_cast<uint32_t>(value);
    } else if (!strncmp(param,
                        "--fuzzing_target=", sizeof("--fuzzing_target=") - 1)) {
      if (!strcmp(param + sizeof("--fuzzing_target=") - 1, "wgsl")) {
        cli_params.fuzzing_target = OutputFormat::kWGSL;
      } else if (!strcmp(param + sizeof("--fuzzing_target=") - 1, "spv")) {
        cli_params.fuzzing_target = OutputFormat::kSpv;
      } else if (!strcmp(param + sizeof("--fuzzing_target=") - 1, "msl")) {
        cli_params.fuzzing_target = OutputFormat::kMSL;
      } else if (!strcmp(param + sizeof("--fuzzing_target=") - 1, "hlsl")) {
        cli_params.fuzzing_target = OutputFormat::kHLSL;
      } else {
        std::cout << "Invalid value for " << param << std::endl;
        std::cout << kHelpMessage << std::endl;
        exit(0);
      }
    } else if (!strcmp(param, "--help")) {
      std::cout << kHelpMessage << std::endl;
      exit(0);
    }
  }
  return 0;
}

extern "C" size_t LLVMFuzzerCustomMutator(uint8_t* data,
                                          size_t size,
                                          size_t max_size,
                                          unsigned seed) {
  protobufs::MutatorState mutator_state;
  assert(mutator_state.ParseFromArray(data, static_cast<int>(size)) &&
         "Can't parse protobuf message");

  tint::Source::File file("test.wgsl", mutator_state.program());
  auto program = reader::wgsl::Parse(&file);
  protobufs::MutationSequence* mutation_sequence = nullptr;

  if (cli_params.record_mutations) {
    // If we record mutations, then `mutator_state.program` is the original
    // (unmodified) program and we must replay all the mutations.
    mutation_sequence = mutator_state.mutable_mutation_sequence();
    program = Replay(std::move(program), *mutation_sequence);
    if (!program.IsValid()) {
      std::cout << "Replayer produced invalid WGSL:" << std::endl
                << "  seed: " << seed << std::endl
                << program.Diagnostics().str() << std::endl;
      return 0;
    }
  }

  // Run the mutator.
  MtRng mt_rng(seed);
  ProbabilityContext probability_context(&mt_rng);
  program = Mutate(std::move(program), &probability_context,
                   cli_params.enable_all_mutations,
                   cli_params.mutation_batch_size, mutation_sequence);

  if (!program.IsValid()) {
    std::cout << "Mutator produced invalid WGSL:" << std::endl
              << "  seed: " << seed << std::endl
              << program.Diagnostics().str() << std::endl;
    return 0;
  }

  if (!cli_params.record_mutations) {
    // If we don't record mutations, then we must store the mutated `program`
    // into the `mutator_state`.
    writer::wgsl::Generator generator(&program);
    if (!generator.Generate()) {
      std::cout << "Can't generate WGSL for valid tint::Program:" << std::endl
                << "  seed: " << seed << std::endl
                << generator.error() << std::endl;
      return 0;
    }
    *mutator_state.mutable_program() = generator.result();
  }

  if (mutator_state.ByteSizeLong() > max_size) {
    return 0;
  }

  assert(mutator_state.SerializeToArray(data, static_cast<int>(max_size)) &&
         "Can't serialize a protobuf message");
  return mutator_state.ByteSizeLong();
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
  if (size == 0) {
    return 0;
  }

  protobufs::MutatorState mutator_state;
  assert(mutator_state.ParseFromArray(data, static_cast<int>(size)) &&
         "Can't parse a protobuf message");

  if (cli_params.record_mutations) {
    // If we record mutations, then we must replay them before we can fuzz the
    // target.
    Source::File file("test.wgsl", mutator_state.program());
    auto program =
        Replay(reader::wgsl::Parse(&file), mutator_state.mutation_sequence());
    assert(program.IsValid() && "Replayed program is invalid");

    writer::wgsl::Generator generator(&program);
    assert(generator.Generate() &&
           "Can't generate a shader for the valid tint::Program");
    auto result = generator.result();
    CommonFuzzer fuzzer(InputFormat::kWGSL, cli_params.fuzzing_target);
    fuzzer.EnableInspector();
    return fuzzer.Run(reinterpret_cast<const uint8_t*>(result.data()),
                      result.size());
  } else {
    CommonFuzzer fuzzer(InputFormat::kWGSL, cli_params.fuzzing_target);
    fuzzer.EnableInspector();
    return fuzzer.Run(
        reinterpret_cast<const uint8_t*>(mutator_state.program().data()),
        mutator_state.program().size());
  }
}

}  // namespace
}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
