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

#ifndef SRC_TRANSFORM_EXTRINSIC_BUFFER_SIZE_FROM_UNIFORM_H_
#define SRC_TRANSFORM_EXTRINSIC_BUFFER_SIZE_FROM_UNIFORM_H_

#include <string>
#include <unordered_map>

#include "src/ast/internal_decoration.h"
#include "src/sem/binding_point.h"
#include "src/transform/transform.h"

namespace tint {

// Forward declarations
class CloneContext;

namespace transform {

/// The mapping of uniform buffers used to hold extrinsic buffer sizes, and
/// how large they must be
using ExtrinsicBufferSizeUBOToSize =
    std::unordered_map<sem::BindingPoint, uint32_t>;

class ExtrinsicBufferSizeFromUniform
    : public Castable<ExtrinsicBufferSizeFromUniform, Transform> {
 public:
  /// Constructor
  ExtrinsicBufferSizeFromUniform();
  /// Destructor
  ~ExtrinsicBufferSizeFromUniform() override;

  struct UBOAndSizeIndex {
    /// The binding point to use for the generated uniform buffer.
    sem::BindingPoint ubo_binding;

    /// The index of the buffer size to pull from the uniform buffer.
    uint32_t size_index;
  };

  /// Configuration options for the ExtrinsicBufferSizeFromUniform transform.
  struct Config : public Castable<Data, transform::Data> {
    /// Constructor
    Config();

    /// Copy constructor
    Config(const Config&);

    /// Destructor
    ~Config() override;

    /// The mapping from binding point to the ubo and index for the buffer size
    /// lookup.
    std::unordered_map<sem::BindingPoint, UBOAndSizeIndex>
        bindpoint_to_ubo_and_size_index;
  };

  /// BufferSizeFromUniform is an InternalDecoration that's applied to intrinsic
  /// functions used to obtain the runtime size of a storage buffer.
  class BufferSizeFromUniform
      : public Castable<BufferSizeFromUniform, ast::InternalDecoration> {
   public:
    /// Constructor
    /// @param program_id the identifier of the program that owns this node
    explicit BufferSizeFromUniform(ProgramID program_id,
                                   sem::BindingPoint ubo_binding,
                                   uint32_t size_index);
    /// Destructor
    ~BufferSizeFromUniform() override;

    /// @return "buffer_size_from_uniform"
    std::string InternalName() const override;

    /// Performs a deep clone of this object using the CloneContext `ctx`.
    /// @param ctx the clone context
    /// @return the newly cloned object
    const BufferSizeFromUniform* Clone(CloneContext* ctx) const override;

    sem::BindingPoint ubo_binding;
    uint32_t size_index;
  };

 protected:
  /// Runs the transform using the CloneContext built for transforming a
  /// program. Run() is responsible for calling Clone() on the CloneContext.
  /// @param ctx the CloneContext primed with the input program and
  /// ProgramBuilder
  /// @param inputs optional extra transform-specific input data
  /// @param outputs optional extra transform-specific output data
  void Run(CloneContext& ctx, const DataMap& inputs, DataMap& outputs) override;
};

}  // namespace transform
}  // namespace tint

#endif  // SRC_TRANSFORM_EXTRINSIC_BUFFER_SIZE_FROM_UNIFORM_H_
