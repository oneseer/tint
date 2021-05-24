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

#include "fuzzers/tint_ast_fuzzer/node_id_map.h"

#include <cassert>

namespace tint {
namespace fuzzers {
namespace ast_fuzzer {

NodeIdMap::NodeIdMap() = default;

NodeIdMap::NodeIdMap(const tint::Program& program)
    : NodeIdMap() {
  for (const auto* node : program.ASTNodes().Objects()) {
    Add(node, TakeNextId());
  }
}

uint32_t NodeIdMap::TakeNextId() {
  return next_id_++;
}

uint32_t NodeIdMap::GetId(const ast::Node* node) const {
  assert(node && "Node cannot be a nullptr");
  return node_to_id_.count(node) ? node_to_id_.at(node) : 0;
}

const ast::Node* NodeIdMap::GetNode(uint32_t id) const {
  assert(id && "Id cannot be 0");
  return id_to_node_.count(id) ? id_to_node_.at(id) : nullptr;
}

void NodeIdMap::Add(const ast::Node* node, uint32_t id) {
  assert(!node_to_id_.count(node) && "The node already exists in the map");
  assert(!id_to_node_.count(id) && "Id already exists in the map");
  assert(id <= next_id_ && "The new id should be <= then the maximum id");
  if (id == next_id_) {
    TakeNextId();
  }
  node_to_id_[node] = id;
  id_to_node_[id] = node;
}

}  // namespace ast_fuzzer
}  // namespace fuzzers
}  // namespace tint
