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
		name := t.Name
		if len(t.TemplateParams) > 0 {
			for i, p := range t.TemplateParams {
				switch p := p.(type) {
				case *sem.TemplateTypeParam:
					matchArgDecls[i] = fmt.Sprintf("const sem::Type* %v = nullptr", p.Name)
					closeMatched[i] = fmt.Sprintf("state.Match(%v)", p.Name)
					buildArgDecls[i] = fmt.Sprintf("const sem::Type* %v = state.ClosedType(%v)", p.Name, i)
					templateArgs[i] = p.Name
				case *sem.TemplateNumberParam:
					matchArgDecls[i] = fmt.Sprintf("uint32_t %v = 0", p.Name)
					closeMatched[i] = fmt.Sprintf("state.Match(%v)", p.Name)
					buildArgDecls[i] = fmt.Sprintf("uint32_t %v = state.ClosedNumber(%v)", p.Name, i)
					templateArgs[i] = p.Name
				case *sem.TemplateEnumParam:
					matchArgDecls[i] = fmt.Sprintf("%v %v", p.Enum.Name, p.Name)
					closeMatched[i] = fmt.Sprintf("state.Match(static_cast<uint32_t>(%v))", p.Name)
					buildArgDecls[i] = fmt.Sprintf("auto %v = static_cast<%v>(state.ClosedNumber(%v))", p.Name, p.Enum.Name, i)
					templateArgs[i] = p.Name
				}
			}
			name += "<" + strings.Join(templateArgs, ", ") + ">"
		}
		if len(t.TemplateParams) == 0 {
			closeMatched = []string{"true"}
		}

		fmt.Fprintf(w, "// Builder for '%v' types\n", t.Name)
		fmt.Fprintf(w, "class %v : public Builder {\n", builderName(t.Name))
		if len(t.TemplateParams) == 0 {
			fmt.Fprintf(w, "  bool Match(MatchState&, const sem::Type* ty) const override {\n")
		} else {
			fmt.Fprintf(w, "  bool Match(MatchState& state, const sem::Type* ty) const override {\n")
		}
		for _, d := range matchArgDecls {
			fmt.Fprintf(w, "    %v;\n", d)
		}
		fmt.Fprintf(w, "    if (!match_%v(%v)) {\n", t.Name, strings.Join(append([]string{"ty"}, templateArgs...), ", "))
		fmt.Fprintf(w, "      return false;\n")
		fmt.Fprintf(w, "    }\n")
		fmt.Fprintf(w, "    return %v;\n", strings.Join(closeMatched, " && "))
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "  const sem::Type* Build(BuildState& state) const override {\n")
		for _, d := range buildArgDecls {
			fmt.Fprintf(w, "    %v;\n", d)
		}
		fmt.Fprintf(w, "    return build_%v(%v);\n", t.Name, strings.Join(append([]string{"state"}, templateArgs...), ", "))
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "  std::string str() const override {\n")
		fmt.Fprintf(w, "    return \"%v\";\n", name)
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "};\n")
		fmt.Fprintf(w, "\n")
	}
	for _, m := range s.TypeMatchers {
		typeTest := make([]string, len(m.Types))
		str := ""
		for i, t := range m.Types {
			typeTest[i] = fmt.Sprintf("match_%v(ty)", t.Name)
			if i > 0 {
				if i == len(m.Types)-1 {
					str += " or "
				} else {
					str += ", "
				}
			}
			str += t.Name
		}
		fmt.Fprintf(w, "// Matcher for %v types\n", str)
		fmt.Fprintf(w, "class %v : public Matcher {\n", matcherName(m.Name))
		fmt.Fprintf(w, "  bool Match(MatchState&, const sem::Type* ty) const override {\n")
		fmt.Fprintf(w, "    return %v;\n", strings.Join(typeTest, " || "))
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "  std::string str() const override {\n")
		fmt.Fprintf(w, "    return \"%v\";\n", str)
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "};\n")
	}
	for _, m := range s.EnumMatchers {
		fmt.Fprintf(w, "class %v : public Matcher {\n", matcherName(m.Name))
		fmt.Fprintf(w, "  bool Match(MatchState&, const sem::Type*) const override {\n")
		fmt.Fprintf(w, "    return true /* TODO */;\n")
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "  std::string str() const override {\n")
		fmt.Fprintf(w, "    return \"TODO\";\n")
		fmt.Fprintf(w, "  }\n")
		fmt.Fprintf(w, "};\n")
		fmt.Fprintf(w, "\n")
	}

	matcherIndex := map[sem.Named]int{}
	fmt.Fprintln(w, `
// IntrinsicTableContext holds the builders and matchers
struct IntrinsicTableContext {`)
	fmt.Fprintln(w, " private:")
	for i := 0; i < s.MaxOpenTypes; i++ {
		fmt.Fprintf(w, "  OpenTypeMatcher const open_type_%d_{%d};\n", i, i)
	}
	for i := 0; i < s.MaxOpenNumbers; i++ {
		fmt.Fprintf(w, "  OpenNumberMatcher const open_number_%d_{%d};\n", i, i)
	}
	for _, t := range s.Types {
		name := builderName(t.Name)
		fmt.Fprintf(w, "  %v const %v_;\n", name, name)
		matcherIndex[t] = len(matcherIndex)
	}
	for _, m := range s.TypeMatchers {
		name := matcherName(m.Name)
		fmt.Fprintf(w, "  %v const %v_;\n", name, name)
		matcherIndex[m] = len(matcherIndex)
	}
	for _, m := range s.EnumMatchers {
		name := matcherName(m.Name)
		fmt.Fprintf(w, "  %v const %v_;\n", name, name)
		matcherIndex[m] = len(matcherIndex)
	}
	fmt.Fprintf(w, " public:\n")
	fmt.Fprintf(w, "  Matcher const * const matchers[%v] = {\n",
		s.MaxOpenTypes+s.MaxOpenNumbers+len(s.Types)+len(s.TypeMatchers)+len(s.EnumMatchers))
	for i := 0; i < s.MaxOpenTypes; i++ {
		fmt.Fprintf(w, "    &open_type_%d_,\n", i)
	}
	for i := 0; i < s.MaxOpenNumbers; i++ {
		fmt.Fprintf(w, "    &open_number_%d_,\n", i)
	}
	for _, m := range s.Types {
		fmt.Fprintf(w, "    &%v_,\n", builderName(m.Name))
	}
	for _, m := range s.TypeMatchers {
		fmt.Fprintf(w, "    &%v_,\n", matcherName(m.Name))
	}
	for _, m := range s.EnumMatchers {
		fmt.Fprintf(w, "    &%v_,\n", matcherName(m.Name))
	}
	fmt.Fprintf(w, "  };\n")
	fmt.Fprintf(w, "};\n")

	fmt.Fprintln(w, `
// ParameterInfo describes a parameter
struct ParameterInfo {
	// ParameterName const name;
	uint8_t const * const type_stack;
};

// Index value used for open types / numbers that do not have a contraint
constexpr uint8_t kNoMatcher = 255;

// OpenTypeInfo describes an open type
struct OpenTypeInfo {
	const char* name;
	uint8_t const matcher_index;
};

// OpenNumberInfo describes an open number
struct OpenNumberInfo {
	const char* name;
};

// OverloadInfo describes a single function overload
struct OverloadInfo {
  uint8_t const num_parameters;
  uint8_t const num_open_types;
  uint8_t const num_open_numbers;
  OpenTypeInfo const * const open_types;
  OpenNumberInfo const * const open_numbers;
  ParameterInfo const * const parameters;
};

// OverloadInfo describes the overloads of a function
struct IntrinsicInfo {
  uint8_t const num_overloads;
  OverloadInfo const* const overloads;
};`)

	fmt.Fprintln(w)

	openTypes := keyedMap{}
	openNumbers := keyedMap{}
	overloads := keyedMap{}
	parameters := keyedMap{}
	typeStack := keyedMap{}

	firstOverloadIndex := map[*sem.Function]int{}
	for _, f := range s.Functions {
		for _, o := range f.Overloads {
			openTypeIndex := map[sem.TemplateParam]int{}
			openNumberIndex := map[sem.TemplateParam]int{}

			getMatcherIndex := func(n sem.Named) int {
				switch n := n.(type) {
				case *sem.Type, *sem.TypeMatcher, *sem.EnumMatcher:
					if i, ok := matcherIndex[n]; ok {
						return i
					}
					panic(fmt.Errorf("matcherIndex missing entry for %v %T", n.GetName(), n))
				case *sem.TemplateTypeParam:
					if i, ok := openTypeIndex[n]; ok {
						return i
					}
					panic(fmt.Errorf("openTypeIndex missing entry for %v %T", n.Name, n))
				case *sem.TemplateEnumParam:
					if i, ok := openNumberIndex[n]; ok {
						return i
					}
					panic(fmt.Errorf("openNumberIndex missing entry for %v %T", n, n))
				case *sem.TemplateNumberParam:
					if i, ok := openNumberIndex[n]; ok {
						return i
					}
					panic(fmt.Errorf("openNumberIndex missing entry for %v %T", n, n))
				default:
					panic(fmt.Errorf("getMatcherIndex() does not handle %v %T", n, n))
				}
			}

			overloadOpenTypes := make([]keyedMapItem, len(o.OpenTypes))
			for i, t := range o.OpenTypes {
				openTypeIndex[t] = i
				typeOffset := -1
				if t.Type != nil {
					typeOffset = getMatcherIndex(t.Type)
				}
				overloadOpenTypes[i] = openType{
					name:       t.Name,
					typeOffset: typeOffset,
				}
			}

			overloadOpenNumbers := make([]keyedMapItem, len(o.OpenNumbers))
			for i, t := range o.OpenNumbers {
				openNumberIndex[t] = i
				overloadOpenNumbers[i] = openNumber{
					name: t.GetName(),
				}
			}

			var overloadParameters []keyedMapItem
			for _, p := range o.Parameters {
				paramTypeStack := []keyedMapItem{}
				var pushTypes func(usage sem.NamedUsage)
				pushTypes = func(usage sem.NamedUsage) {
					idx := getMatcherIndex(usage.Target)
					paramTypeStack = append(paramTypeStack, index(idx))
					for _, arg := range usage.TemplateArguments {
						pushTypes(arg)
					}
				}
				pushTypes(p.Type)
				overloadParameters = append(overloadParameters, parameter{
					typeStackOffset: typeStack.add(paramTypeStack...),
				})
			}

			firstOverloadIndex[f] = overloads.add(overload{
				numParameters:     len(overloadParameters),
				numOpenTypes:      len(overloadOpenTypes),
				numOpenNumbers:    len(overloadOpenNumbers),
				openTypesOffset:   openTypes.add(overloadOpenTypes...),
				openNumbersOffset: openNumbers.add(overloadOpenNumbers...),
				parametersOffset:  parameters.add(overloadParameters...),
			})
		}
	}

	fmt.Fprintln(w, "constexpr uint8_t kTypeStacks[] = {")
	fmt.Fprint(w, typeStack)
	fmt.Fprintln(w, "};")
	fmt.Fprintln(w)
	fmt.Fprintln(w, "constexpr ParameterInfo kParameters[] = {")
	fmt.Fprint(w, parameters)
	fmt.Fprintln(w, "};")
	fmt.Fprintln(w)
	fmt.Fprintln(w, "constexpr OpenTypeInfo kOpenTypes[] = {")
	fmt.Fprint(w, openTypes)
	fmt.Fprintln(w, "};")
	fmt.Fprintln(w)
	fmt.Fprintln(w, "constexpr OpenNumberInfo kOpenNumbers[] = {")
	fmt.Fprint(w, openNumbers)
	fmt.Fprintln(w, "};")
	fmt.Fprintln(w)
	fmt.Fprintln(w, "constexpr OverloadInfo kOverloads[] = {")
	fmt.Fprint(w, overloads)
	fmt.Fprintln(w, "};")
	fmt.Fprintf(w, "constexpr IntrinsicInfo kIntrinsicTableData[%v] = {\n", len(s.Functions))
	for i, f := range s.Functions {
		fmt.Fprintf(w, "  { /* [%v] %v */\n", i, functionInfo(f.Name))
		fmt.Fprintf(w, "    /* num overloads */ %v,\n", len(f.Overloads))
		fmt.Fprintf(w, "    /* overloads */ &kOverloads[%v],\n", firstOverloadIndex[f])
		fmt.Fprintf(w, "  },\n")
	}
	fmt.Fprintf(w, "};\n")
	return nil
}

type openType struct {
	name       string
	typeOffset int
}

func (t openType) write(w io.Writer, i int) {
	fmt.Fprintf(w, "  { /* [%v] */\n", i)
	fmt.Fprintf(w, "    /* name */ \"%v\",\n", t.name)
	if t.typeOffset >= 0 {
		fmt.Fprintf(w, "    /* type matcher */ %v,\n", t.typeOffset)
	} else {
		fmt.Fprintf(w, "    /* type matcher */ kNoMatcher,\n")
	}
	fmt.Fprintf(w, "  },\n")
}

type openNumber struct {
	name string
}

func (t openNumber) write(w io.Writer, i int) {
	fmt.Fprintf(w, "  { /* [%v] */\n", i)
	fmt.Fprintf(w, "    /* name */ \"%v\",\n", t.name)
	fmt.Fprintf(w, "  },\n")
}

type overload struct {
	numParameters     int
	numOpenTypes      int
	numOpenNumbers    int
	openTypesOffset   int
	openNumbersOffset int
	parametersOffset  int
}

func (t overload) write(w io.Writer, i int) {
	fmt.Fprintf(w, "  { /* [%v] */\n", i)
	fmt.Fprintf(w, "    /* num parameters */ %v,\n", t.numParameters)
	fmt.Fprintf(w, "    /* num open types */ %v,\n", t.numOpenTypes)
	fmt.Fprintf(w, "    /* num open numbers */ %v,\n", t.numOpenNumbers)
	if t.openTypesOffset >= 0 {
		fmt.Fprintf(w, "    /* open types */ &kOpenTypes[%v],\n", t.openTypesOffset)
	} else {
		fmt.Fprintf(w, "    /* open types */ nullptr,\n")
	}
	if t.openNumbersOffset >= 0 {
		fmt.Fprintf(w, "    /* open numbers */ &kOpenNumbers[%v],\n", t.openNumbersOffset)
	} else {
		fmt.Fprintf(w, "    /* open numbers */ nullptr,\n")
	}
	if t.parametersOffset >= 0 {
		fmt.Fprintf(w, "    /* parameters */ &kParameters[%v],\n", t.parametersOffset)
	} else {
		fmt.Fprintf(w, "    /* parameters */ nullptr,\n")
	}
	fmt.Fprintf(w, "  },\n")
}

type parameter struct {
	typeStackOffset int
}

func (t parameter) write(w io.Writer, i int) {
	fmt.Fprintf(w, "  { /* [%v] */\n", i)
	fmt.Fprintf(w, "    /* typeStack */ &kTypeStacks[%v],\n", t.typeStackOffset)
	fmt.Fprintf(w, "  },\n")
}

type index int

func (t index) write(w io.Writer, i int) {
	fmt.Fprintf(w, "  /* %d */ %d,\n", i, t)
}

type keyedMapItem interface {
	write(io.Writer, int)
}

type keyedMap struct {
	index map[string]int
	list  []keyedMapItem
}

func (m *keyedMap) add(items ...keyedMapItem) int {
	if len(items) == 0 {
		return -1
	}
	if m.index == nil {
		m.index = map[string]int{}
	}

	sb := &strings.Builder{}
	for _, item := range items {
		item.write(sb, 0)
	}
	key := sb.String()

	if idx, found := m.index[key]; found {
		return idx
	}

	idx := len(m.list)
	m.index[key] = idx
	m.list = append(m.list, items...)
	return idx
}

// Format implements the fmt.Formatter interface
func (m keyedMap) Format(w fmt.State, verb rune) {
	for i, item := range m.list {
		item.write(w, i)
	}
}

func builderName(n string) string {
	return n + "_builder"
}
func matcherName(n string) string {
	return n + "_matcher"
}
func functionInfo(n string) string {
	return "k" + strings.Title(n) + "Info"
}
