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

#include "fuzzers/tint_spirv_tools_fuzzer/cli.h"

#include <fstream>
#include <functional>
#include <sstream>
#include <string>
#include <vector>

#include "source/opt/build_module.h"

namespace tint {
namespace fuzzers {
namespace {

const auto kDefaultTargetEnv = SPV_ENV_VULKAN_1_1;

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

bool ParseTypedParam(const char* param,
                     const char* expected_name,
                     uint32_t* out) {
  std::string value;
  if (!ParseRawParam(param, expected_name, &value)) {
    return false;
  }

  uint32_t result;
  std::stringstream ss(value);
  if (!(ss >> result)) {
    std::cerr << "Value for " << param << " is not an unsigned integer"
              << std::endl;
    exit(0);
  }
  *out = result;
  return true;
}

bool ParseTypedParam(const char* param, const char* expected_name, bool* out) {
  std::string value;
  if (!ParseRawParam(param, expected_name, &value)) {
    return false;
  }

  if (value != "true" && value != "false") {
    std::cerr << "Value for " << param << " can be either 'true' or 'false'"
              << std::endl;
    exit(0);
  }
  *out = value == "true";
  return true;
}

bool ParseTypedParam(const char* param,
                     const char* expected_name,
                     spvtools::fuzz::RepeatedPassStrategy* out) {
  std::string value;
  if (!ParseRawParam(param, expected_name, &value)) {
    return false;
  }

  if (value == "simple") {
    *out = spvtools::fuzz::RepeatedPassStrategy::kSimple;
  } else if (value == "looped") {
    *out = spvtools::fuzz::RepeatedPassStrategy::kLoopedWithRecommendations;
  } else if (value == "random") {
    *out = spvtools::fuzz::RepeatedPassStrategy::kRandomWithRecommendations;
  } else {
    std::cerr << "Value for " << param
              << " can either be 'simple', 'looped' or 'random'" << std::endl;
    exit(0);
  }
  return true;
}

bool ParseTypedParam(
    const char* param,
    const char* expected_name,
    std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier>* out) {
  std::string value;
  if (!ParseRawParam(param, expected_name, &value)) {
    return false;
  }

  std::ifstream fin(value);
  if (!fin) {
    std::cerr << "Value for " << param << " is not a valid file name"
              << std::endl;
    exit(0);
  }

  std::vector<spvtools::fuzz::fuzzerutil::ModuleSupplier> result;
  for (std::string file_name; fin >> file_name;) {
    result.emplace_back([file_name] {
      std::ifstream file(file_name, std::ios::binary | std::ios::ate);
      auto size = file.tellg();
      file.seekg(0);
      std::vector<char> binary(static_cast<size_t>(size));
      file.read(binary.data(), size);
      const auto* data = reinterpret_cast<uint32_t*>(binary.data());
      auto binary_size = binary.size() / sizeof(uint32_t);
      return spvtools::BuildModule(
          kDefaultTargetEnv, spvtools::fuzz::fuzzerutil::kSilentMessageConsumer,
          data, binary_size);
    });
  }
  *out = std::move(result);
  return true;
}

bool ParseTypedParam(const char* param,
                     const char* expected_name,
                     MutatorType* out) {
  std::string value;
  if (!ParseRawParam(param, expected_name, &value)) {
    return false;
  }

  if (value == "all") {
    *out = MutatorType::kAll;
  } else if (value == "fuzz") {
    *out = MutatorType::kFuzz;
  } else if (value == "reduce") {
    *out = MutatorType::kReduce;
  } else {
    std::cerr << "Value for " << param
              << " can be either 'all', 'fuzz' or 'reduce'" << std::endl;
    exit(0);
  }
  return true;
}

}  // namespace

CliParams ParseCliParams(int argc, const char* const* argv) {
  using ParamParser = std::function<bool(const char*)>;

  CliParams params = {};

#define DEF_PARAM_PARSER(name)                               \
  [&params](const char* param) {                             \
    return ParseTypedParam(param, "--" #name, &params.name); \
  }

  ParamParser parsers[] = {
      DEF_PARAM_PARSER(donors),
      DEF_PARAM_PARSER(mutator_cache_size),
      DEF_PARAM_PARSER(transformation_batch_size),
      DEF_PARAM_PARSER(reductions_batch_size),
      DEF_PARAM_PARSER(repeated_pass_strategy),
      DEF_PARAM_PARSER(enable_all_passes),
      DEF_PARAM_PARSER(enable_all_reductions),
      DEF_PARAM_PARSER(validate_after_each_pass),
      DEF_PARAM_PARSER(validate_after_each_reduction),
      DEF_PARAM_PARSER(mutator_type),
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

}  // namespace fuzzers
}  // namespace tint
