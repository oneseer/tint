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

#ifndef SRC_SEM_BUILDER_H_
#define SRC_SEM_BUILDER_H_

#include <unordered_map>
#include <utility>

#include "src/sem/info.h"

namespace tint {
namespace sem {

class Builder {
 public:
  template <typename S, typename... ARGS>
  S* Create(ast::Node* ast_node, ARGS&&... args) {
    auto* sem_node = nodes_->Create<S>(std::forward<ARGS>(args)...);
    auto added = map_.emplace(ast_node, sem_node).second;
    assert(added /* ast_node already has semantic info! */);
    return sem_node;
  }

 private:
  BlockAllocator<Node> nodes_;
  std::unordered_map<ast::Node*, sem::Node*> map_;
};

}  // namespace sem
}  // namespace tint

#endif  // SRC_SEM_BUILDER_H_
