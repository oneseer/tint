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

#include "src/writer/spirv/function.h"

namespace tint {
namespace writer {
namespace spirv {

namespace {
bool InBasicBlock(const std::vector<Instruction>& instructions) {
  if (instructions.empty()) {
    return true;
  }
  switch (instructions.back().opcode()) {
    case spv::Op::OpReturn:
    case spv::Op::OpReturnValue:
    case spv::Op::OpUnreachable:
    case spv::Op::OpKill:
    case spv::Op::OpBranch:
    case spv::Op::OpBranchConditional:
      return false;
    default:
      break;
  }
  return true;
}
}  // namespace

Function::Function()
    : declaration_(Instruction{spv::Op::OpNop, {}}),
      label_op_(Operand::Int(0)) {}

Function::Function(const Instruction& declaration,
                   const Operand& label_op,
                   const std::vector<Instruction>& params)
    : declaration_(declaration), label_op_(label_op), params_(params) {}

Function::Function(const Function& other) = default;

Function::~Function() = default;

void Function::iterate(std::function<void(const Instruction&)> cb) const {
  cb(declaration_);

  for (const auto& param : params_) {
    cb(param);
  }

  cb(Instruction{spv::Op::OpLabel, {label_op_}});

  for (const auto& var : vars_) {
    cb(var);
  }
  for (const auto& inst : instructions_) {
    cb(inst);
  }

  cb(Instruction{spv::Op::OpFunctionEnd, {}});
}

void Function::push_inst(spv::Op op, const std::vector<Operand>& operands) {
  if ((op == spv::Op::OpLabel) || InBasicBlock(instructions_)) {
    instructions_.push_back(Instruction{op, operands});
  }
}

}  // namespace spirv
}  // namespace writer
}  // namespace tint
