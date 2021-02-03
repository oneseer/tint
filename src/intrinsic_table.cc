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

#include "src/program_builder.h"
#include "src/semantic/intrinsic.h"
#include "src/type/f32_type.h"

namespace tint {
namespace {

struct Context {
  type::Manager* ty;
  std::vector<type::Type*> closed_types;
  type::F32* f32;  // Frequently used types
  type::U32* u32;  // Frequently used types
  type::I32* i32;  // Frequently used types
};

class TypeMatcher {
 public:
  virtual ~TypeMatcher() = default;

  virtual bool Match(const Context&, type::Type*) const = 0;
};

class TypeBuilder {
 public:
  virtual ~TypeBuilder() = default;

  virtual type::Type* Build(const Context&) const = 0;
};

class TMatcherBuilder : public TypeMatcher, public TypeBuilder {
 public:
  TMatcherBuilder(size_t index) : index_(index) {}

  bool Match(const Context& ctx, type::Type* ty) const override {
    return ctx.closed_types.size() > index_ && ty == ctx.closed_types[index_];
  }

  type::Type* Build(const Context& ctx) const override {
    return ctx.closed_types.size() > index_ ? ctx.closed_types[index_]
                                            : nullptr;
  }

 private:
  size_t index_;
};

class F32MatcherBuilder : public TypeMatcher, public TypeBuilder {
 public:
  bool Match(const Context& ctx, type::Type* ty) const override {
    return ty == ctx.f32;
  }
  type::Type* Build(const Context& ctx) const override { return ctx.f32; }
};

class U32MatcherBuilder : public TypeMatcher, public TypeBuilder {
 public:
  bool Match(const Context& ctx, type::Type* ty) const override {
    return ty == ctx.u32;
  }
  type::Type* Build(const Context& ctx) const override { return ctx.u32; }
};

class I32MatcherBuilder : public TypeMatcher, public TypeBuilder {
 public:
  bool Match(const Context& ctx, type::Type* ty) const override {
    return ty == ctx.i32;
  }
  type::Type* Build(const Context& ctx) const override { return ctx.i32; }
};

class VecNMatcher : public TypeMatcher {
 public:
  VecNMatcher(const TypeMatcher& element_matcher)
      : element_matcher_(element_matcher) {}

  bool Match(const Context& ctx, type::Type* ty) const override {
    if (auto* vec = ty->As<type::Vector>()) {
      return element_matcher_.Match(ctx, vec->type());
    }
    return false;
  }

 private:
  const TypeMatcher& element_matcher_;
};

class PtrMatcher : public TypeMatcher {
 public:
  PtrMatcher(const TypeMatcher& element_matcher)
      : element_matcher_(element_matcher) {}

  bool Match(const Context& ctx, type::Type* ty) const override {
    if (auto* ptr = ty->As<type::Pointer>()) {
      return element_matcher_.Match(ctx, ptr->type());
    }
    return false;
  }

 private:
  const TypeMatcher& element_matcher_;
};

class PtrBuilder : public TypeBuilder {
 public:
  PtrBuilder(const TypeBuilder& element_builder)
      : element_builder_(element_builder) {}

  type::Type* Build(const Context& ctx) const override {
    auto* el = element_builder_.Build(ctx);
    return ctx.ty->Get<type::Pointer>(el, ast::StorageClass::kNone);
  }

 private:
  const TypeBuilder& element_builder_;
};

class PtrBuilderMatcher : public PtrMatcher, public PtrBuilder {
  template <typename T>
  PtrBuilderMatcher(const T& element_builder_matcher)
      : PtrMatcher(element_builder_matcher),
        PtrBuilder(element_builder_matcher) {}
};

struct Overload {
  semantic::IntrinsicType type;
  std::vector<TypeMatcher> open_types;
  std::vector<TypeMatcher> parameters;
};

struct IntrinsicTable {
  void Register(semantic::IntrinsicType type,
                const std::vector<TypeMatcher>& open_types,
                TypeBuilder& return_type,
                const std::vector<TypeMatcher>& parameters);

  void Register(semantic::IntrinsicType type,
                TypeBuilder& return_type,
                std::initializer_list<TypeMatcher> parameters);

  static bool F32(type::Type* ty) { return ty->Is<type::F32>(); }

  void Register();

 private:
  BlockAllocator<
  F32MatcherBuilder const f32;
  U32MatcherBuilder const u32;
  I32MatcherBuilder const i32;
  TMatcherBuilder const T0{0};
  TMatcherBuilder const T1{1};

  PtrMatcherBuilder& ptr(const TypeMatcher& element_matcher) {}

  template <typename T>
  TypeMatcher vecN(const T& in) {
    return [=](const Context& ctx, type::Type* ty) {
      if (auto* vec = ty->As<type::Vector>()) {
        TypeMatcher matcher{in};
        return matcher(ctx, vec->type());
      }
      return false;
    };
  }

  template <typename T>
  TypeMatcherBuilder vec2(const T& in) {
    return {// TypeMatcher
            [=](const Context& ctx, type::Type* ty) {
              if (auto* vec = ty->As<type::Vector>()) {
                if (vec->size() == 2) {
                  TypeMatcher matcher{in};
                  return matcher(ctx, vec->type());
                }
              }
              return false;
            },
            // TypeBuilder
            [=](const Context& ctx) {
              TypeMatcher builder{in};
              auto* el = builder(ctx);
              return ctx.ty.Get<type::Vector>(el, 2);
            }};
  }

  template <typename T>
  TypeMatcherBuilder vec3(const T& in) {
    return {// TypeMatcher
            [=](const Context& ctx, type::Type* ty) {
              if (auto* vec = ty->As<type::Vector>()) {
                if (vec->size() == 3) {
                  TypeMatcher matcher{in};
                  return matcher(ctx, vec->type());
                }
              }
              return false;
            },
            // TypeBuilder
            [=](const Context& ctx) {
              TypeMatcher builder{in};
              auto* el = builder(ctx);
              return ctx.ty.Get<type::Vector>(el, 3);
            }};
  }

  template <typename T>
  TypeMatcherBuilder vec4(const T& in) {
    return {// TypeMatcher
            [=](const Context& ctx, type::Type* ty) {
              if (auto* vec = ty->As<type::Vector>()) {
                if (vec->size() == 4) {
                  TypeMatcher matcher{in};
                  return matcher(ctx, vec->type());
                }
              }
              return false;
            },
            // TypeBuilder
            [=](const Context& ctx) {
              TypeMatcher builder{in};
              auto* el = builder(ctx);
              return ctx.ty.Get<type::Vector>(el, 4);
            }};
  }
};

void IntrinsicTable::Register() {
  using I = semantic::IntrinsicType;

  // clang-format off
  //       name              T0           return     args
  Register(I::kAbs,                       f32,       {f32});
  Register(I::kAbs,         {vecN(f32)},  T0,        {T0});
  Register(I::kAcos,                      f32,       {f32});
  Register(I::kAcos,        {vecN(f32)},  T0,        {T0});
  Register(I::kAsin,                      f32,       {f32});
  Register(I::kAsin,        {vecN(f32)},  T0,        {T0});
  Register(I::kAtan,                      f32,       {f32});
  Register(I::kAtan,        {vecN(f32)},  T0,        {T0});
  Register(I::kAtan2,                     f32,       {f32, f32});
  Register(I::kAtan2,       {vecN(f32)},  T0,        {T0, T0});
  Register(I::kCeil,                      f32,       {f32});
  Register(I::kCeil,        {vecN(f32)},  T0,        {T0});
  Register(I::kClamp,                     f32,       {f32, f32, f32});
  Register(I::kClamp,       {vecN(f32)},  T0,        {T0, T0, T0});
  Register(I::kCos,                       f32,       {f32});
  Register(I::kCos,         {vecN(f32)},  T0,        {T0});
  Register(I::kCosh,                      f32,       {f32});
  Register(I::kCosh,        {vecN(f32)},  T0,        {T0});
  Register(I::kCross,                     f32,       {f32});
  Register(I::kCross,                     vec3(f32), {vec3(f32)});
  Register(I::kDistance,                  f32,       {f32});
  Register(I::kDistance,    {vecN(f32)},  f32,       {T0, T0});
  Register(I::kExp,                       f32,       {f32});
  Register(I::kExp,         {vecN(f32)},  T0,        {T0});
  Register(I::kExp2,                      f32,       {f32});
  Register(I::kExp2,        {vecN(f32)},  T0,        {T0});
  Register(I::kFaceForward,               f32,       {f32, f32, f32});
  Register(I::kFaceForward, {vecN(f32)},  T0,        {T0, T0, T0});
  Register(I::kFloor,                     f32,       {f32});
  Register(I::kFloor,       {vecN(f32)},  T0,        {T0});
  Register(I::kFma,                       f32,       {f32, f32, f32});
  Register(I::kFma,         {vecN(f32)},  T0,        {T0, T0, T0});
  Register(I::kFract,                     f32,       {f32});
  Register(I::kFract,       {vecN(f32)},  T0,        {T0});
  Register(I::kFrexp,                     f32,       {f32, ptr(iu32)});
  Register(I::kFrexp,                     vec2(f32), {vec2(f32), ptr(vec2(iu32))});
  Register(I::kFrexp,                     vec3(f32), {vec3(f32), ptr(vec3(iu32))});
  Register(I::kFrexp,                     vec4(f32), {vec4(f32), ptr(vec4(iu32))});
  Register(I::kInverseSqrt,               f32,       {f32});
  Register(I::kInverseSqrt, {vecN(f32)},  T0,        {T0});
  Register(I::kLdexp,                     f32,       {f32, iu32});
  Register(I::kLdexp,                     vec2(f32), {vec2(f32), vec2(iu32)});
  Register(I::kLdexp,                     vec3(f32), {vec3(f32), vec3(iu32)});
  Register(I::kLdexp,                     vec4(f32), {vec4(f32), vec4(iu32)});
  Register(I::kLength,                    f32,       {f32});
  Register(I::kLength,                    f32,       {vecN(f32)});
  Register(I::kLog,                       f32,       {f32});
  Register(I::kLog,         {vecN(f32)},  T0,        {T0});
  Register(I::kLog2,                      f32,       {f32});
  Register(I::kLog2,        {vecN(f32)},  T0,        {T0});
  Register(I::kMax,                       f32,       {f32, f32});
  Register(I::kMax,         {vecN(f32)},  T0,        {T0, T0});
  Register(I::kMin,                       f32,       {f32, f32});
  Register(I::kMin,         {vecN(f32)},  T0,        {T0, T0});
  Register(I::kMix,                       f32,       {f32, f32, f32});
  Register(I::kMix,         {vecN(f32)},  T0,        {T0, T0, T0});
  Register(I::kModf,                      f32,       {f32, ptr(f32)});
  Register(I::kModf,        {vecN(f32)},  T0,        {T0, ptr(T0)});
  Register(I::kNormalize,   {vecN(f32)},  T0,        {T0});
  Register(I::kPow,                       f32,       {f32, f32});
  Register(I::kPow,         {vecN(f32)},  T0,        {T0, T0});
  Register(I::kReflect,                   f32,       {f32, f32});
  Register(I::kReflect,     {vecN(f32)},  T0,        {T0, T0});
  Register(I::kRound,                     f32,       {f32});
  Register(I::kRound,       {vecN(f32)},  T0,        {T0});
  Register(I::kSign,                      f32,       {f32});
  Register(I::kSign,        {vecN(f32)},  T0,        {T0});
  Register(I::kSin,                       f32,       {f32});
  Register(I::kSin,         {vecN(f32)},  T0,        {T0});
  Register(I::kSinh,                      f32,       {f32});
  Register(I::kSinh,        {vecN(f32)},  T0,        {T0});
  Register(I::kSmoothStep,                f32,       {f32, f32, f32});
  Register(I::kSmoothStep,  {vecN(f32)},  T0,        {T0, T0, T0});
  Register(I::kSqrt,                      f32,       {f32});
  Register(I::kSqrt,        {vecN(f32)},  T0,        {T0});
  Register(I::kStep,                      f32,       {f32, f32});
  Register(I::kStep,        {vecN(f32)},  T0,        {T0, T0});
  Register(I::kTan,                       f32,       {f32});
  Register(I::kTan,         {vecN(f32)},  T0,        {T0});
  Register(I::kTanh,                      f32,       {f32});
  Register(I::kTanh,        {vecN(f32)},  T0,        {T0});
  Register(I::kTrunc,                     f32,       {f32});
  Register(I::kTrunc,       {vecN(f32)},  T0,        {T0});
  // clang-format on
}

}  // namespace
}  // namespace tint
