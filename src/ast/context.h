// Copyright 2020 The Tint Authors.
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

#ifndef SRC_AST_CONTEXT_H_
#define SRC_AST_CONTEXT_H_

#include <memory>
#include <type_traits>
#include <vector>

namespace tint {
namespace ast {

class Node;

class Context {
 public:
  Context();
  ~Context();

  template <typename T, typename... ARGS>
  T* create(ARGS&&... args) {
    static_assert(std::is_base_of<Node, T>::value,
                  "T does not derive from ast::Node");
    auto node = std::make_unique<T>(std::forward<ARGS>(args)...);
    auto ptr = node.get();
    nodes.emplace_back(std::move(node));
    return ptr;
  }

 private:
  std::vector<std::unique_ptr<Node>> nodes;
};

}  // namespace ast
}  // namespace tint

#endif  // SRC_AST_CONTEXT_H_
