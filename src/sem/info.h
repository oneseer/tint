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

#ifndef SRC_SEM_INFO_H_
#define SRC_SEM_INFO_H_

#include <unordered_map>

#include "src/block_allocator.h"

namespace tint {

namespace ast {
class Node;
}  // namespace ast

namespace sem {

struct Node;

/// Info holds all the semantic info for a Program
struct Info {
  BlockAllocator<Node> const nodes;
  std::unordered_map<ast::Node*, sem::Node*> const map;

  /// Get returns the semantic Node associated with `ast_node`
  template <typename S>
  S* Get(ast::Node* ast_node) {
    auto it = map.find(ast_node);
    if (it == map.end()) {
      return nullptr;
    }
    return it->second->As<S>();
  }
};

}  // namespace sem
}  // namespace tint

#endif  // SRC_SEM_INFO_H_
