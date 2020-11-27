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

#include <type_traits>
#include <utility>

namespace tint {
namespace detail {

/// Check the cast from FROM -> TO is possible.
template <typename FROM, typename TO>
static constexpr void CheckCast() {
  constexpr bool upcast = std::is_base_of<FROM, TO>::value;
  constexpr bool downcast = std::is_base_of<TO, FROM>::value;
  constexpr bool nocast = std::is_same<FROM, TO>::value;
  static_assert(upcast || downcast || nocast, "impossible cast");
}

}  // namespace detail

/// Basic Run Time Type Information for class hierarchies.
struct RTTI {
  /// The pointer to the base class's RTTI. `nullptr` for the RTTI of
  /// RTTIObject.
  RTTI const* const base = nullptr;
};

/// Base class for all objects that implement Run Time Type Information.
class RTTIObject {
 public:
  virtual ~RTTIObject() = default;

  /// @return the runtime type information for this class.
  virtual RTTI* GetRTTI() const = 0;

  /// @return the runtime type information for this class.
  static RTTI* StaticRTTI();

  /// @return true if this RTTIObject is of, or derives from type `TO`
  template <typename TO>
  bool Is() const {
    RTTI const* to = TO::StaticRTTI();
    for (RTTI const* rtti = GetRTTI(); rtti != nullptr; rtti = rtti->base) {
      if (rtti == to) {
        return true;
      }
    }
    return false;
  }

  /// @return this object dynamically cast to the type `TO` or nullptr if this
  /// object does not derive from `TO`.
  template <typename TO>
  TO* As() {
    return Is<TO>() ? static_cast<TO*>(this) : nullptr;
  }

  /// @return this object dynamically cast to the type `TO` or nullptr if this
  /// object does not derive from `TO`.
  template <typename TO>
  const TO* As() const {
    return Is<TO>() ? static_cast<const TO*>(this) : nullptr;
  }

 protected:
  RTTIObject() = default;
};

/// Derive is a helper to automatically implement the StaticRTTI() and GetRTTI()
/// methods for the type CLASS.
template <typename CLASS, typename BASE>
struct Derive : public BASE {
  /// The base class
  using Base = Derive;

  /// Constructor. Forwards all arguments to the Base constructor.
  /// @param args the constructor arguments to forward to the Base constructor
  template <typename... ARGS>
  explicit Derive(ARGS... args) : BASE(std::forward<ARGS>(args)...) {}

  /// @return the runtime type information for this class.
  static RTTI* StaticRTTI() {
    static RTTI rtti{BASE::StaticRTTI()};
    return &rtti;
  }

  /// @return true if this RTTIObject is of, or derives from type `TO`
  template <typename TO>
  bool Is() const {
    using ThisType = Derive;
    using TargetType = TO;
    detail::CheckCast<ThisType, TargetType>();
    if (std::is_base_of<TargetType, ThisType>::value) {  // Upcast
      return true;
    }
    return RTTIObject::Is<TargetType>();
  }

  /// @return this object dynamically cast to the type `TO` or nullptr if this
  /// object does not derive from `TO`.
  template <typename TO>
  TO* As() {
    using ThisType = Derive;
    using TargetType = TO;
    detail::CheckCast<ThisType, TargetType>();
    if (std::is_base_of<TargetType, ThisType>::value) {  // Upcast
      return static_cast<TargetType*>(this);
    }
    return RTTIObject::As<TargetType>();
  }

  /// @return this object dynamically cast to the type `TO` or nullptr if this
  /// object does not derive from `TO`.
  template <typename TO>
  const TO* As() const {
    using ThisType = Derive;
    using TargetType = TO;
    detail::CheckCast<ThisType, TargetType>();
    if (std::is_base_of<TargetType, ThisType>::value) {  // Upcast
      return static_cast<const TargetType*>(this);
    }
    return RTTIObject::As<TargetType>();
  }

  /// @return the runtime type information for this class.
  RTTI* GetRTTI() const override { return StaticRTTI(); }
};

/// As dynamically casts @p obj to the target type `TO`.
/// @return the cast object, or nullptr if @p obj is `nullptr` or not of the
/// type |TO|.
/// @param obj the object to case.
template <typename TO>
TO* As(RTTIObject* obj) {
  if (obj == nullptr) {
    return nullptr;
  }
  return obj->As<TO>();
}

}  // namespace tint

#endif  // SRC_RTTI_H_
