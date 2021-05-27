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
	"sort"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/sem"
)

func parameterUsages(s *sem.Sem) []string {
	set := map[string]struct{}{}
	for _, f := range s.Functions {
		for _, o := range f.Overloads {
			for _, p := range o.Parameters {
				if p.Name != "" {
					set[p.Name] = struct{}{}
				}
			}
		}
	}

	usages := make([]string, 0, len(set))
	for usage := range set {
		usages = append(usages, usage)
	}
	sort.Strings(usages)
	return usages
}

// ParameterUsageH is used to emit the src/sem/parameter_usage.h file, which
// contains the ParameterName enumerator
func ParameterUsageH(w io.Writer, s *sem.Sem) error {
	fmt.Fprint(w, `#ifndef SRC_SEM_PARAMETER_USAGE_H_
#define SRC_SEM_PARAMETER_USAGE_H_

namespace tint {
namespace sem {

/// ParameterUsage is extra metadata for identifying a parameter based on its overload
/// position
enum class ParameterUsage {
  kNone = -1,
`)
	for _, usage := range parameterUsages(s) {
		fmt.Fprintf(w, "  %v,\n", parameterUsage(usage))
	}
	fmt.Fprint(w, `};

/// @returns a string representation of the given parameter usage.
const char* str(ParameterUsage usage);

} // namespace tint
} // namespace sem

#endif  // SRC_SEM_PARAMETER_USAGE_H_
`)
	return nil
}

// ParameterUsageCC is used to emit the src/sem/parameter_usage.cc file
func ParameterUsageCC(w io.Writer, s *sem.Sem) error {
	fmt.Fprint(w, `#include "src/sem/parameter_usage.h"

namespace tint {
namespace sem {

const char* str(ParameterUsage usage) {
  switch (usage) {
    case ParameterUsage::kNone:
      return "none";`)
	for _, name := range parameterUsages(s) {
		fmt.Fprintf(w, `
    case ParameterUsage::%v:`, parameterUsage(name))
		fmt.Fprintf(w, `
      return "%v";`, name)
	}
	fmt.Fprint(w, `
  }
}

} // namespace tint
} // namespace sem
`)
	return nil
}
