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

#include "src/debug.h"

#include <stdio.h>

#include <sstream>
#include <string>

#include "src/diagnostic/diagnostic.h"
#include "src/diagnostic/formatter.h"
#include "src/diagnostic/printer.h"

namespace tint {

void InternalCompilerError(const char* filepath,
                           size_t line,
                           const std::string& msg) {
  diag::List diagnostics;
  InternalCompilerError(filepath, line, msg, diagnostics);
}

void InternalCompilerError(const char* filepath,
                           size_t line,
                           const std::string& msg,
                           diag::List& diagnostics) {
  // Note that this File leaks memory. Given that we've hit an internal compiler
  // error, we've got bigger fish to fry.
  auto* file = new Source::File(filepath, "");

  Source source{Source::Range{Source::Location{line}}, file};
  diagnostics.add_ice(msg, source);

  auto printer = tint::diag::Printer::create(stderr, true);
  tint::diag::Formatter{}.format(diagnostics, printer.get());

  bool internal_compiler_error = false;
  assert(internal_compiler_error);
  (void)internal_compiler_error;
}

}  // namespace tint
