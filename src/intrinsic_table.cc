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

#include <algorithm>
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

  struct State {
    type::Type* ty;
    std::vector<type::Type*> open_types;
    std::vector<int> open_ints;
  };

  virtual bool Match(State& state, type::Type* ty) const = 0;
  virtual std::string str() const = 0;
};

class Builder {
 public:
  virtual ~Builder() = default;

  struct State {
    type::Manager& ty_mgr;
    std::vector<type::Type*> const open_types;
  };

  virtual type::Type* Build(State& state) const = 0;
  virtual std::string str() const = 0;
};

template <typename MATCHER_BUILDER, typename T>
using IsMatcherAndBuilder = traits::EnableIf<
    traits::IsTypeOrDerived<MATCHER_BUILDER, Matcher>::value &&
        traits::IsTypeOrDerived<MATCHER_BUILDER, Builder>::value,
    T>;

class OpenTypeMatcherBuilder : public Matcher, public Builder {
 public:
  OpenTypeMatcherBuilder(uint32_t index) : index_(index) {}

  bool Match(Matcher::State& state, type::Type* ty) const override {
    assert(state.open_types.size() >= index_);
    if (state.open_types[index_]) {
      return state.open_types[index_] == ty;
    }
    state.open_types[index_] = ty;
    return true;
  }

  type::Type* Build(Builder::State& state) const override {
    assert(state.open_types.size() >= index_);
    return state.open_types[index_];
  }

  std::string str() const override { return "T"; }

 private:
  uint32_t index_;
};

class AnyMatcher : public Matcher {
 public:
  bool Match(Matcher::State&, type::Type*) const override { return true; }
  std::string str() const override { return "any"; }
};

class BoolMatcherBuilder : public Matcher, public Builder {
 public:
  bool Match(Matcher::State&, type::Type* ty) const override {
    return ty->Is<type::Bool>();
  }
  type::Type* Build(Builder::State& state) const override {
    return state.ty_mgr.Get<type::Bool>();
  }
  std::string str() const override { return "bool"; }
};

class F32MatcherBuilder : public Matcher, public Builder {
 public:
  bool Match(Matcher::State&, type::Type* ty) const override {
    return ty->Is<type::F32>();
  }
  type::Type* Build(Builder::State& state) const override {
    return state.ty_mgr.Get<type::F32>();
  }
  std::string str() const override { return "f32"; }
};

class U32MatcherBuilder : public Matcher, public Builder {
 public:
  bool Match(Matcher::State&, type::Type* ty) const override {
    return ty->Is<type::U32>();
  }
  type::Type* Build(Builder::State& state) const override {
    return state.ty_mgr.Get<type::U32>();
  }
  std::string str() const override { return "u32"; }
};

class I32MatcherBuilder : public Matcher, public Builder {
 public:
  bool Match(Matcher::State&, type::Type* ty) const override {
    return ty->Is<type::I32>();
  }
  type::Type* Build(Builder::State& state) const override {
    return state.ty_mgr.Get<type::I32>();
  }
  std::string str() const override { return "i32"; }
};

class IU32Matcher : public Matcher {
 public:
  bool Match(Matcher::State&, type::Type* ty) const override {
    return ty->Is<type::I32>() || ty->Is<type::U32>();
  }
  std::string str() const override { return "i32 or u32"; }
};

class ScalarMatcher : public Matcher {
 public:
  bool Match(Matcher::State&, type::Type* ty) const override {
    return ty->is_scalar();
  }
  std::string str() const override { return "scalar"; }
};

class VecNMatcher : public Matcher {
 public:
  VecNMatcher(Matcher* element_matcher) : element_matcher_(element_matcher) {}

  bool Match(Matcher::State& state, type::Type* ty) const override {
    if (auto* vec = ty->UnwrapAll()->As<type::Vector>()) {
      return element_matcher_->Match(state, vec->type());
    }
    return false;
  }
  std::string str() const override {
    return "vecN<" + element_matcher_->str() + ">";
  }

 private:
  Matcher* element_matcher_;
};

class VecMatcher : public Matcher {
 public:
  VecMatcher(uint32_t size, Matcher* element_matcher)
      : size_(size), element_matcher_(element_matcher) {}

  bool Match(Matcher::State& state, type::Type* ty) const override {
    if (auto* vec = ty->UnwrapAll()->As<type::Vector>()) {
      if (vec->size() == size_) {
        return element_matcher_->Match(state, vec->type());
      }
    }
    return false;
  }

  std::string str() const override {
    return "vec" + std::to_string(size_) + "<" + element_matcher_->str() + ">";
  }

 private:
  const uint32_t size_;
  Matcher* element_matcher_;
};

class VecBuilder : public Builder {
 public:
  VecBuilder(uint32_t size, Builder* element_builder)
      : size_(size), element_builder_(element_builder) {}

  type::Type* Build(Builder::State& state) const override {
    auto* el = element_builder_->Build(state);
    return state.ty_mgr.Get<type::Vector>(el, size_);
  }

  std::string str() const override {
    return "vec" + std::to_string(size_) + "<" + element_builder_->str() + ">";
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

  bool Match(Matcher::State& state, type::Type* ty) const override {
    if (auto* ptr = ty->As<type::Pointer>()) {
      return element_matcher_->Match(state, ptr->type());
    }
    return false;
  }

  std::string str() const override {
    return "ptr<" + element_matcher_->str() + ">";
  }

 private:
  Matcher* element_matcher_;
};

class Impl : public IntrinsicTable {
 public:
  Impl();

  IntrinsicTable::Result Lookup(
      ProgramBuilder& builder,
      semantic::IntrinsicType type,
      const std::vector<type::Type*>& args) const override;

  struct Entry {
    std::string str() const;
    semantic::Intrinsic* Match(ProgramBuilder& builder,
                               semantic::IntrinsicType type,
                               const std::vector<type::Type*>& args,
                               int& match_score) const;

    semantic::IntrinsicType type;
    Builder* return_type;
    std::vector<Matcher*> open_types;
    std::vector<Matcher*> parameters;
  };

 private:
  BlockAllocator<Matcher> matchers_;
  BlockAllocator<Builder> builders_;

  AnyMatcher any_obj;
  BoolMatcherBuilder bool_obj;
  F32MatcherBuilder f32_obj;
  U32MatcherBuilder u32_obj;
  I32MatcherBuilder i32_obj;
  IU32Matcher iu32_obj;
  ScalarMatcher scalar_obj;
  OpenTypeMatcherBuilder open_type_0_obj{0};

  AnyMatcher* const any = &any_obj;
  BoolMatcherBuilder* const bool_ = &bool_obj;
  F32MatcherBuilder* const f32 = &f32_obj;
  // U32MatcherBuilder* const u32 = &u32_obj;
  // I32MatcherBuilder* const i32 = &i32_obj;
  IU32Matcher* const iu32 = &iu32_obj;
  ScalarMatcher* const scalar = &scalar_obj;
  OpenTypeMatcherBuilder* const T = &open_type_0_obj;
  // OpenTypeMatcherBuilder* const T1 = &T1_obj;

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
  //       name             Open Type     return     args
  Register(I::kAbs,                       f32,       {f32});
  Register(I::kAbs,         {vecN(f32)},  T,         {T});
  Register(I::kAcos,                      f32,       {f32});
  Register(I::kAcos,        {vecN(f32)},  T,         {T});
  Register(I::kAsin,                      f32,       {f32});
  Register(I::kAsin,        {vecN(f32)},  T,         {T});
  Register(I::kAtan,                      f32,       {f32});
  Register(I::kAtan,        {vecN(f32)},  T,         {T});
  Register(I::kAtan2,                     f32,       {f32, f32});
  Register(I::kAtan2,       {vecN(f32)},  T,         {T, T});
  Register(I::kCeil,                      f32,       {f32});
  Register(I::kCeil,        {vecN(f32)},  T,         {T});
  Register(I::kClamp,                     f32,       {f32, f32, f32});
  Register(I::kClamp,       {vecN(f32)},  T,         {T, T, T});
  Register(I::kCos,                       f32,       {f32});
  Register(I::kCos,         {vecN(f32)},  T,         {T});
  Register(I::kCosh,                      f32,       {f32});
  Register(I::kCosh,        {vecN(f32)},  T,         {T});
  Register(I::kCross,                     vec3(f32), {vec3(f32), vec3(f32)});
  Register(I::kDot,         {vecN(f32)},  f32,       {T, T});
  Register(I::kDistance,                  f32,       {f32, f32});
  Register(I::kDistance,    {vecN(f32)},  f32,       {T, T});
  Register(I::kExp,                       f32,       {f32});
  Register(I::kExp,         {vecN(f32)},  T,         {T});
  Register(I::kExp2,                      f32,       {f32});
  Register(I::kExp2,        {vecN(f32)},  T,         {T});
  Register(I::kFaceForward,               f32,       {f32, f32, f32});
  Register(I::kFaceForward, {vecN(f32)},  T,         {T, T, T});
  Register(I::kFloor,                     f32,       {f32});
  Register(I::kFloor,       {vecN(f32)},  T,         {T});
  Register(I::kFma,                       f32,       {f32, f32, f32});
  Register(I::kFma,         {vecN(f32)},  T,         {T, T, T});
  Register(I::kFract,                     f32,       {f32});
  Register(I::kFract,       {vecN(f32)},  T,         {T});
  Register(I::kFrexp,       {iu32},       f32,       {f32, ptr(T)});
  Register(I::kFrexp,       {iu32},       vec2(f32), {vec2(f32), ptr(vec2(T))});
  Register(I::kFrexp,       {iu32},       vec3(f32), {vec3(f32), ptr(vec3(T))});
  Register(I::kFrexp,       {iu32},       vec4(f32), {vec4(f32), ptr(vec4(T))});
  Register(I::kInverseSqrt,               f32,       {f32});
  Register(I::kInverseSqrt, {vecN(f32)},  T,         {T});
  Register(I::kLdexp,       {iu32},       f32,       {f32, T});
  Register(I::kLdexp,       {iu32},       vec2(f32), {vec2(f32), vec2(T)});
  Register(I::kLdexp,       {iu32},       vec3(f32), {vec3(f32), vec3(T)});
  Register(I::kLdexp,       {iu32},       vec4(f32), {vec4(f32), vec4(T)});
  Register(I::kLength,                    f32,       {f32});
  Register(I::kLength,                    f32,       {vecN(f32)});
  Register(I::kLog,                       f32,       {f32});
  Register(I::kLog,         {vecN(f32)},  T,         {T});
  Register(I::kLog2,                      f32,       {f32});
  Register(I::kLog2,        {vecN(f32)},  T,         {T});
  Register(I::kMax,                       f32,       {f32, f32});
  Register(I::kMax,         {vecN(f32)},  T,         {T, T});
  Register(I::kMin,                       f32,       {f32, f32});
  Register(I::kMin,         {vecN(f32)},  T,         {T, T});
  Register(I::kMix,                       f32,       {f32, f32, f32});
  Register(I::kMix,         {vecN(f32)},  T,         {T, T, T});
  Register(I::kModf,                      f32,       {f32, ptr(f32)});
  Register(I::kModf,        {vecN(f32)},  T,         {T, ptr(T)});
  Register(I::kNormalize,   {vecN(f32)},  T,         {T});
  Register(I::kPow,                       f32,       {f32, f32});
  Register(I::kPow,         {vecN(f32)},  T,         {T, T});
  Register(I::kReflect,                   f32,       {f32, f32});
  Register(I::kReflect,     {vecN(f32)},  T,         {T, T});
  Register(I::kRound,                     f32,       {f32});
  Register(I::kRound,       {vecN(f32)},  T,         {T});
  Register(I::kSelect,      {scalar},     T,         {T, T, bool_});
  Register(I::kSelect,      {vec2(any)},  T,         {T, T, vec2(bool_)});
  Register(I::kSelect,      {vec3(any)},  T,         {T, T, vec3(bool_)});
  Register(I::kSelect,      {vec4(any)},  T,         {T, T, vec4(bool_)});
  Register(I::kSign,                      f32,       {f32});
  Register(I::kSign,        {vecN(f32)},  T,         {T});
  Register(I::kSin,                       f32,       {f32});
  Register(I::kSin,         {vecN(f32)},  T,         {T});
  Register(I::kSinh,                      f32,       {f32});
  Register(I::kSinh,        {vecN(f32)},  T,         {T});
  Register(I::kSmoothStep,                f32,       {f32, f32, f32});
  Register(I::kSmoothStep,  {vecN(f32)},  T,         {T, T, T});
  Register(I::kSqrt,                      f32,       {f32});
  Register(I::kSqrt,        {vecN(f32)},  T,         {T});
  Register(I::kStep,                      f32,       {f32, f32});
  Register(I::kStep,        {vecN(f32)},  T,         {T, T});
  Register(I::kTan,                       f32,       {f32});
  Register(I::kTan,         {vecN(f32)},  T,         {T});
  Register(I::kTanh,                      f32,       {f32});
  Register(I::kTanh,        {vecN(f32)},  T,         {T});
  Register(I::kTrunc,                     f32,       {f32});
  Register(I::kTrunc,       {vecN(f32)},  T,         {T});
  // clang-format on
}

std::string Impl::Entry::str() const {
  std::stringstream ss;
  ss << type << "(";
  {
    bool first = true;
    for (auto param : parameters) {
      if (!first) {
        ss << ", ";
      }
      first = false;
      ss << param->str();
    }
  }
  ss << ") -> ";
  ss << return_type->str();

  if (!open_types.empty()) {
    ss << "  where: ";

    for (uint32_t i = 0; i < open_types.size(); i++) {
      if (i > 0) {
        ss << ", ";
      }
      ss << OpenTypeMatcherBuilder(i).str() << " is " << open_types[i]->str();
    }
  }
  return ss.str();
}

// TODO: This really does not belong here. It would be nice if
// type::Type::type_name() returned these strings.
std::string TypeName(type::Type* ty) {
  ty = ty->UnwrapAll();
  if (ty->Is<type::F32>()) {
    return "f32";
  }
  if (ty->Is<type::U32>()) {
    return "u32";
  }
  if (ty->Is<type::I32>()) {
    return "i32";
  }
  if (ty->Is<type::Bool>()) {
    return "bool";
  }
  if (ty->Is<type::Void>()) {
    return "void";
  }
  if (auto* ptr = ty->As<type::Pointer>()) {
    return "ptr<" + TypeName(ptr->type()) + ">";
  }
  if (auto* vec = ty->As<type::Vector>()) {
    return "vec" + std::to_string(vec->size()) + "<" + TypeName(vec->type()) +
           ">";
  }
  if (auto* mat = ty->As<type::Matrix>()) {
    return "mat" + std::to_string(mat->columns()) + "x" +
           std::to_string(mat->rows()) + "<" + TypeName(mat->type()) + ">";
  }
  return ty->type_name();
}

IntrinsicTable::Result Impl::Lookup(
    ProgramBuilder& builder,
    semantic::IntrinsicType type,
    const std::vector<type::Type*>& args) const {
  // A mismatched overload that could be what the user indented to call
  struct Candidate {
    const Entry* entry;
    int score;
  };

  std::vector<Candidate> candidates;

  for (auto& entry : entries_) {
    int match_score = 0;
    if (auto* intrinsic = entry.Match(builder, type, args, match_score)) {
      return Result{intrinsic, ""};
    }
    if (match_score > 0) {
      candidates.emplace_back(Candidate{&entry, match_score});
    }
  }

  std::sort(
      candidates.begin(), candidates.end(),
      [](const Candidate& a, const Candidate& b) { return a.score > b.score; });

  std::stringstream ss;
  ss << "no matching call to " << semantic::str(type) << "(";
  {
    bool first = true;
    for (auto* arg : args) {
      if (!first) {
        ss << ", ";
      }
      first = false;
      ss << TypeName(arg);
    }
  }
  ss << ")" << std::endl;

  if (!candidates.empty()) {
    ss << std::endl;
    ss << candidates.size() << " candidate function"
       << (candidates.size() > 1 ? "s:" : ":") << std::endl;
    for (auto& candidate : candidates) {
      ss << "  " << candidate.entry->str() << std::endl;
    }
  }

  return Result{nullptr, ss.str()};
}

semantic::Intrinsic* Impl::Entry::Match(ProgramBuilder& builder,
                                        semantic::IntrinsicType intrinsic,
                                        const std::vector<type::Type*>& args,
                                        int& match_score) const {
  if (type != intrinsic) {
    return nullptr;
  }
  match_score++;

  if (parameters.size() != args.size()) {
    return nullptr;
  }
  match_score++;

  Matcher::State matcher_state;
  matcher_state.open_types.resize(open_types.size());

  // Check that each of the parameters match. Also populates the open_types.
  bool matched = true;
  for (size_t i = 0; i < args.size(); i++) {
    assert(args[i]);
    auto* arg_ty = args[i]->UnwrapAll();
    if (!parameters[i]->Match(matcher_state, arg_ty->UnwrapPtrIfNeeded())) {
      if (!parameters[i]->Match(matcher_state, arg_ty)) {
        matched = false;
        continue;
      }
    }
    match_score++;
  }
  if (!matched) {
    return nullptr;
  }

  // Check that each of T types match.
  for (size_t i = 0; i < open_types.size(); i++) {
    assert(open_types[i]);
    if (!open_types[i]->Match(matcher_state, matcher_state.open_types[i])) {
      matched = false;
      continue;
    }
    match_score++;
  }
  if (!matched) {
    return nullptr;
  }

  // Overload matched!

  // Build the return type
  Builder::State builder_state{builder.Types(), matcher_state.open_types};
  auto* ret = return_type->Build(builder_state);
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
