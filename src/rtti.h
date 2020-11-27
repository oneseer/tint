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

  /// @return true if this RTTIObject is of, or derives from the class with the
  /// RTTI @p ty.
  bool Is(RTTI* ty) const;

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
  explicit inline Derive(ARGS... args) : BASE(std::forward<ARGS>(args)...) {}

  /// @return the runtime type information for this class.
  static RTTI* StaticRTTI() {
    static RTTI rtti{BASE::StaticRTTI()};
    return &rtti;
  }

  /// @return the runtime type information for this class.
  RTTI* GetRTTI() const override { return StaticRTTI(); }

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

    return RTTIObject::Is(TO::StaticRTTI());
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
};

/// As dynamically casts @p obj to the target type `TO`.
/// @return the cast object, or nullptr if @p obj is `nullptr` or not of the
/// type |TO|.
/// @param obj the object to case.
template <typename TO, typename FROM>
inline TO* As(FROM* obj) {
  if (obj == nullptr) {
    return nullptr;
  }
  return obj->template As<TO>();
}

}  // namespace tint

#endif  // SRC_RTTI_H_
