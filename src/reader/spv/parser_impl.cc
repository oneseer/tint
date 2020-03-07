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

#include <cstring>

#include "src/reader/spv/parser_impl.h"

namespace tint {
namespace reader {
namespace spv {

ParserImpl::ParserImpl(const std::vector<uint32_t>& spv_binary)
    : Reader(), spv_binary_(spv_binary), fail_stream_(&success_, &errors_) {}

ParserImpl::ParserImpl(const std::vector<uint8_t>& input_bytes)
    : Reader(), fail_stream_(&success_, &errors_) {
  if (0 != input_bytes.size() % 4) {
    Fail() << "SPIR-V module is malformed: " << input_bytes.size()
           << " bytes long, but should be a multiple of 4 bytes long";
    return;
  }
  // The uint8_t vector's data might be unaligned. Copy it to
  // force alignment for use with SPIRV-Tools APIs.
  const auto num_words = input_bytes.size() / 4;
  spv_binary_.resize(num_words);
  std::memcpy(spv_binary_.data(), input_bytes.data(), input_bytes.size());
}

ParserImpl::~ParserImpl() = default;

bool ParserImpl::Parse() {
  if (success_) {
    // The module should pass validation.
    // TODO(dneto): Add option to handle other environments.
    spvtools::SpirvTools spv_tools(SPV_ENV_WEBGPU_0);

    // Error messages from SPIRV-Tools are forwarded as failures.
    auto message_consumer = [this](spv_message_level_t level,
                                   const char* /*source*/,
                                   const spv_position_t& position,
                                   const char* message) {
      switch (level) {
        // Drop info and warning message.
        case SPV_MSG_WARNING:
        case SPV_MSG_INFO:
        default:
          this->Fail() << "error: line " << position.index << ": " << message;
      }
    };
    spv_tools.SetMessageConsumer(message_consumer);

    // Only consider valid modules.
    success_ = spv_tools.Validate(spv_binary_);
  }

  if (success_) {
    Fail() << "SPIR-V parsing is not supported yet";
  }

  return success_;
}

ast::Module ParserImpl::module() {
  // TODO(dneto): Should we clear out spv_binary_ here, to reduce
  // memory usage?
  return std::move(ast_module_);
}

}  // namespace spv
}  // namespace reader
}  // namespace tint
