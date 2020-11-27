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

#ifndef SRC_RTTI_H_
#define SRC_RTTI_H_

#include <cstdint>
#include <type_traits>
#include <utility>

namespace tint {

/// TypeID is an opaque identifier for a C++ type.
using TypeID = uintptr_t;

/// TypeIDOf is a template used to generate a TypeID for the template type.
template <typename T>
struct TypeIDOf {
  /// @return the unique TypeID for the class T.
  static TypeID get() {
    static char _;
    return reinterpret_cast<uintptr_t>(&_);
  }
};

/// Base class for all objects that implement Run Time Type Information.
class RTTIObject {
 public:
  virtual ~RTTIObject() = default;

  /// @return true if this class is of, or derives from the class with the
  /// TypeID @p ty.
  virtual bool Is(TypeID ty) const;

 protected:
  RTTIObject() = default;
};

/// Derive is a helper to automatically implement the virtual Is() method for
/// the type CLASS.
template <typename CLASS, typename BASE>
struct Derive : public BASE {
  /// The base class
  using Base = Derive;

  /// Constructor. Forwards all arguments to the Base constructor.
  /// @param args the constructor arguments to forward to the Base constructor
  template <typename... ARGS>
  explicit inline Derive(ARGS... args) : BASE(std::forward<ARGS>(args)...) {}

  /// @param ty the type to test whether this class is of, or derives from
  /// @return true if this class is of, or derives from the class with the
  /// TypeID @p ty.
  bool Is(TypeID ty) const override {
    return TypeIDOf<CLASS>::get() == ty || BASE::Is(ty);
  }

  /// @return true if this RTTIObject is of, or derives from type `TO`
  template <typename TO>
  bool Is() const {
    using FROM = Derive;
    constexpr const bool downcast = std::is_base_of<FROM, TO>::value;
    constexpr const bool upcast = std::is_base_of<TO, FROM>::value;
    constexpr const bool nocast = std::is_same<FROM, TO>::value;
    static_assert(upcast || downcast || nocast, "impossible cast");

    if (upcast || nocast) {
      return true;
    }

    return Is(TypeIDOf<TO>::get());
  }

  /// @return this object dynamically cast to the type `TO` or nullptr if this
  /// object does not derive from `TO`.
  template <typename TO>
  inline TO* As() {
    return Is<TO>() ? static_cast<TO*>(this) : nullptr;
  }

  /// @return this object dynamically cast to the type `TO` or nullptr if this
  /// object does not derive from `TO`.
  template <typename TO>
  inline const TO* As() const {
    return Is<TO>() ? static_cast<const TO*>(this) : nullptr;
  }
};

/// As dynamically casts @p obj to the target type `TO`.
/// @return the cast object, or nullptr if @p obj is `nullptr` or not of the
/// type |TO|.
/// @param obj the object to cast
template <typename TO, typename FROM>
inline TO* As(FROM* obj) {
  if (obj == nullptr) {
    return nullptr;
  }
  return obj->template As<TO>();
}

}  // namespace tint

#endif  // SRC_RTTI_H_
