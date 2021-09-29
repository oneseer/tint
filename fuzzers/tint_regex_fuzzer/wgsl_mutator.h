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

#ifndef FUZZERS_TINT_REGEX_FUZZER_WGSL_MUTATOR_H_
#define FUZZERS_TINT_REGEX_FUZZER_WGSL_MUTATOR_H_

#include <string>
#include <utility>
#include <vector>

#include "fuzzers/random_generator.h"

namespace tint {
namespace fuzzers {
namespace regex_fuzzer {

class WGSLMutator {
 protected:
  RandomGenerator generator;

 public:
  WGSLMutator(RandomGenerator gen) : generator(gen) {}
  virtual bool mutate(std::string&) = 0;
  virtual ~WGSLMutator();
};

class SwapIntervalsMutator : public WGSLMutator {
 private:
  std::string delimiter;
  void SwapIntervals(size_t, size_t, size_t, size_t, std::string&);

 public:
  SwapIntervalsMutator(RandomGenerator gen, std::string del)
      : WGSLMutator(gen), delimiter(del) {}
  bool mutate(std::string&);
  virtual ~SwapIntervalsMutator() {}
};
class DeleteIntervalMutator : public WGSLMutator {
 private:
  std::string delimiter;
  void DeleteInterval(size_t, size_t, std::string&);

 public:
  DeleteIntervalMutator(RandomGenerator gen, std::string del)
      : WGSLMutator(gen), delimiter(del) {}
  bool mutate(std::string&);
  virtual ~DeleteIntervalMutator() {}
};
class DuplicateIntervalMutator : public WGSLMutator {
 private:
  std::string delimiter;
  void DuplicateInterval(size_t, size_t, size_t, std::string&);

 public:
  DuplicateIntervalMutator(RandomGenerator gen, std::string del)
      : WGSLMutator(gen), delimiter(del) {}
  bool mutate(std::string&);
  virtual ~DuplicateIntervalMutator() {}
};

class ReplaceIdentifierMutator : public WGSLMutator {
 private:
  void ReplaceRegion(size_t, size_t, size_t, size_t, std::string&);

 public:
  ReplaceIdentifierMutator(RandomGenerator gen) : WGSLMutator(gen) {}
  bool mutate(std::string&);
  virtual ~ReplaceIdentifierMutator() {}
};
class ReplaceIntLiteralMutator : public WGSLMutator {
 private:
  void ReplaceInterval(size_t, size_t, std::string, std::string&);

 public:
  ReplaceIntLiteralMutator(RandomGenerator gen) : WGSLMutator(gen) {}
  bool mutate(std::string&);
  virtual ~ReplaceIntLiteralMutator() {}
};
class InsertReturnStatementMutator : public WGSLMutator {
 private:
  size_t FindClosingBrace(size_t, const std::string&);
  std::vector<size_t> GetFunctionBodyPositions(const std::string&);

 public:
  InsertReturnStatementMutator(RandomGenerator gen) : WGSLMutator(gen) {}
  bool mutate(std::string&);
  virtual ~InsertReturnStatementMutator() {}
};

}  // namespace regex_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_REGEX_FUZZER_WGSL_MUTATOR_H_
