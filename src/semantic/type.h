// Copyright 2021 The Tint Authors.
//
// Licensed under the Apache License, Version 2.0(the "License");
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

#ifndef SRC_SEMANTIC_TYPE_H_
#define SRC_SEMANTIC_TYPE_H_

#include "src/type/type.h"

namespace tint {
namespace semantic {

template <typename T, typename UniqueTag>
class StrongRef {
 public:
  StrongRef(T& value) : v(value) {}
  T v;
};

using CanonicalType = StrongRef<type::Type*, struct CanonicalTypeTag>;
using DeclaredType = StrongRef<type::Type*, struct DeclaredTypeTag>;

class Type {
 public:
  Type(type::Type* canonical_type, type::Type* declared_type)
      : ctype(canonical_type), dtype(declared_type) {}

  const CanonicalType& Canonical() const { return ctype; }
  const DeclaredType& Declared() const { return dtype; }

  // TODO(amaiorano)
  // const type::Type* ElementType() const;

 private:
  CanonicalType ctype;
  DeclaredType dtype;
};

}  // namespace semantic
}  // namespace tint

#endif  // SRC_SEMANTIC_TYPE_H_
