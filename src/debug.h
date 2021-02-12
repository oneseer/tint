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

#ifndef SRC_DEBUG_H_
#define SRC_DEBUG_H_

#include <string>

#include "src/diagnostic/diagnostic.h"
#include "src/diagnostic/formatter.h"
#include "src/diagnostic/printer.h"

namespace tint {

/// InternalCompilerError prints the internal compiler error message to stderr.
/// If the build is not NDEBUG the application will then terminate.
/// @param file the file containing the ICE
/// @param line the line containing the ICE
/// @param msg the ICE message
void InternalCompilerError(const char* file,
                           size_t line,
                           const std::string& msg);

/// InternalCompilerError adds the internal compiler error message to the
/// diagnostics list, and then prints the full diagnostic list to stderr.
/// If the build is not NDEBUG the application will then terminate.
/// @param file the file containing the ICE
/// @param line the line containing the ICE
/// @param msg the ICE message
/// @param diagnostics the list of diagnostics to append the ICE message to
void InternalCompilerError(const char* file,
                           size_t line,
                           const std::string& msg,
                           diag::List& diagnostics);

}  // namespace tint

// TINT_ICE_DIAG() is a macro for appending an internal compiler error message
// to the diagnostics list `diagnostics`, and printing the full diagnostic list
// to stderr. The ICE message contains the callsite's file and line.
// If the build is not NDEBUG the application will then terminate.
#define TINT_ICE_DIAG(diagnostics, msg) \
  tint::InternalCompilerError(__FILE__, __LINE__, msg, diagnostics)

// TINT_ICE_DIAG() is a macro for printing an internal compiler error message
// to stderr. The ICE message contains the callsite's file and line.
// If the build is not NDEBUG the application will then terminate.
#define TINT_ICE(msg) tint::InternalCompilerError(__FILE__, __LINE__, msg)

// TINT_UNREACHABLE_DIAG() is a macro for appending a "TINT_UNREACHABLE"
// internal compiler error message to the diagnostics list `diagnostics`, and
// printing the full diagnostic list to stderr.
// The ICE message contains the callsite's file and line.
// If the build is not NDEBUG the application will then terminate.
#define TINT_UNREACHABLE_DIAG(diagnostics) \
  TINT_ICE_DIAG(diagnostics, "TINT_UNREACHABLE")

// TINT_UNREACHABLE() is a macro for printing a "TINT_UNREACHABLE" internal
// compiler error message to stderr.
// The ICE message contains the callsite's file and line.
// If the build is not NDEBUG the application will then terminate.
#define TINT_UNREACHABLE() TINT_ICE("TINT_UNREACHABLE")

#endif  // SRC_DEBUG_H_
