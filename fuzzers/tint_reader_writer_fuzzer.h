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

#ifndef FUZZERS_TINT_READER_WRITER_FUZZER_H_
#define FUZZERS_TINT_READER_WRITER_FUZZER_H_

#include <memory>

#include "fuzzers/tint_common_fuzzer.h"
#include "fuzzers/transform_builder.h"

namespace tint {
namespace fuzzers {

class ReaderWriterFuzzer : public CommonFuzzer {
 public:
  explicit ReaderWriterFuzzer(InputFormat input, OutputFormat output)
      : CommonFuzzer(input, output) {}
  ~ReaderWriterFuzzer() {}

  void SetTransformManager(transform::Manager* tm, transform::DataMap* inputs) {
    tm_set_ = true;
    CommonFuzzer::SetTransformManager(tm, inputs);
  }

  int Run(const uint8_t* data, size_t size) {
    // This code assumes that fuzzers that don't declare a TransformManager are
    // not generating other random data, so related objects needed to be built
    // here.
    // If this is no longer true a mechanism should be provided to pass the
    // pointers into this class, so duplicates are not constructed.
    if (!tm_set_) {
      rng_ = std::make_unique<RandomGenerator>(data, size);
      db_ = std::make_unique<DataBuilder>(rng_.get());
      tb_ = std::make_unique<TransformBuilder>(db_.get());
      tb_->AddTransform<tint::transform::Robustness>();
      SetTransformManager(tb_->manager(), tb_->data_map());
    }

    return CommonFuzzer::Run(data, size);
  }

 private:
  bool tm_set_ = false;
  std::unique_ptr<RandomGenerator> rng_;
  std::unique_ptr<DataBuilder> db_;
  std::unique_ptr<TransformBuilder> tb_;
};

}  // namespace fuzzers
}  // namespace tint

#endif  // FUZZERS_TINT_READER_WRITER_FUZZER_H_
