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

package gen

import (
	"fmt"
	"io"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/sem"
)

// IntrinsicTypeH is used to emit src/sem/intrinsic_type.h file, which contains
// the IntrinsicType enumerator
func IntrinsicTypeH(w io.Writer, s *sem.Sem) error {
	fmt.Fprint(w, `#ifndef SRC_SEM_INTRINSIC_TYPE_H_
#define SRC_SEM_INTRINSIC_TYPE_H_

#include <string>

namespace tint {
namespace sem {

/// Enumerator of all intrinsic functions
enum class IntrinsicType {
  kNone = -1,
`)
	for _, f := range s.Functions {
		fmt.Fprintf(w, "  %v,\n", intrinsicType(f))
	}
	fmt.Fprintln(w, `};

/// Matches the IntrinsicType by name
/// @param name the intrinsic name to parse
/// @returns the parsed IntrinsicType, or IntrinsicType::kNone if `+"`name`"+` did not
/// match any intrinsic.
IntrinsicType ParseIntrinsicType(const std::string& name);

/// @returns the name of the intrinsic function type. The spelling, including
/// case, matches the name in the WGSL spec.
const char* str(IntrinsicType i);

} // namespace tint
} // namespace sem

#endif  // SRC_SEM_INTRINSIC_TYPE_H_
`)
	return nil
}

// IntrinsicTypeCC is used to emit the src/sem/intrinsic_type.h file
func IntrinsicTypeCC(w io.Writer, s *sem.Sem) error {
	fmt.Fprint(w, `#include "src/sem/intrinsic_type.h"

namespace tint {
namespace sem {

IntrinsicType ParseIntrinsicType(const std::string& name) {`)
	for _, f := range s.Functions {
		fmt.Fprintf(w, `
  if (name == "%v") {
    return IntrinsicType::%v;
  }`, f.Name, intrinsicType(f))
	}
	fmt.Fprint(w, `
  return IntrinsicType::kNone;
}

const char* str(IntrinsicType i) {
  switch (i) {
    case IntrinsicType::kNone:
      return "<none>";`)
	for _, f := range s.Functions {
		fmt.Fprintf(w, `
    case IntrinsicType::%v:
      return "%v";`, intrinsicType(f), f.Name)
	}
	fmt.Fprint(w, `
  }
  return "<unknown>";
}

} // namespace tint
} // namespace sem
`)
	return nil
}
