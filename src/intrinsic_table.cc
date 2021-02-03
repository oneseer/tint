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

#include "src/intrinsic_table.h"

#include <unordered_set>

#include "src/block_allocator.h"
#include "src/program_builder.h"
#include "src/semantic/intrinsic.h"
#include "src/type/f32_type.h"

namespace tint {
namespace {

class Matcher {
 public:
  virtual ~Matcher() = default;

  virtual bool Match(type::Type* ty,
                     std::vector<type::Type*>& t_types) const = 0;
};

class Builder {
 public:
  virtual ~Builder() = default;

  virtual type::Type* Build(type::Manager& ty_mgr,
                            const std::vector<type::Type*>& t_types) const = 0;
};

template <typename MATCHER_BUILDER, typename T>
using IsMatcherAndBuilder = traits::EnableIf<
    traits::IsTypeOrDerived<MATCHER_BUILDER, Matcher>::value &&
        traits::IsTypeOrDerived<MATCHER_BUILDER, Builder>::value,
    T>;

class TMatcherBuilder : public Matcher, public Builder {
 public:
  TMatcherBuilder(uint32_t index) : index_(index) {}

  bool Match(type::Type* ty, std::vector<type::Type*>& t_types) const override {
    assert(t_types.size() >= index_);
    if (t_types[index_]) {
      return t_types[index_] == ty;
    }
    t_types[index_] = ty;
    return true;
  }

  type::Type* Build(type::Manager&,
                    const std::vector<type::Type*>& t_types) const override {
    assert(t_types.size() >= index_);
    return t_types[index_];
  }

 private:
  uint32_t index_;
};

class AnyMatcher : public Matcher {
 public:
  bool Match(type::Type*, std::vector<type::Type*>&) const override {
    return true;
  }
};

class BoolMatcherBuilder : public Matcher, public Builder {
 public:
  bool Match(type::Type* ty, std::vector<type::Type*>&) const override {
    return ty->Is<type::Bool>();
  }
  type::Type* Build(type::Manager& ty_mgr,
                    const std::vector<type::Type*>&) const override {
    return ty_mgr.Get<type::Bool>();
  }
};

class F32MatcherBuilder : public Matcher, public Builder {
 public:
  bool Match(type::Type* ty, std::vector<type::Type*>&) const override {
    return ty->Is<type::F32>();
  }
  type::Type* Build(type::Manager& ty_mgr,
                    const std::vector<type::Type*>&) const override {
    return ty_mgr.Get<type::F32>();
  }
};

class U32MatcherBuilder : public Matcher, public Builder {
 public:
  bool Match(type::Type* ty, std::vector<type::Type*>&) const override {
    return ty->Is<type::U32>();
  }
  type::Type* Build(type::Manager& ty_mgr,
                    const std::vector<type::Type*>&) const override {
    return ty_mgr.Get<type::U32>();
  }
};

class I32MatcherBuilder : public Matcher, public Builder {
 public:
  bool Match(type::Type* ty, std::vector<type::Type*>&) const override {
    return ty->Is<type::I32>();
  }
  type::Type* Build(type::Manager& ty_mgr,
                    const std::vector<type::Type*>&) const override {
    return ty_mgr.Get<type::I32>();
  }
};

class IU32Matcher : public Matcher {
 public:
  bool Match(type::Type* ty, std::vector<type::Type*>&) const override {
    return ty->Is<type::I32>() || ty->Is<type::U32>();
  }
};

class ScalarMatcher : public Matcher {
 public:
  bool Match(type::Type* ty, std::vector<type::Type*>&) const override {
    return ty->is_scalar();
  }
};

class VecNMatcher : public Matcher {
 public:
  VecNMatcher(Matcher* element_matcher) : element_matcher_(element_matcher) {}

  bool Match(type::Type* ty, std::vector<type::Type*>& t_types) const override {
    if (auto* vec = ty->As<type::Vector>()) {
      return element_matcher_->Match(vec->type(), t_types);
    }
    return false;
  }

 private:
  Matcher* element_matcher_;
};

class VecMatcher : public Matcher {
 public:
  VecMatcher(uint32_t size, Matcher* element_matcher)
      : size_(size), element_matcher_(element_matcher) {}

  bool Match(type::Type* ty, std::vector<type::Type*>& t_types) const override {
    if (auto* vec = ty->As<type::Vector>()) {
      if (vec->size() == size_) {
        return element_matcher_->Match(vec->type(), t_types);
      }
    }
    return false;
  }

 private:
  const uint32_t size_;
  Matcher* element_matcher_;
};

class VecBuilder : public Builder {
 public:
  VecBuilder(uint32_t size, Builder* element_builder)
      : size_(size), element_builder_(element_builder) {}

  type::Type* Build(type::Manager& ty_mgr,
                    const std::vector<type::Type*>& t_types) const override {
    auto* el = element_builder_->Build(ty_mgr, t_types);
    return ty_mgr.Get<type::Vector>(el, size_);
  }

 private:
  const uint32_t size_;
  Builder* element_builder_;
};

class VecBuilderMatcher : public VecMatcher, public VecBuilder {
 public:
  template <typename T>
  VecBuilderMatcher(uint32_t size, T* element_builder_matcher)
      : VecMatcher(size, element_builder_matcher),
        VecBuilder(size, element_builder_matcher) {}
};

class PtrMatcher : public Matcher {
 public:
  PtrMatcher(Matcher* element_matcher) : element_matcher_(element_matcher) {}

  bool Match(type::Type* ty, std::vector<type::Type*>& t_types) const override {
    if (auto* ptr = ty->As<type::Pointer>()) {
      return element_matcher_->Match(ptr->type(), t_types);
    }
    return false;
  }

 private:
  Matcher* element_matcher_;
};

/*
class PtrBuilder : public Builder {
 public:
  PtrBuilder(Builder* element_builder) : element_builder_(element_builder) {}

  type::Type* Build(type::Manager& ty_mgr,
                    const std::vector<type::Type*>& t_types) const override {
    auto* el = element_builder_->Build(ty_mgr, t_types);
    return ty_mgr.Get<type::Pointer>(el, ast::StorageClass::kNone);
  }

 private:
  Builder* element_builder_;
};

class PtrBuilderMatcher : public PtrMatcher, public PtrBuilder {
  template <typename T>
  PtrBuilderMatcher(const T& element_builder_matcher)
      : PtrMatcher(element_builder_matcher),
        PtrBuilder(element_builder_matcher) {}
};
*/

class Impl : public IntrinsicTable {
 public:
  Impl();

  semantic::Intrinsic* Lookup(
      ProgramBuilder& builder,
      semantic::IntrinsicType type,
      const std::vector<type::Type*>& args) const override;

 private:
  struct Entry {
    semantic::Intrinsic* Match(ProgramBuilder& builder,
                               semantic::IntrinsicType type,
                               const std::vector<type::Type*>& args) const;

    semantic::IntrinsicType type;
    Builder* return_type;
    std::vector<Matcher*> open_types;
    std::vector<Matcher*> parameters;
  };

  BlockAllocator<Matcher> matchers_;
  BlockAllocator<Builder> builders_;

  AnyMatcher any_obj;
  BoolMatcherBuilder bool_obj;
  F32MatcherBuilder f32_obj;
  U32MatcherBuilder u32_obj;
  I32MatcherBuilder i32_obj;
  IU32Matcher iu32_obj;
  ScalarMatcher scalar_obj;
  TMatcherBuilder T0_obj{0};
  TMatcherBuilder T1_obj{1};

  AnyMatcher* const any = &any_obj;
  BoolMatcherBuilder* const bool_ = &bool_obj;
  F32MatcherBuilder* const f32 = &f32_obj;
  // U32MatcherBuilder* const u32 = &u32_obj;
  // I32MatcherBuilder* const i32 = &i32_obj;
  IU32Matcher* const iu32 = &iu32_obj;
  ScalarMatcher* const scalar = &scalar_obj;
  TMatcherBuilder* const T0 = &T0_obj;
  // TMatcherBuilder* const T1 = &T1_obj;

  // TODO: Sort by type, or array these by IntrinsicType
  std::vector<Entry> entries_;

  PtrMatcher* ptr(Matcher* element_matcher) {
    // TODO: de-duplicate these
    return matchers_.Create<PtrMatcher>(element_matcher);
  }

  VecNMatcher* vecN(Matcher* element_matcher) {
    // TODO: de-duplicate these
    return matchers_.Create<VecNMatcher>(element_matcher);
  }

  VecMatcher* vec(uint32_t size, Matcher* element_matcher) {
    // TODO: de-duplicate these
    return matchers_.Create<VecMatcher>(size, element_matcher);
  }

  // VecBuilder* vec(uint32_t size, Builder* element_builder) {
  //   // TODO: de-duplicate these
  //   return builders_.Create<VecBuilder>(size, element_builder);
  // }

  template <typename T>
  IsMatcherAndBuilder<T, VecBuilderMatcher*> vec(uint32_t size,
                                                 T* element_matcher_builder) {
    // TODO: de-duplicate these
    return builders_.Create<VecBuilderMatcher>(size, element_matcher_builder);
  }

  template <typename T>
  auto vec2(T* in) {
    return vec(2, in);
  }

  template <typename T>
  auto vec3(T* in) {
    return vec(3, in);
  }

  template <typename T>
  auto vec4(T* in) {
    return vec(4, in);
  }

  void Register(semantic::IntrinsicType type,
                Builder* return_type,
                std::vector<Matcher*> parameters) {
    Register(type, {}, return_type, parameters);
  }

  void Register(semantic::IntrinsicType type,
                std::vector<Matcher*> open_types,
                Builder* return_type,
                std::vector<Matcher*> parameters) {
    Entry entry{type, return_type, std::move(open_types),
                std::move(parameters)};

    entries_.emplace_back(entry);
  }
};

Impl::Impl() {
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
  Register(I::kDot,         {vecN(f32)},  f32,       {T0, T0});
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
  Register(I::kSelect,      {vecN(any)},  T0,        {T0, T0, bool_});
  Register(I::kSelect,      {scalar},     T0,        {T0, T0, bool_});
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

semantic::Intrinsic* Impl::Lookup(ProgramBuilder& builder,
                                  semantic::IntrinsicType type,
                                  const std::vector<type::Type*>& args) const {
  for (auto& entry : entries_) {
    if (auto* intrinsic = entry.Match(builder, type, args)) {
      return intrinsic;
    }
  }
  return nullptr;
}

semantic::Intrinsic* Impl::Entry::Match(
    ProgramBuilder& builder,
    semantic::IntrinsicType intrinsic,
    const std::vector<type::Type*>& args) const {
  if (type != intrinsic) {
    return nullptr;
  }
  if (parameters.size() != args.size()) {
    return nullptr;
  }

  std::vector<type::Type*> t_types;
  t_types.resize(open_types.size());

  // Check that each of the parameters match. Also populates the t_types.
  for (size_t i = 0; i < args.size(); i++) {
    assert(args[i]);
    if (!parameters[i]->Match(args[i], t_types)) {
      return nullptr;
    }
  }

  // Check that each of T types match.
  for (size_t i = 0; i < t_types.size(); i++) {
    assert(open_types[i]);
    if (!open_types[i]->Match(t_types[i], t_types)) {
      return nullptr;
    }
  }

  // Build the return type
  auto* ret = return_type->Build(builder.Types(), t_types);
  assert(ret);

  // Populate the semantic parameters
  semantic::Parameters params;
  params.reserve(parameters.size());
  for (size_t i = 0; i < args.size(); i++) {
    params.emplace_back(semantic::Parameter{args[i]});
  }

  return builder.create<semantic::Intrinsic>(intrinsic, ret, params);
}

}  // namespace

std::unique_ptr<IntrinsicTable> IntrinsicTable::Create() {
  return std::make_unique<Impl>();
}

IntrinsicTable::~IntrinsicTable() = default;

}  // namespace tint
