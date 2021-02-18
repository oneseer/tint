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

#include "fuzzers/tint_spirv_tools_fuzzer/cli.h"

#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

#include "fuzzers/tint_spirv_tools_fuzzer/util.h"
#include "source/opt/build_module.h"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {
namespace {

bool ParseRawParam(const char* param,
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

bool ParseParamValue(const std::string& value, uint32_t* out) {
  uint32_t result;
  std::stringstream ss(value);
  if (!(ss >> result)) {
    return false;
  }
  *out = result;
  return true;
}

bool ParseParamValue(const std::string& value, bool* out) {
  if (value != "true" && value != "false") {
    return false;
  }
  *out = value == "true";
  return true;
}

bool ParseParamValue(const std::string& value,
                     spvtools::fuzz::RepeatedPassStrategy* out) {
  if (value == "simple") {
    *out = spvtools::fuzz::RepeatedPassStrategy::kSimple;
  } else if (value == "looped") {
    *out = spvtools::fuzz::RepeatedPassStrategy::kLoopedWithRecommendations;
  } else if (value == "random") {
    *out = spvtools::fuzz::RepeatedPassStrategy::kRandomWithRecommendations;
  } else {
    return false;
  }
  return true;
}

bool ParseParamValue(
    const std::string& value,
    std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier>* out) {
  std::ifstream fin(value);
  if (!fin) {
    return false;
  }

  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> result;
  for (std::string file_name; fin >> file_name;) {
    result.emplace_back([file_name] {
      std::vector<uint32_t> binary;
      if (!util::ReadBinary(file_name, &binary)) {
        std::cerr << "Can't read donor binary from '" << file_name << "'"
                  << std::endl;
        exit(1);
      }

      return spvtools::BuildModule(
          kDefaultTargetEnv, spvtools::fuzz::fuzzerutil::kSilentMessageConsumer,
          binary.data(), binary.size());
    });
  }
  *out = std::move(result);
  return true;
}

bool ParseParamValue(const std::string& value, MutatorType* out) {
  auto result = MutatorType::kNone;

  std::stringstream ss(value);
  for (std::string mutator; std::getline(ss, mutator, ',');) {
    if (mutator == "fuzz") {
      result = result | MutatorType::kFuzz;
    } else if (mutator == "reduce") {
      result = result | MutatorType::kReduce;
    } else if (mutator == "opt") {
      result = result | MutatorType::kOpt;
    } else {
      return false;
    }
  }

  if (result == MutatorType::kNone) {
    // At least one mutator must be specified.
    return false;
  }

  *out = result;
  return true;
}

bool ParseParamValue(const std::string& value, OutputFormat* out) {
  if (value == "wgsl") {
    *out = OutputFormat::kWGSL;
  } else if (value == "hlsl") {
    *out = OutputFormat::kHLSL;
  } else if (value == "msl") {
    *out = OutputFormat::kMSL;
  } else if (value == "spv") {
    *out = OutputFormat::kSpv;
  } else {
    return false;
  }
  return true;
}

bool ParseParamValue(const std::string& value, std::string* out) {
  *out = value;
  return true;
}

template <typename T>
bool ParseTypedParam(const char* param, const char* expected_name, T* out) {
  std::string value;
  if (!ParseRawParam(param, expected_name, &value)) {
    return false;
  }

  if (!ParseParamValue(value, out)) {
    std::cerr << "Invalid value for " << param << std::endl;
    exit(1);
  }
  return true;
}

#ifdef TARGET_DEBUGGER
template <typename T>
bool ParseTypedParam(const char* param,
                     const char* expected_name,
                     RequiredParam<T>* out) {
  std::string value;
  if (!ParseRawParam(param, expected_name, &value)) {
    return false;
  }

  T result;
  if (!ParseParamValue(value, &result)) {
    std::cerr << "Invalid value for " << param << std::endl;
    exit(1);
  }
  *out = std::move(result);
  return true;
}
#endif

}  // namespace

CliParams ParseCliParams(int argc, const char* const* argv) {
  using ParamParser = std::function<bool(const char*)>;

  CliParams params = {};

#define DEF_PARAM_PARSER(name)                               \
  [&params](const char* param) {                             \
    return ParseTypedParam(param, "--" #name, &params.name); \
  }

  ParamParser parsers[] = {
#ifdef TARGET_FUZZER
      DEF_PARAM_PARSER(mutator_cache_size),
#endif
      DEF_PARAM_PARSER(donors),
      DEF_PARAM_PARSER(transformation_batch_size),
      DEF_PARAM_PARSER(reduction_batch_size),
      DEF_PARAM_PARSER(repeated_pass_strategy),
      DEF_PARAM_PARSER(opt_batch_size),
      DEF_PARAM_PARSER(enable_all_fuzzer_passes),
      DEF_PARAM_PARSER(enable_all_reduce_passes),
      DEF_PARAM_PARSER(validate_after_each_opt_pass),
      DEF_PARAM_PARSER(validate_after_each_fuzzer_pass),
      DEF_PARAM_PARSER(validate_after_each_reduce_pass),
      DEF_PARAM_PARSER(mutator_type),
      DEF_PARAM_PARSER(target_type),
      DEF_PARAM_PARSER(error_dir),
#ifdef TARGET_DEBUGGER
      DEF_PARAM_PARSER(seed),
      DEF_PARAM_PARSER(original_binary_path),
#endif
  };

#undef DEF_PARAM_PARSER

  for (int i = 1; i < argc; ++i) {
    for (const auto& parser : parsers) {
      if (parser(argv[i])) {
        break;
      }
    }
  }

  return params;
}

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint
