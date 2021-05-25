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
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/sem"
)

// IntrinsicTable emits the C++ types and tables for use by the tint::IntrinsicTable
func IntrinsicTable(w io.Writer, s *sem.Sem) error {
	for _, t := range s.Types {
		templateArgs := make([]string, len(t.TemplateParams))
		matchArgDecls := make([]string, len(t.TemplateParams))
		closeMatched := make([]string, len(t.TemplateParams))
		buildArgDecls := make([]string, len(t.TemplateParams))
		closedTypeIndex, closedNumberIndex := 0, 0
		for i, p := range t.TemplateParams {
			switch p := p.(type) {
			case *sem.TemplateTypeParam:
				matchArgDecls[i] = fmt.Sprintf("const sem::Type* %v = nullptr", p.Name)
				closeMatched[i] = fmt.Sprintf("state.CloseType(%v, %v)", closedTypeIndex, p.Name)
				buildArgDecls[i] = fmt.Sprintf("const sem::Type* %v = state.ClosedType(%v)", p.Name, closedTypeIndex)
				templateArgs[i] = p.Name
				closedTypeIndex++
			case *sem.TemplateNumberParam:
				matchArgDecls[i] = fmt.Sprintf("uint32_t %v = 0", p.Name)
				closeMatched[i] = fmt.Sprintf("state.CloseNumber(%v, %v)", closedNumberIndex, p.Name)
				buildArgDecls[i] = fmt.Sprintf("uint32_t %v = state.ClosedNumber(%v)", p.Name, closedNumberIndex)
				templateArgs[i] = p.Name
				closedNumberIndex++
			case *sem.TemplateEnumParam:
				matchArgDecls[i] = fmt.Sprintf("sem::%v %v", p.Enum.Name, p.Name)
				closeMatched[i] = fmt.Sprintf("state.CloseNumber(%v, static_cast<uint32_t>(%v))", closedNumberIndex, p.Name)
				buildArgDecls[i] = fmt.Sprintf("auto %v = static_cast<sem::%v>(state.ClosedNumber(%v))", p.Name, p.Enum.Name, closedNumberIndex)
				templateArgs[i] = p.Name
				closedNumberIndex++
			}
		}
		if len(t.TemplateParams) == 0 {
			closeMatched = []string{"true"}
		}

		fmt.Fprintf(w, "class %v : public Builder {\n", builderName(t.Name))
		fmt.Fprintf(w, "  bool Match(BuildState& state, const sem::Type* ty) const override {\n")
		for _, d := range matchArgDecls {
			fmt.Fprintf(w, "    %v;\n", d)
		}
		fmt.Fprintf(w, "    if (!match_%v(%v)) {\n", t.Name, strings.Join(append([]string{"ty"}, templateArgs...), ", "))
		fmt.Fprintf(w, "      return false;\n")
		fmt.Fprintf(w, "    }\n")
		fmt.Fprintf(w, "    return %v;\n", strings.Join(closeMatched, " && "))
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "  sem::Type* Build(BuildState& state) const override {\n")
		for _, d := range buildArgDecls {
			fmt.Fprintf(w, "    %v;\n", d)
		}
		fmt.Fprintf(w, "    return build_%v(%v);\n", t.Name, strings.Join(templateArgs, ", "))
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "};\n")
	}
	for _, m := range s.TypeMatchers {
		types := make([]string, len(m.Types))
		for i, t := range m.Types {
			types[i] = t.Name
		}
		fmt.Fprintf(w, "class %v : public TypeMatcher {\n", matcherName(m.Name))
		fmt.Fprintf(w, "  bool Match(BuildState& state, const sem::Type* ty) const override {\n")
		fmt.Fprintf(w, "    return ty->IsAnyOf<%s>();\n", strings.Join(types, ", "))
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "};\n")
	}
	return nil
}

func builderName(n string) string {
	return n + "_builder"
}

func matcherName(n string) string {
	return n + "_matcher"
}
