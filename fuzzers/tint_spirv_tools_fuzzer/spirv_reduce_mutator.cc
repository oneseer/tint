// Copyright 2021 Vasyl Teliman.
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

#include "fuzzers/tint_spirv_tools_fuzzer/spirv_reduce_mutator.h"

#include <fstream>

#include "fuzzers/tint_spirv_tools_fuzzer/util.h"
#include "source/fuzz/fuzzer_util.h"
#include "source/opt/build_module.h"
#include "source/reduce/conditional_branch_to_simple_conditional_branch_opportunity_finder.h"
#include "source/reduce/merge_blocks_reduction_opportunity_finder.h"
#include "source/reduce/operand_to_const_reduction_opportunity_finder.h"
#include "source/reduce/operand_to_dominating_id_reduction_opportunity_finder.h"
#include "source/reduce/operand_to_undef_reduction_opportunity_finder.h"
#include "source/reduce/remove_block_reduction_opportunity_finder.h"
#include "source/reduce/remove_function_reduction_opportunity_finder.h"
#include "source/reduce/remove_selection_reduction_opportunity_finder.h"
#include "source/reduce/remove_unused_instruction_reduction_opportunity_finder.h"
#include "source/reduce/remove_unused_struct_member_reduction_opportunity_finder.h"
#include "source/reduce/simple_conditional_branch_to_branch_opportunity_finder.h"
#include "source/reduce/structured_loop_to_selection_reduction_opportunity_finder.h"

namespace tint {
namespace fuzzers {
namespace spvtools_fuzzer {

SpirvReduceMutator::SpirvReduceMutator(spv_target_env target_env,
                                       std::vector<uint32_t> binary,
                                       unsigned seed,
                                       uint32_t reductions_batch_size,
                                       bool enable_all_reductions,
                                       bool validate_after_each_reduction)
    : ir_context_(nullptr),
      finders_(),
      rng_(seed),
      errors_(),
      is_valid_(true),
      reductions_batch_size_(reductions_batch_size),
      total_applied_reductions_(0),
      enable_all_reductions_(enable_all_reductions),
      validate_after_each_reduction_(validate_after_each_reduction),
      original_binary_(std::move(binary)),
      seed_(seed) {
  using spvtools::fuzz::fuzzerutil::kSilentMessageConsumer;

  ir_context_ =
      spvtools::BuildModule(target_env, kSilentMessageConsumer,
                            original_binary_.data(), original_binary_.size());
  assert(ir_context_ && "|binary| is invalid");

  do {
    AddFinder<
        spvtools::reduce::
            ConditionalBranchToSimpleConditionalBranchOpportunityFinder>();
    AddFinder<spvtools::reduce::MergeBlocksReductionOpportunityFinder>();
    AddFinder<spvtools::reduce::OperandToConstReductionOpportunityFinder>();
    AddFinder<
        spvtools::reduce::OperandToDominatingIdReductionOpportunityFinder>();
    AddFinder<spvtools::reduce::OperandToUndefReductionOpportunityFinder>();
    AddFinder<spvtools::reduce::RemoveBlockReductionOpportunityFinder>();
    AddFinder<spvtools::reduce::RemoveFunctionReductionOpportunityFinder>();
    AddFinder<spvtools::reduce::RemoveSelectionReductionOpportunityFinder>();
    AddFinder<
        spvtools::reduce::RemoveUnusedInstructionReductionOpportunityFinder>(
        true);
    AddFinder<
        spvtools::reduce::RemoveUnusedStructMemberReductionOpportunityFinder>();
    AddFinder<
        spvtools::reduce::SimpleConditionalBranchToBranchOpportunityFinder>();
    AddFinder<spvtools::reduce::
                  StructuredLoopToSelectionReductionOpportunityFinder>();
  } while (finders_.empty());
}

Mutator::Result SpirvReduceMutator::Mutate() {
  assert(is_valid_ && "Can't mutate invalid module");
  assert(!finders_.empty() && "Can't reduce without finders");

  const uint32_t kMaxAppliedReductions = 500;
  const auto old_applied_reductions = total_applied_reductions_;

  uint32_t num_consecutive_failures = 0;
  const uint32_t kMaxConsecutiveFailures = 10;

  while (total_applied_reductions_ < kMaxAppliedReductions &&
         total_applied_reductions_ - old_applied_reductions <
             reductions_batch_size_ &&
         num_consecutive_failures < kMaxConsecutiveFailures) {
    auto finder = GetRandomElement(&finders_);
    // std::clog << "Finder name: " << finder->GetName() << std::endl;
    auto reduction_opportunities =
        finder->GetAvailableOpportunities(ir_context_.get(), 0);

    if (reduction_opportunities.empty()) {
      num_consecutive_failures++;
    } else {
      auto opportunity = GetRandomElement(&reduction_opportunities);
      assert(opportunity->PreconditionHolds() && "Preconditions should hold");
      total_applied_reductions_++;
      num_consecutive_failures = 0;
      if (!ApplyReduction(opportunity)) {
        is_valid_ = false;
        return {Mutator::Status::kInvalid,
                total_applied_reductions_ != old_applied_reductions};
      }
    }
  }

  auto is_changed = total_applied_reductions_ != old_applied_reductions;
  if (total_applied_reductions_ == kMaxAppliedReductions) {
    return {Mutator::Status::kLimitReached, is_changed};
  }

  if (num_consecutive_failures == kMaxConsecutiveFailures) {
    return {Mutator::Status::kStuck, is_changed};
  }

  assert(is_changed && "This is the only way left to break the loop");
  return {Mutator::Status::kComplete, is_changed};
}

bool SpirvReduceMutator::ApplyReduction(
    spvtools::reduce::ReductionOpportunity* reduction_opportunity) {
  reduction_opportunity->TryToApply();
  return validate_after_each_reduction_ ||
         spvtools::fuzz::fuzzerutil::IsValidAndWellFormed(
             ir_context_.get(), {}, util::GetBufferMessageConsumer(&errors_));
}

std::vector<uint32_t> SpirvReduceMutator::GetBinary() const {
  std::vector<uint32_t> result;
  ir_context_->module()->ToBinary(&result, true);
  return result;
}

void SpirvReduceMutator::LogErrors(const std::string& path,
                                   uint32_t count) const {
  auto message = errors_.str();
  std::cout << count << " | SpirvReduceMutator: " << message << std::endl;

  auto prefix = path + std::to_string(count);

  auto write_binary = [](const std::string& file_name,
                         const std::vector<uint32_t>& binary) {
    std::ofstream spv(file_name, std::ios::binary);
    const auto* data = reinterpret_cast<const uint8_t*>(binary.data());
    auto size = binary.size() * sizeof(uint32_t);
    spv.write(reinterpret_cast<const char*>(data),
              static_cast<std::streamsize>(size));
  };

  // Write errors to file.
  std::ofstream(prefix + ".reducer.log") << "seed: " << seed_ << std::endl
                                         << message << std::endl;

  // Write the invalid SPIR-V binary.
  write_binary(prefix + ".reducer.invalid.spv", GetBinary());

  // Write the original SPIR-V binary.
  write_binary(prefix + ".reducer.original.spv", original_binary_);
}

}  // namespace spvtools_fuzzer
}  // namespace fuzzers
}  // namespace tint
