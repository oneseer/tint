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

#ifndef SRC_READER_SPIRV_PARSER_TYPE_H_
#define SRC_READER_SPIRV_PARSER_TYPE_H_

#include <memory>

#include "src/ast/access_control.h"
#include "src/ast/sampler.h"
#include "src/ast/storage_class.h"
#include "src/ast/storage_texture.h"
#include "src/ast/texture.h"
#include "src/block_allocator.h"
#include "src/castable.h"

// Forward declarations
namespace tint {
class ProgramBuilder;
namespace ast {
class Type;
}  // namespace ast
}  // namespace tint

namespace tint {
namespace reader {
namespace spirv {

class Type : public Castable<Type> {
 public:
  virtual ast::Type* Build(ProgramBuilder&) const = 0;

  const Type* UnwrapPtrIfNeeded() const;
  const Type* UnwrapAliasIfNeeded() const;
  const Type* UnwrapIfNeeded() const;
  const Type* UnwrapAll() const;

  bool IsFloatScalar() const;
  bool IsFloatScalarOrVector() const;
  bool IsFloatVector() const;
  bool IsIntegerScalar() const;
  bool IsIntegerScalarOrVector() const;
  bool IsScalar() const;
  bool IsSignedIntegerVector() const;
  bool IsSignedScalarOrVector() const;
  bool IsUnsignedIntegerVector() const;
  bool IsUnsignedScalarOrVector() const;
};

using TypeList = std::vector<const Type*>;

struct Void : public Castable<Void, Type> {
  ast::Type* Build(ProgramBuilder&) const override;
};

struct Bool : public Castable<Bool, Type> {
  ast::Type* Build(ProgramBuilder&) const override;
};

struct U32 : public Castable<U32, Type> {
  ast::Type* Build(ProgramBuilder&) const override;
};

struct F32 : public Castable<F32, Type> {
  ast::Type* Build(ProgramBuilder&) const override;
};

struct I32 : public Castable<I32, Type> {
  ast::Type* Build(ProgramBuilder&) const override;
};

struct Pointer : public Castable<Pointer, Type> {
  Pointer(const Type*, ast::StorageClass);

  ast::Type* Build(ProgramBuilder&) const override;

  Type const* const type;
  ast::StorageClass const storage_class;
};

struct Vector : public Castable<Vector, Type> {
  Vector(const Type*, uint32_t);

  ast::Type* Build(ProgramBuilder&) const override;

  Type const* const type;
  uint32_t const size;
};

struct Matrix : public Castable<Matrix, Type> {
  Matrix(const Type*, uint32_t, uint32_t);

  ast::Type* Build(ProgramBuilder&) const override;

  Type const* const type;
  uint32_t const columns;
  uint32_t const rows;
};

struct Array : public Castable<Array, Type> {
  Array(const Type*, uint32_t, uint32_t);

  ast::Type* Build(ProgramBuilder&) const override;

  Type const* const type;
  uint32_t const size;
  uint32_t const stride;
};

struct AccessControl : public Castable<AccessControl, Type> {
  AccessControl(const Type*, ast::AccessControl::Access);

  ast::Type* Build(ProgramBuilder&) const override;

  Type const* const type;
  ast::AccessControl::Access const access;
};

struct Sampler : public Castable<Sampler, Type> {
  Sampler(ast::SamplerKind);

  ast::Type* Build(ProgramBuilder&) const override;

  ast::SamplerKind const kind;
};

struct Texture : public Castable<Texture, Type> {
  Texture(ast::TextureDimension);

  ast::TextureDimension const dims;
};

struct DepthTexture : public Castable<DepthTexture, Texture> {
  DepthTexture(ast::TextureDimension);

  ast::Type* Build(ProgramBuilder&) const override;
};

struct MultisampledTexture : public Castable<MultisampledTexture, Texture> {
  MultisampledTexture(ast::TextureDimension, const Type*);

  ast::Type* Build(ProgramBuilder&) const override;

  Type const* const type;
};

struct SampledTexture : public Castable<SampledTexture, Texture> {
  SampledTexture(ast::TextureDimension, const Type*);

  ast::Type* Build(ProgramBuilder&) const override;

  Type const* const type;
};

struct StorageTexture : public Castable<StorageTexture, Texture> {
  StorageTexture(ast::TextureDimension, ast::ImageFormat);

  ast::Type* Build(ProgramBuilder&) const override;

  ast::ImageFormat const format;
};

struct Named : public Castable<Named, Type> {
  Named(Symbol);

  Symbol const name;
};

struct Alias : public Castable<Alias, Named> {
  Alias(Symbol, const Type*);

  ast::Type* Build(ProgramBuilder&) const override;

  Type const* const type;
};

struct Struct : public Castable<Struct, Named> {
  Struct(Symbol, TypeList);

  ast::Type* Build(ProgramBuilder&) const override;

  TypeList const members;
};

class Types {
 public:
  Types();
  ~Types();

  const spirv::Void* Void();
  const spirv::Bool* Bool();
  const spirv::U32* U32();
  const spirv::F32* F32();
  const spirv::I32* I32();
  const spirv::Pointer* Pointer(const Type*, ast::StorageClass);
  const spirv::Vector* Vector(const Type*, uint32_t);
  const spirv::Matrix* Matrix(const Type*, uint32_t, uint32_t);
  const spirv::Array* Array(const Type*, uint32_t, uint32_t);
  const spirv::AccessControl* AccessControl(const Type*,
                                            ast::AccessControl::Access);
  const spirv::Alias* Alias(Symbol, const Type*);
  const spirv::Struct* Struct(Symbol, TypeList);
  const spirv::Sampler* Sampler(ast::SamplerKind);
  const spirv::DepthTexture* DepthTexture(ast::TextureDimension);
  const spirv::MultisampledTexture* MultisampledTexture(ast::TextureDimension,
                                                        const Type*);
  const spirv::SampledTexture* SampledTexture(ast::TextureDimension,
                                              const Type*);
  const spirv::StorageTexture* StorageTexture(ast::TextureDimension,
                                              ast::ImageFormat);

 private:
  struct State;
  std::unique_ptr<State> state;
};

}  // namespace spirv
}  // namespace reader
}  // namespace tint

#endif  // SRC_READER_SPIRV_PARSER_TYPE_H_
