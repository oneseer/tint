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
	"strings"
	"unicode"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/sem"
)

func builderName(n string) string {
	return pascalCase(n) + "Builder"
}

func matcherName(n string) string {
	return pascalCase(n) + "Matcher"
}

func intrinsicType(f *sem.Function) string {
	return "k" + strings.Title(f.Name)
}

func enumName(e *sem.Enum) string {
	return pascalCase(e.Name)
}

func enumEntryName(e *sem.EnumEntry) string {
	return enumName(e.Enum) + "::k" + pascalCase(e.Name)
}

func parameterUsage(n string) string {
	return "k" + pascalCase(n)
}

func pascalCase(s string) string {
	b := strings.Builder{}
	upper := true
	for _, r := range s {
		if r == '_' {
			upper = true
			continue
		}
		if upper {
			b.WriteRune(unicode.ToUpper(r))
			upper = false
		} else {
			b.WriteRune(r)
		}
		if unicode.IsNumber(r) {
			upper = true
		}
	}
	return b.String()
}
