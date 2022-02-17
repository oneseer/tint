// Copyright 2022 The Tint Authors.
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

#include "src/text/utf8.h"

#include "unicode/brkiter.h"
#include "unicode/normalizer2.h"

namespace tint::text {

namespace {
class ICUImpl : public UTF8 {
 public:
  const icu::Normalizer2* const normalizer_;

  ICUImpl(const icu::Normalizer2* normalizer) : normalizer_(normalizer) {}

  static std::unique_ptr<ICUImpl> Create() {
    UErrorCode error = {};
    auto* normalizer = icu::Normalizer2::getNFCInstance(error);
    if (U_FAILURE(error)) {
      return nullptr;  // TODO: Error
    }
    return std::make_unique<ICUImpl>(normalizer);
  }

  bool Measure(View str, size_t& count) override {
    auto locale = icu::Locale::getDefault();
    UErrorCode error = {};
    auto* break_iterator =
        icu::BreakIterator::createCharacterInstance(locale, error);
    if (U_FAILURE(error)) {
      return false;  // TODO: Error
    }
    break_iterator->setText(icu::UnicodeString::fromUTF8(str));
    size_t n = 0;
    while (break_iterator->next() != icu::BreakIterator::DONE) {
      n++;
    }
    count = n;
    return true;
  }

  bool Normalize(View in, String& out) override {
    icu::StringByteSink<std::string> sink(&out);
    UErrorCode error = {};
    normalizer_->normalizeUTF8(/* options */ 0, in, sink, /* edits */ nullptr,
                               error);
    return U_SUCCESS(error);
  }
};

}  // namespace

UTF8::~UTF8() = default;

std::unique_ptr<UTF8> UTF8::CreateICU() {
  return ICUImpl::Create();
}

}  // namespace tint::text
