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

#include "src/context.h"

#include <utility>

#include "src/type_manager.h"

namespace tint {

Context::Context() : type_mgr(&owned_type_manager) {}

Context::Context(Context&& other)
    : owned_type_manager(std::move(other.owned_type_manager)) {
  // If the other typ_mgr has been overridden and points elsewhere,
  // then keep pointing there.
  // Othewrise point to our own owned type manager.
  type_mgr = (other.type_mgr == &other.owned_type_manager) ? &owned_type_manager
                                                           : other.type_mgr;
  other.type_mgr = nullptr;
}

Context& Context::operator=(Context&& other) {
  owned_type_manager = std::move(other.owned_type_manager);
  // If the other typ_mgr has been overridden and points elsewhere,
  // then keep pointing there.
  // Othewrise point to our own owned type manager.
  type_mgr = (other.type_mgr == &other.owned_type_manager) ? &owned_type_manager
                                                           : other.type_mgr;
  other.type_mgr = nullptr;
  return *this;
}

Context::~Context() = default;

void Context::Reset() {
  *this = std::move(Context());
}

}  // namespace tint
