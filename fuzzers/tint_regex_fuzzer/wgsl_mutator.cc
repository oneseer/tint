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

std::vector<std::pair<size_t, size_t>> WgslRegex(const std::string& delimiter,
                                                 std::string& s_init) {
  std::string regex_expression;

  // If a delimiter is a special character, it needs to be escaped
  if (delimiter[0] == '(' || delimiter[0] == '[') {
    regex_expression = "\\" + std::string(1, delimiter[0]) + "(.*?)";
  } else {
    regex_expression = std::string(1, delimiter[0]) + "(.*?)";
  }

  if (delimiter[1] == '(' || delimiter[1] == '[') {
    regex_expression += "\\" + std::string(1, delimiter[1]);
  } else {
    regex_expression += std::string(1, delimiter[1]);
  }

  std::regex delim_re(regex_expression);

  std::vector<std::pair<size_t, size_t>> matches;

  for (auto it = std::sregex_iterator(s_init.begin(), s_init.end(), delim_re);
       it != std::sregex_iterator(); ++it) {
    matches.push_back(
        std::make_pair(static_cast<size_t>(it->position()), it->str().size()));
  }

  size_t matches_size = matches.size();

  // This loop is necessary since regex continues the search
  // after the last character of the match, so it will skip
  // every second region.
  for (size_t i = 1; i < matches_size; i++) {
    size_t sz = static_cast<size_t>(
        matches[i].first - (matches[i - 1].first + matches[i - 1].second));
    matches.push_back(std::make_pair(
        static_cast<size_t>(matches[i - 1].first + matches[i - 1].second - 1),
        sz + 2U));
  }

  return matches;
}

size_t FuzzEnclosedRegions(uint8_t* s_init,
                           size_t Size,
                           const std::string& delimiter,
                           std::mt19937& generator) {
  std::string res;
  std::string init_program(Size, ' ');
  std::vector<std::pair<size_t, size_t>> matching_positions;

  memcpy(&init_program[0], s_init, Size);

  // Strips the string of newline characters
  init_program.erase(
      std::remove(init_program.begin(), init_program.end(), '\n'),
      init_program.end());

  matching_positions = WgslRegex(delimiter, init_program);

  std::uniform_int_distribution<int> distribution(
      0, static_cast<int>(matching_positions.size() - 1));

  size_t ind1 = static_cast<size_t>(distribution(generator));
  size_t ind2 = 0;

  while (ind2 == ind1 && matching_positions.size() > 1) {
    ind2 = static_cast<size_t>(distribution(generator));
  }

  std::string region_1 =
      init_program.substr(static_cast<size_t>(matching_positions[ind1].first),
                          static_cast<size_t>(matching_positions[ind1].second));

  std::string region_2 =
      init_program.substr(static_cast<size_t>(matching_positions[ind2].first),
                          static_cast<size_t>(matching_positions[ind2].second));

  init_program.replace(matching_positions[ind1].first, region_1.size(),
                       region_2);

  init_program.replace(matching_positions[ind2].first, region_2.size(),
                       region_1);

  memcpy(s_init, init_program.c_str(), init_program.size());
  return init_program.size();
}

}  // namespace regex_fuzzer
}  // namespace fuzzers
}  // namespace tint
