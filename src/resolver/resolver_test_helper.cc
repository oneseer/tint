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

#include "src/resolver/resolver_test_helper.h"

#include <fstream>
#include <memory>
#include <utility>

#include "spirv-tools/libspirv.hpp"  // For Disassemble
#include "src/reader/spirv/parser.h"
#include "src/transform/manager.h"
#include "src/transform/spirv.h"
#include "src/writer/spirv/builder.h"
#include "src/writer/spirv/generator.h"

namespace {
// Copied from samples/main.cc
std::string Disassemble(const std::vector<uint32_t>& data) {
  std::string spv_errors;
  spv_target_env target_env = SPV_ENV_UNIVERSAL_1_0;

  auto msg_consumer = [&spv_errors](spv_message_level_t level, const char*,
                                    const spv_position_t& position,
                                    const char* message) {
    switch (level) {
      case SPV_MSG_FATAL:
      case SPV_MSG_INTERNAL_ERROR:
      case SPV_MSG_ERROR:
        spv_errors += "error: line " + std::to_string(position.index) + ": " +
                      message + "\n";
        break;
      case SPV_MSG_WARNING:
        spv_errors += "warning: line " + std::to_string(position.index) + ": " +
                      message + "\n";
        break;
      case SPV_MSG_INFO:
        spv_errors += "info: line " + std::to_string(position.index) + ": " +
                      message + "\n";
        break;
      case SPV_MSG_DEBUG:
        break;
    }
  };

  spvtools::SpirvTools tools(target_env);
  tools.SetMessageConsumer(msg_consumer);

  std::string result;
  if (!tools.Disassemble(data, &result,
                         SPV_BINARY_TO_TEXT_OPTION_INDENT |
                             SPV_BINARY_TO_TEXT_OPTION_FRIENDLY_NAMES |
                             // No header so that error line number lines up
                             SPV_BINARY_TO_TEXT_OPTION_NO_HEADER)) {
    std::cerr << spv_errors << std::endl;
  }
  return result;
}
}  // namespace

namespace tint {
namespace resolver {

TestHelper::TestHelper()
    : resolver_wrapper_(std::make_unique<ResolverWrapper>(this)) {}

TestHelper::~TestHelper() = default;

bool TestHelper::ResolverWrapper::Resolve() {
  resolved_ = resolver_.Resolve();
  return resolved_;
}

TestHelper::ResolverWrapper::ResolverWrapper(ProgramBuilder* builder)
    : builder_(builder), resolver_(builder) {}

TestHelper::ResolverWrapper::~ResolverWrapper() {
  if (resolved_) {
    if (!WriteAndReadSpirv()) {
      // Force a crash so that the test fails (SEH exception ... thrown in the
      // test fixture's destructor.)
      int* p = nullptr;
      *p = 1;
    }
  }
}

bool TestHelper::ResolverWrapper::WriteAndReadSpirv() {
  // TODO(amaiorano): Ideally, we'd run this code in Resolve() so that we can
  // make tests fail when this part fails. We can't do that right now because
  // after we move builder_ into a Program, and calls after Resolve() in the
  // tests that access 'this' will usually fail. One solution would be to clone
  // the ProgramBuilder for this purpose, but cloning ProgramBuidlers is not
  // currently supported. For now, we make due with the cerr output.

  // std::cout << "Passing valid program through spvasm write and read..." <<
  // std::endl;

  // Write current (valid) program to spvasm (in memory)
  builder_->SetResolveOnBuild(false);  // Already resolved
  auto writer_program = std::make_unique<Program>(std::move(*builder_));

  if (!writer_program->IsValid()) {
    std::cerr
        << ">>> Failed to move builder into writer_program for writing spvasm: "
        << writer_program->Diagnostics().str() << std::endl;
    return false;
  }

  tint::transform::Manager transform_manager;
  transform_manager.Add<tint::transform::Spirv>();
  auto out = transform_manager.Run(writer_program.get());

  tint::writer::spirv::Generator writer(writer_program.get());
  if (!writer.Generate()) {
    std::cerr << ">>> Failed to write program to spvasm: " << writer.error()
              << std::endl;
    return false;
  }

  constexpr bool write_to_file = true;
  if (write_to_file) {
    auto spv_asm = Disassemble(writer.result());

    std::ofstream fout("resolver_test_out.spvasm",
                       std::ios::out | std::ios::binary);
    // using T =
    //    std::remove_cv_t<std::remove_reference_t<decltype(writer.result())>>;
    // fout.write(reinterpret_cast<const char*>(writer.result().data()),
    //           writer.result().size() * sizeof(typename T::value_type));

    fout << spv_asm;
  }

  // Read back spvasm content and make sure it compiles
  auto reader_program =
      std::make_unique<Program>(tint::reader::spirv::Parse(writer.result()));
  if (!reader_program->IsValid()) {
    std::cerr << ">>> Failed to read spvasm: "
              << reader_program->Diagnostics().str() << std::endl;
    return false;
  }

  return true;
}

}  // namespace resolver
}  // namespace tint
