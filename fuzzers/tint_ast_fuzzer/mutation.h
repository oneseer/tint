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

#ifndef FUZZERS_TINT_AST_FUZZER_MUTATION_H_
#define FUZZERS_TINT_AST_FUZZER_MUTATION_H_

#include <vector>
#include <memory>

#include "fuzzers/tint_ast_fuzzer/node_id_map.h"
#include "fuzzers/tint_ast_fuzzer/protobufs/tint_ast_fuzzer.h"
#include "tint/tint.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

class Mutation {
 public:
  virtual ~Mutation();
  virtual bool IsApplicable(const tint::Program& program,
                            const NodeIdMap& node_id_map) const = 0;
  virtual void Apply(
      const NodeIdMap& node_id_map, tint::CloneContext* clone_context,
      NodeIdMap* new_node_id_map) const = 0;
  virtual protobufs::Mutation ToMessage() const = 0;

  static std::unique_ptr<Mutation> FromMessage(
      const protobufs::Mutation& message);
};

using MutationList = std::vector<std::unique_ptr<Mutation>>;

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_MUTATION_H_
