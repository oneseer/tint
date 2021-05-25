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
#include <limits>
#include <unordered_map>
#include <utility>

#include "src/program_builder.h"
#include "src/sem/depth_texture_type.h"
#include "src/sem/external_texture_type.h"
#include "src/sem/multisampled_texture_type.h"
#include "src/sem/sampled_texture_type.h"
#include "src/sem/storage_texture_type.h"

namespace tint {
namespace {

class Matchers;
class NumberMatcher;
class TypeMatcher;

/// Current state passed to Match() and Build()
class MatchState {
 public:
  MatchState(ProgramBuilder& b, Matchers const& m) : builder(b), matchers(m) {}

  ProgramBuilder& builder;
  Matchers const& matchers;

  void SetMatcherIndices(uint8_t const* matcher_indices);

  bool CloseType(uint32_t idx, const sem::Type* ty);
  bool CloseNumber(uint32_t idx, uint32_t val);
  const sem::Type* ClosedType(uint32_t idx) const;
  uint32_t ClosedNumber(uint32_t idx) const;
  bool Match(const sem::Type* ty);
  bool Match(uint32_t num);
  const sem::Type* BuildType();
  uint32_t BuildNumber();

 private:
  std::unordered_map<uint32_t, const sem::Type*> closed_types_;
  std::unordered_map<uint32_t, uint32_t> closed_numbers_;
  uint8_t const* matcher_indices_ = nullptr;
};

/// A TypeMatcher the interface used to match an overload parameter, return
/// type, or open type.
class TypeMatcher {
 public:
  /// Destructor
  virtual ~TypeMatcher() = default;

  /// Checks whether the given argument type matches.
  /// Match may add to, or compare against the open types and numbers in state.
  /// @returns true if the argument type is as expected.
  virtual bool Match(MatchState& state, const sem::Type* type) const = 0;

  /// Constructs and returns the expected type
  virtual const sem::Type* Build(MatchState& state) const {
    TINT_UNIMPLEMENTED(state.builder.Diagnostics())
        << "TypeMatcher does not implement Build()";
    return nullptr;
  }

  /// @return a string representation of the matcher. Used for printing error
  /// messages when no overload is found.
  virtual std::string str() const = 0;
};

/// A NumberMatcher the interface used to match an overload's number parameter.
class NumberMatcher {
 public:
  /// Destructor
  virtual ~NumberMatcher() = default;

  /// Checks whether the given argument type matches.
  /// Match may add to, or compare against the open types and numbers in state.
  /// @returns true if the argument type is as expected.
  virtual bool Match(MatchState& state, uint32_t number) const = 0;

  /// Returns the expected number
  virtual uint32_t Build(MatchState& state) const {
    TINT_UNIMPLEMENTED(state.builder.Diagnostics())
        << "NumberMatcher does not implement Build()";
    return 0;
  }

  /// @return a string representation of the matcher. Used for printing error
  /// messages when no overload is found.
  virtual std::string str() const = 0;
};

/// OpenTypeMatcher is a Matcher for an open type.
/// The OpenTypeMatcher will match against any type (so long as it is consistent
/// for the overload)
class OpenTypeMatcher : public TypeMatcher {
 public:
  explicit OpenTypeMatcher(uint8_t index) : index_(index) {}

  bool Match(MatchState& state, const sem::Type* ty) const override {
    return state.CloseType(index_, ty);
  }

  const sem::Type* Build(MatchState& state) const override {
    return state.ClosedType(index_);
  }

  std::string str() const override { return "TODO"; }

 private:
  uint8_t index_;
};

/// OpenNumberMatcher is a Matcher for an open number.
/// The OpenNumberMatcher will match against any number (so long as it is
/// consistent for the overload)
class OpenNumberMatcher : public NumberMatcher {
 public:
  explicit OpenNumberMatcher(uint8_t index) : index_(index) {}

  bool Match(MatchState& state, uint32_t num) const override {
    return state.CloseNumber(index_, num);
  }

  uint32_t Build(MatchState& state) const override {
    return state.ClosedNumber(index_);
  }

  std::string str() const override { return "TODO"; }

 private:
  uint8_t index_;
};

////////////////////////////////////////////////////////////////////////////////
// Binding functions
////////////////////////////////////////////////////////////////////////////////
using TexelFormat = ast::ImageFormat;
using AccessControl = ast::AccessControl::Access;
using StorageClass = ast::StorageClass;
using ParameterUsage = sem::ParameterUsage;

#define JOIN(a, b) a##b

#define DECLARE_BASIC(NAME, SEM)                                         \
  bool JOIN(match_, NAME)(const sem::Type* ty) { return ty->Is<SEM>(); } \
  const SEM* JOIN(build_, NAME)(MatchState & state) {                    \
    return state.builder.create<SEM>();                                  \
  }

DECLARE_BASIC(bool, sem::Bool)
DECLARE_BASIC(f32, sem::F32)
DECLARE_BASIC(i32, sem::I32)
DECLARE_BASIC(u32, sem::U32)

#undef DECLARE_BASIC

bool match_vec(const sem::Type* ty, uint32_t& N, const sem::Type*& T) {
  if (auto* v = ty->As<sem::Vector>()) {
    N = v->size();
    T = v->type();
    return true;
  }
  return false;
}
const sem::Vector* build_vec(MatchState& state,
                             uint32_t N,
                             const sem::Type* el) {
  return state.builder.create<sem::Vector>(el, N);
}
template <int N>
bool match_vec(const sem::Type* ty, const sem::Type*& T) {
  if (auto* v = ty->As<sem::Vector>()) {
    if (v->size() == N) {
      T = v->type();
      return true;
    }
  }
  return false;
}
bool match_vec2(const sem::Type* ty, const sem::Type*& T) {
  return match_vec<2>(ty, T);
}
const sem::Vector* build_vec2(MatchState& state, const sem::Type* T) {
  return build_vec(state, 2, T);
}
bool match_vec3(const sem::Type* ty, const sem::Type*& T) {
  return match_vec<3>(ty, T);
}
const sem::Vector* build_vec3(MatchState& state, const sem::Type* T) {
  return build_vec(state, 3, T);
}
bool match_vec4(const sem::Type* ty, const sem::Type*& T) {
  return match_vec<4>(ty, T);
}
const sem::Vector* build_vec4(MatchState& state, const sem::Type* T) {
  return build_vec(state, 4, T);
}
bool match_mat(const sem::Type* ty,
               uint32_t& M,
               uint32_t& N,
               const sem::Type*& T) {
  if (auto* m = ty->As<sem::Matrix>()) {
    M = m->columns();
    N = m->ColumnType()->size();
    T = m->type();
    return true;
  }
  return false;
}
const sem::Matrix* build_mat(MatchState& state,
                             uint32_t N,
                             uint32_t M,
                             const sem::Type* T) {
  auto* column_type = state.builder.create<sem::Vector>(T, N);
  return state.builder.create<sem::Matrix>(column_type, M);
}
bool match_array(const sem::Type* ty, const sem::Type*& T) {
  if (auto* a = ty->As<sem::Array>()) {
    if (a->Count() == 0) {
      T = a->ElemType();
      return true;
    }
  }
  return false;
}
const sem::Array* build_array(MatchState& state, const sem::Type* el) {
  return state.builder.create<sem::Array>(el,
                                          /* count */ 0,
                                          /* align */ 0,
                                          /* size */ 0,
                                          /* stride */ 0,
                                          /* stride_implicit */ 0);
}

bool match_ptr(const sem::Type* ty, StorageClass& S, const sem::Type*& T) {
  if (auto* p = ty->As<sem::Pointer>()) {
    S = p->StorageClass();
    T = p->StoreType();
    return true;
  }
  return false;
}
const sem::Pointer* build_ptr(MatchState& state,
                              StorageClass S,
                              const sem::Type* T) {
  return state.builder.create<sem::Pointer>(T, S);
}

bool match_sampler(const sem::Type* ty) {
  return ty->Is<sem::Sampler>([](const sem::Sampler* s) {
    return s->kind() == ast::SamplerKind::kSampler;
  });
}
const sem::Sampler* build_sampler(MatchState& state) {
  return state.builder.create<sem::Sampler>(ast::SamplerKind::kSampler);
}
bool match_sampler_comparison(const sem::Type* ty) {
  return ty->Is<sem::Sampler>([](const sem::Sampler* s) {
    return s->kind() == ast::SamplerKind::kComparisonSampler;
  });
}
const sem::Sampler* build_sampler_comparison(MatchState& state) {
  return state.builder.create<sem::Sampler>(
      ast::SamplerKind::kComparisonSampler);
}

bool match_texture(const sem::Type* ty,
                   ast::TextureDimension dim,
                   const sem::Type*& T) {
  if (auto* v = ty->As<sem::SampledTexture>()) {
    if (v->dim() == dim) {
      T = v->type();
      return true;
    }
  }
  return false;
}

#define DECLARE_SAMPLED_TEXTURE(suffix, dim)                  \
  bool JOIN(match_texture_, suffix)(const sem::Type* ty,      \
                                    const sem::Type*& T) {    \
    return match_texture(ty, dim, T);                         \
  }                                                           \
  const sem::SampledTexture* JOIN(build_texture_, suffix)(    \
      MatchState & state, const sem::Type* T) {               \
    return state.builder.create<sem::SampledTexture>(dim, T); \
  }

DECLARE_SAMPLED_TEXTURE(1d, ast::TextureDimension::k1d)
DECLARE_SAMPLED_TEXTURE(2d, ast::TextureDimension::k2d)
DECLARE_SAMPLED_TEXTURE(2d_array, ast::TextureDimension::k2dArray)
DECLARE_SAMPLED_TEXTURE(3d, ast::TextureDimension::k3d)
DECLARE_SAMPLED_TEXTURE(cube, ast::TextureDimension::kCube)
DECLARE_SAMPLED_TEXTURE(cube_array, ast::TextureDimension::kCubeArray)
#undef DECLARE_SAMPLED_TEXTURE

bool match_texture_multisampled(const sem::Type* ty,
                                ast::TextureDimension dim,
                                const sem::Type*& T) {
  if (auto* v = ty->As<sem::MultisampledTexture>()) {
    if (v->dim() == dim) {
      T = v->type();
      return true;
    }
  }
  return false;
}

#define DECLARE_MULTISAMPLED_TEXTURE(suffix, dim)                            \
  bool JOIN(match_texture_multisampled_, suffix)(const sem::Type* ty,        \
                                                 const sem::Type*& T) {      \
    return match_texture_multisampled(ty, dim, T);                           \
  }                                                                          \
  const sem::MultisampledTexture* JOIN(build_texture_multisampled_, suffix)( \
      MatchState & state, const sem::Type* T) {                              \
    return state.builder.create<sem::MultisampledTexture>(dim, T);           \
  }

DECLARE_MULTISAMPLED_TEXTURE(2d, ast::TextureDimension::k2d)
#undef DECLARE_MULTISAMPLED_TEXTURE

bool match_texture_depth(const sem::Type* ty, ast::TextureDimension dim) {
  return ty->Is<sem::DepthTexture>([&](auto t) { return t->dim() == dim; });
}

#define DECLARE_DEPTH_TEXTURE(suffix, dim)                       \
  bool JOIN(match_texture_depth_, suffix)(const sem::Type* ty) { \
    return match_texture_depth(ty, dim);                         \
  }                                                              \
  const sem::DepthTexture* JOIN(build_texture_depth_,            \
                                suffix)(MatchState & state) {    \
    return state.builder.create<sem::DepthTexture>(dim);         \
  }

DECLARE_DEPTH_TEXTURE(2d, ast::TextureDimension::k2d)
DECLARE_DEPTH_TEXTURE(2d_array, ast::TextureDimension::k2dArray)
DECLARE_DEPTH_TEXTURE(cube, ast::TextureDimension::kCube)
DECLARE_DEPTH_TEXTURE(cube_array, ast::TextureDimension::kCubeArray)
#undef DECLARE_DEPTH_TEXTURE

bool match_texture_storage(const sem::Type* ty,
                           ast::TextureDimension dim,
                           TexelFormat& F,
                           AccessControl& A) {
  if (auto* v = ty->As<sem::StorageTexture>()) {
    if (v->dim() == dim) {
      F = v->image_format();
      A = v->access_control();
      return true;
    }
  }
  return false;
}

#define DECLARE_STORAGE_TEXTURE(suffix, dim)                             \
  bool JOIN(match_texture_storage_, suffix)(                             \
      const sem::Type* ty, TexelFormat& F, AccessControl& A) {           \
    return match_texture_storage(ty, dim, F, A);                         \
  }                                                                      \
  const sem::StorageTexture* JOIN(build_texture_storage_, suffix)(       \
      MatchState & state, TexelFormat F, AccessControl A) {              \
    auto* T = sem::StorageTexture::SubtypeFor(F, state.builder.Types()); \
    return state.builder.create<sem::StorageTexture>(dim, F, A, T);      \
  }

DECLARE_STORAGE_TEXTURE(1d, ast::TextureDimension::k1d)
DECLARE_STORAGE_TEXTURE(2d, ast::TextureDimension::k2d)
DECLARE_STORAGE_TEXTURE(2d_array, ast::TextureDimension::k2dArray)
DECLARE_STORAGE_TEXTURE(3d, ast::TextureDimension::k3d)
#undef DECLARE_STORAGE_TEXTURE

bool match_texture_external(const sem::Type* ty) {
  return ty->Is<sem::ExternalTexture>();
}
const sem::ExternalTexture* build_texture_external(MatchState& state) {
  return state.builder.create<sem::ExternalTexture>();
}

#include "intrinsic_table.inl"

/// Impl is the private implementation of the IntrinsicTable interface.
class Impl : public IntrinsicTable {
 public:
  Impl();

  const sem::Intrinsic* Lookup(ProgramBuilder& builder,
                               sem::IntrinsicType type,
                               const std::vector<const sem::Type*>& args,
                               const Source& source) const override;
};

Impl::Impl() {
  // Intrinsic overloads are registered with a call to the Register().
  //
  // The best way to explain Register() and the lookup process is by example.
  //
  // Let's begin with a simple overload declaration:
  //
  //   Register(I::kIsInf, bool_, {f32});
  //
  //   I     - is an alias to sem::IntrinsicType.
  //           I::kIsInf is shorthand for sem::IntrinsicType::kIsInf.
  //   bool_ - is a pointer to a pre-constructed BoolBuilder which matches and
  //           builds sem::Bool types.
  //   {f32} - is the list of parameter Builders for the overload.
  //           Builders are a type of Matcher that can also build the the type.
  //           All Builders are Matchers, not all Matchers are Builders.
  //   f32     is a pointer to a pre-constructed F32Builder which matches and
  //           builds sem::F32 types.
  //
  // This call registers the overload for the `isInf(f32) -> bool` intrinsic.
  //
  // Let's now see the process of Overload::Match() when passed a single f32
  // argument:
  //
  //   (1) Overload::Match() begins by attempting to match the argument types
  //       from left to right.
  //       F32Builder::Match() is called with the sem::F32 argument type.
  //       F32Builder (only) matches the sem::F32 type, so F32Builder::Match()
  //       returns true.
  //   (2) All the parameters have had their Matcher::Match() methods return
  //       true, there are no open-types (more about these later), so the
  //       overload has matched.
  //   (3) The sem::Intrinsic now needs to be built, so we begin by
  //       building the overload's parameter types (these may not exactly match
  //       the argument types). Build() is called for each parameter Builder,
  //       returning the parameter type.
  //   (4) Finally, Builder::Build() is called for the return_type, and the
  //       sem::Intrinsic is constructed and returned.
  //       Job done.
  //
  // Overload resolution also supports basic pattern matching through the use of
  // open-types and open-numbers.
  //
  // OpenBuilder is a Matcher that matches a single open-type.
  //
  // An 'open-type' can be thought as a template type that is determined by the
  // arguments to the intrinsic.
  //
  // At the beginning of Overload::Match(), all open-types are undefined.
  // Open-types are closed (pinned to a fixed type) on the first attempt to
  // match against that open-type (e.g. via OpenBuilder::Match()).
  // Once open-types are closed, they remain that type, and
  // OpenBuilder::Match() will only ever return true if the queried type
  // matches the closed type.
  //
  // To better understand, let's consider the following hypothetical overload
  // declaration:
  //
  //    Register(I::kFoo, T, {T, T}, {OpenType::T, scalar});
  //
  //    T                  - is the matcher for the open-type OpenType::T.
  //    scalar             - is a pointer to a pre-constructed ScalarMatcher
  //                         which matches scalar types (f32, i32, u32, bool).
  // {OpenType::T, scalar} - is a constraint on the open-type OpenType::T that
  //                         it needs to resolve to a scalar.
  //
  // This call to Register() declares the foo intrinsic which accepts the
  // identical scalar type for both arguments, and returns that scalar type.
  //
  // The process for resolving this overload is as follows:
  //
  //   (1) Overload::Match() begins by attempting to match the argument types
  //       from left to right.
  //       OpenBuilder::Match() is called for the first parameter, being
  //       passed the type of the first argument.
  //       The OpenType::T has not been closed yet, so the OpenType::T is closed
  //       as the type of the first argument.
  //       There's no verification that the T type is a scalar at this stage.
  //   (2) OpenBuilder::Match() is called again for the second parameter
  //       with the type of the second argument.
  //       As the OpenType::T is now closed, the argument type is compared
  //       against the value of the closed-type of OpenType::T.
  //       OpenBuilder::Match() returns true if these type match, otherwise
  //       false and the overload match fails.
  //   (3) If all the parameters have had their Matcher::Match() methods return
  //       true, then the open-type constraints need to be checked next.
  //       The Matcher::Match() is called for each closed type. If any return
  //       false then the overload match fails.
  //   (4) Overload::Match() now needs to build and return the output
  //       sem::Intrinsic holding the matched overload signature.
  //   (5) The parameter types are built by calling OpenBuilder::Build().
  //       This simply returns the closed type.
  //   (6) OpenBuilder::Build() is called again for the return_type, and the
  //       sem::Intrinsic is constructed and returned.
  //       Job done.
  //
  // Open-numbers are very similar to open-types, except they match against
  // integers instead of types. The rules for open-numbers are almost identical
  // to open-types, except open-numbers do not support constraints.
  //
  // vecN(f32) is an example of a Matcher that uses open-numbers.
  // vecN() constructs a OpenSizeVecBuilder that will match a vector of size
  // OpenNumber::N and of element type f32. As vecN() always uses the
  // OpenNumber::N, using vecN() multiple times in the same overload signature
  // will ensure that the vector size is identical for all vector types.
  //
  // Some Matcher implementations accept other Matchers for matching sub-types.
  // Consider:
  //
  //   Register(I::kClamp, vecN(T), {vecN(T), vecN(T), vecN(T)},
  //           {OpenType::T, fiu32});
  //
  // vecN(T) is a OpenSizeVecBuilder that matches a vector of size OpenNumber::N
  // and of element type OpenType::T, where T must be either a f32, i32, or u32.
}

/// @returns a human readable string representation of the overload
/*
std::string str(const Impl::Overload& overload) {
  std::stringstream ss;
  ss << overload.type << "(";
  {
    bool first = true;
    for (auto param : overload.parameters) {
      if (!first) {
        ss << ", ";
      }
      first = false;
      if (param.usage != sem::ParameterUsage::kNone) {
        ss << sem::str(param.usage) << " : ";
      }
      ss << param.matcher->str();
    }
  }
  ss << ") -> ";
  ss << overload.return_type->str();

  if (!overload.open_type_matchers.empty()) {
    ss << "  where: ";

    for (uint32_t i = 0; i < static_cast<uint32_t>(OpenType::Count); i++) {
      auto open_type = static_cast<OpenType>(i);
      auto it = overload.open_type_matchers.find(open_type);
      if (it != overload.open_type_matchers.end()) {
        if (i > 0) {
          ss << ", ";
        }
        ss << tint::str(open_type) << " is " << it->second->str();
      }
    }
  }
  return ss.str();
}

/// @return a string representing a call to an intrinsic with the given argument
/// types.
std::string CallSignature(ProgramBuilder& builder,
                          sem::IntrinsicType type,
                          const std::vector<const sem::Type*>& args) {
  std::stringstream ss;
  ss << sem::str(type) << "(";
  {
    bool first = true;
    for (auto* arg : args) {
      if (!first) {
        ss << ", ";
      }
      first = false;
      ss << arg->UnwrapRef()->FriendlyName(builder.Symbols());
    }
  }
  ss << ")";

  return ss.str();
}

const sem::Intrinsic* Impl::Lookup(ProgramBuilder& builder,
                                    sem::IntrinsicType type,
                                    const std::vector<const sem::Type*>& args,
                                    const Source& source) const {
  diag::List diagnostics;
  // Candidate holds information about a mismatched overload that could be what
  // the user intended to call.
  struct Candidate {
    const Overload* overload;
    int score;
  };

  // The list of failed matches that had promise.
  std::vector<Candidate> candidates;

  // TODO(bclayton) Sort overloads_, or place them into a map keyed by intrinsic
  // type. This is horribly inefficient.
  for (auto& overload : overloads_) {
    int match_score = 0;
    if (auto* intrinsic =
            overload.Match(builder, type, args, diagnostics, match_score)) {
      return Result{intrinsic, {}};  // Match found
    }
    if (match_score > 0) {
      candidates.emplace_back(Candidate{&overload, match_score});
    }
  }

  // Sort the candidates with the most promising first
  std::stable_sort(
      candidates.begin(), candidates.end(),
      [](const Candidate& a, const Candidate& b) { return a.score > b.score; });

  // Generate an error message
  std::stringstream ss;
  ss << "no matching call to " << CallSignature(builder, type, args)
     << std::endl;
  if (!candidates.empty()) {
    ss << std::endl;
    ss << candidates.size() << " candidate function"
       << (candidates.size() > 1 ? "s:" : ":") << std::endl;
    for (auto& candidate : candidates) {
      ss << "  " << str(*candidate.overload) << std::endl;
    }
  }
  diagnostics.add_error(ss.str(), source);

  return Result{nullptr, std::move(diagnostics)};
}

sem::Intrinsic* Impl::Overload::Match(ProgramBuilder& builder,
                                      sem::IntrinsicType intrinsic,
                                      const std::vector<const sem::Type*>& args,
                                      diag::List& diagnostics,
                                      int& match_score) const {
  if (type != intrinsic) {
    match_score = std::numeric_limits<int>::min();
    return nullptr;  // Incorrect function
  }

  // Penalize argument <-> parameter count mismatches
  match_score = 1000;
  match_score -= std::max(parameters.size(), args.size()) -
                 std::min(parameters.size(), args.size());

  bool matched = parameters.size() == args.size();

  MatchState matcher_state;

  // Check that each of the parameters match.
  // This stage also populates the closed_types and closed_numbers.
  auto count = std::min(parameters.size(), args.size());
  for (size_t i = 0; i < count; i++) {
    if (!args[i]) {
      TINT_ICE(diagnostics) << "args[" << i << "] is nullptr";
      return nullptr;
    }

    auto* arg_ty = args[i]->UnwrapRef();
    if (parameters[i].matcher->Match(matcher_state, arg_ty)) {
      // A correct parameter match is scored higher than number of parameters to
      // arguments.
      match_score += 2;
    } else {
      matched = false;
    }
  }
  if (!matched) {
    return nullptr;
  }

  // If any of the open-types are constrained, check that they match.
  for (auto matcher_it : open_type_matchers) {
    OpenType open_type = matcher_it.first;
    auto* matcher = matcher_it.second;
    auto type_it = matcher_state.closed_types.find(open_type);
    if (type_it == matcher_state.closed_types.end()) {
      // We have an overload that claims to have matched, but didn't actually
      // resolve the open type. This is a bug that needs fixing.
      TINT_ICE(diagnostics)
          << "IntrinsicTable overload matched for "
          << CallSignature(builder, intrinsic, args)
          << ", but didn't resolve the open type " << str(open_type);
      return nullptr;
    }
    auto* resolved_type = type_it->second;
    if (resolved_type == nullptr) {
      // We have an overload that claims to have matched, but has a nullptr
      // resolved open type. This is a bug that needs fixing.
      TINT_ICE(diagnostics)
          << "IntrinsicTable overload matched for "
          << CallSignature(builder, intrinsic, args) << ", but open type "
          << str(open_type) << " is nullptr";
      return nullptr;
    }
    if (!matcher->Match(matcher_state, resolved_type)) {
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
  MatchState builder_state{builder.Types(), matcher_state.closed_types,
                           matcher_state.closed_numbers};
  auto* ret = return_type->Build(builder_state);
  if (!ret) {
    TINT_ICE(diagnostics) << "Build() did not return a type";
    return nullptr;
  }

  // Build the semantic parameters
  sem::ParameterList params;
  params.reserve(parameters.size());
  for (size_t i = 0; i < args.size(); i++) {
    auto& parameter = parameters[i];
    auto* ty = parameter.matcher->Build(builder_state);
    params.emplace_back(
        sem::Parameter{const_cast<sem::Type*>(ty), parameter.usage});
  }

  return builder.create<sem::Intrinsic>(intrinsic, const_cast<sem::Type*>(ret),
                                        params);
}
*/

const sem::Intrinsic* Impl::Lookup(ProgramBuilder& builder,
                                   sem::IntrinsicType type,
                                   const std::vector<const sem::Type*>& args,
                                   const Source& source) const {
  Matchers matchers;

  auto& intrinsic = kIntrinsics[static_cast<uint32_t>(type)];
  for (uint32_t o = 0; o < intrinsic.num_overloads; o++) {
    MatchState state(builder, matchers);

    auto& overload = intrinsic.overloads[o];
    bool overload_matched = true;
    if (args.size() != overload.num_parameters) {
      overload_matched = false;
    }
    uint8_t num_params =
        std::min(overload.num_parameters, static_cast<uint8_t>(args.size()));
    for (uint32_t p = 0; p < num_params; p++) {
      state.SetMatcherIndices(overload.parameters[p].matcher_indices);
      if (!state.Match(args[p]->UnwrapRef())) {
        overload_matched = false;
        break;
      }
    }
    if (overload_matched) {
      // Check all open types matched
      for (uint32_t ot = 0; ot < overload.num_open_types; ot++) {
        auto& open_type = overload.open_types[ot];
        if (open_type.matcher_index != kNoMatcher) {
          state.SetMatcherIndices(&open_type.matcher_index);
          if (!state.Match(state.ClosedType(ot))) {
            overload_matched = false;
            break;
          }
        }
      }
    }
    if (overload_matched) {
      // Build the return type
      sem::Type* return_type = nullptr;
      if (overload.return_matcher_indices) {
        state.SetMatcherIndices(overload.return_matcher_indices);
        return_type = const_cast<sem::Type*>(state.BuildType());
        if (!return_type) {
          return nullptr;
        }
      } else {
        return_type = builder.create<sem::Void>();
      }
      sem::ParameterList parameters;
      for (uint32_t p = 0; p < overload.num_parameters; p++) {
        auto& parameter = overload.parameters[p];
        state.SetMatcherIndices(parameter.matcher_indices);
        auto* parameter_type = const_cast<sem::Type*>(state.BuildType());
        if (!parameter_type) {
          return nullptr;
        }
        parameters.emplace_back(
            sem::Parameter{parameter_type, parameter.usage});
      }

      return builder.create<sem::Intrinsic>(type, return_type,
                                            std::move(parameters));
    }
  }
  builder.Diagnostics().add_error(
      "no matching call to " + std::string(sem::str(type)), source);
  return nullptr;
}

void MatchState::SetMatcherIndices(uint8_t const* matcher_indices) {
  matcher_indices_ = matcher_indices;
}

bool MatchState::CloseType(uint32_t idx, const sem::Type* ty) {
  auto res = closed_types_.emplace(idx, ty);
  return res.second || res.first->second == ty;
}

bool MatchState::CloseNumber(uint32_t idx, uint32_t val) {
  auto res = closed_numbers_.emplace(idx, val);
  return res.second || res.first->second == val;
}

const sem::Type* MatchState::ClosedType(uint32_t idx) const {
  auto it = closed_types_.find(idx);
  if (it == closed_types_.end()) {
    TINT_ICE(builder.Diagnostics())
        << "type with index " << idx << " is not closed";
    return nullptr;
  }
  TINT_ASSERT(it != closed_types_.end());
  return it->second;
}

uint32_t MatchState::ClosedNumber(uint32_t idx) const {
  auto it = closed_numbers_.find(idx);
  if (it == closed_numbers_.end()) {
    TINT_ICE(builder.Diagnostics())
        << "number with index " << idx << " is not closed";
    return 0;
  }
  return it->second;
}

bool MatchState::Match(const sem::Type* ty) {
  uint8_t matcher_index = *matcher_indices_++;
  auto* matcher = matchers.type[matcher_index];
  return matcher->Match(*this, ty);
}

bool MatchState::Match(uint32_t num) {
  uint8_t matcher_index = *matcher_indices_++;
  auto* matcher = matchers.number[matcher_index];
  return matcher->Match(*this, num);
}

const sem::Type* MatchState::BuildType() {
  uint8_t matcher_index = *matcher_indices_++;
  auto* matcher = matchers.type[matcher_index];
  return matcher->Build(*this);
}

uint32_t MatchState::BuildNumber() {
  uint8_t matcher_index = *matcher_indices_++;
  auto* matcher = matchers.number[matcher_index];
  return matcher->Build(*this);
}

}  // namespace

std::unique_ptr<IntrinsicTable> IntrinsicTable::Create() {
  return std::make_unique<Impl>();
}

IntrinsicTable::~IntrinsicTable() = default;

}  // namespace tint
