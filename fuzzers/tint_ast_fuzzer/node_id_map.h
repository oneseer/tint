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

#ifndef FUZZERS_TINT_AST_FUZZER_NODE_ID_MAP_H_
#define FUZZERS_TINT_AST_FUZZER_NODE_ID_MAP_H_

#include <unordered_map>

#include "tint/tint.h"

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

class NodeIdMap {
 public:
  NodeIdMap();
  explicit NodeIdMap(const tint::Program& program);

  /// Returns a node for the given unique `id`. The `id` cannot be `0`.
  /// If a node with `id` doesn't exist, `nullptr` will be returned.
  const ast::Node* GetNode(uint32_t id) const;

  /// Returns the unique id for the `node`. The returned id is `0` if `node`
  /// doesn't exist in the map, and not `0` otherwise. The `node` cannot be a
  /// `nullptr`.
  uint32_t GetId(const ast::Node* node) const;

  /// Returns the next available id (i.e. the id that is guaranteed not to be
  /// occupied by any node).
  uint32_t TakeNextId();

  /// Adds a mapping from the `node` to `id`. Neither the `node` nor the `id`
  /// should already exist in the map.
  void Add(const ast::Node* node, uint32_t id);

 private:
  uint32_t next_id_ = 1;
  std::unordered_map<const ast::Node*, uint32_t> node_to_id_;
  std::unordered_map<uint32_t, const ast::Node*> id_to_node_;
};

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_AST_FUZZER_NODE_ID_MAP_H_
