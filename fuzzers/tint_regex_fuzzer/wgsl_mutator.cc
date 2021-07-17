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

#include <cstring>
#include <iostream>
#include <map>
#include <random>
#include <regex>
#include <string>
#include <utility>
#include <vector>

namespace tint {
namespace fuzzers {
namespace regex_fuzzer {

std::vector<size_t> FindDelimiterIndices(const std::string& delimiter,
                                         const std::string& wgsl_code) {
  std::vector<size_t> delim_positions;
  size_t pos = wgsl_code.find(delimiter, 0);

  while (pos != std::string::npos) {
    delim_positions.push_back(pos);
    pos = wgsl_code.find(delimiter, pos + 1);
  }

  return delim_positions;
}

size_t getRandomIntFromRange(size_t lower_bound,
                             size_t upper_bound,
                             std::mt19937& generator) {
  std::uniform_int_distribution<size_t> dist(lower_bound, upper_bound);
  return dist(generator);
}

size_t FuzzEnclosedRegions(uint8_t* init_wgsl_code,
                           size_t size,
                           size_t max_size,
                           const std::string& delimiter,
                           std::mt19937& generator) {
  std::string res;
  std::string init_program(init_wgsl_code, init_wgsl_code + size);
  std::vector<size_t> delimiter_positions;

  // Strips the string of the newline characters
  init_program.erase(
      std::remove(init_program.begin(), init_program.end(), '\n'),
      init_program.end());

  delimiter_positions = FindDelimiterIndices(delimiter, init_program);

  // Need to have at least 4 indices
  if (delimiter_positions.size() < 4) {
    return 0;
  }

  // When generating the i-th random number, we should make sure that there are
  // at least (4-i) numbers greater than this number.
  size_t ind1 =
      getRandomIntFromRange(0, delimiter_positions.size() - 4, generator);
  size_t ind2 = getRandomIntFromRange(
      ind1 + 1U, delimiter_positions.size() - 3U, generator);
  size_t ind3 = getRandomIntFromRange(
      ind2 + 1U, delimiter_positions.size() - 2U, generator);
  size_t ind4 = getRandomIntFromRange(
      ind3 + 1U, delimiter_positions.size() - 1U, generator);

  std::string region_1 = init_program.substr(
      delimiter_positions[ind1],
      delimiter_positions[ind2] - delimiter_positions[ind1] + 1);

  std::string region_2 = init_program.substr(
      delimiter_positions[ind3],
      delimiter_positions[ind4] - delimiter_positions[ind3] + 1);

  // The second transformation is done first as it doesn't affect ind1 and ind2
  init_program.replace(delimiter_positions[ind3], region_2.size(), region_1);

  init_program.replace(delimiter_positions[ind1], region_1.size(), region_2);

  // +1 for the extra NULL character that will be added at the end of the
  // C-style string
  size_t mutation_size = init_program.size() + 1;
  if (mutation_size > max_size) {
    return 0;
  }
  memcpy(init_wgsl_code, init_program.c_str(), init_program.size());
  return init_program.size();
}

}  // namespace regex_fuzzer
}  // namespace fuzzers
}  // namespace tint
