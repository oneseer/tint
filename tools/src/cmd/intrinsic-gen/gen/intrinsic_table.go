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
		matchArgDecls := make([]string, len(t.TemplateParams))
		argFailedMatch := make([]string, len(t.TemplateParams))
		stringArgDecls := make([]string, len(t.TemplateParams))
		templateArgs := make([]string, len(t.TemplateParams))
		name := t.Name
		if len(t.TemplateParams) > 0 {
			for i, p := range t.TemplateParams {
				switch p := p.(type) {
				case *sem.TemplateTypeParam:
					matchArgDecls[i] = fmt.Sprintf("const sem::Type* %v = nullptr", p.Name)
					argFailedMatch[i] = fmt.Sprintf("%v == nullptr", p.Name)
					stringArgDecls[i] = fmt.Sprintf("const std::string %v = state.TypeName()", p.Name)
					templateArgs[i] = p.Name
				case *sem.TemplateNumberParam, *sem.TemplateEnumParam:
					matchArgDecls[i] = fmt.Sprintf("Number %v", p.GetName())
					argFailedMatch[i] = fmt.Sprintf("!%v.IsValid()", p.GetName())
					stringArgDecls[i] = fmt.Sprintf("const std::string %v = state.NumberName()", p.GetName())
					templateArgs[i] = p.GetName()
				}
			}
			name += "<" + strings.Join(templateArgs, ", ") + ">"
		}

		class := builderName(t.Name)
		fmt.Fprintf(w, `/// TypeMatcher for '%v' types
class %v : public TypeMatcher {
 public:
  /// Checks whether the given type matches the matcher rules.
  /// Match may close open types and numbers in state.
  /// @param state the MatchState
  /// @param type the type to match
  /// @returns the canonicalized type on match, otherwise nullptr
  const sem::Type* Match(MatchState& state, const sem::Type* type) const override;
  /// @param state the MatchState
  /// @return a string representation of the matcher.
  std::string String(MatchState& state) const override;
};

`, t.Name, class)

		fmt.Fprintf(w, "const sem::Type* %v::Match(MatchState& state, const sem::Type* ty) const {\n", class)
		for _, d := range matchArgDecls {
			fmt.Fprintf(w, "  %v;\n", d)
		}
		fmt.Fprintf(w, "  if (!match_%v(%v)) {\n", t.Name, strings.Join(append([]string{"ty"}, templateArgs...), ", "))
		fmt.Fprintf(w, "    return nullptr;\n")
		fmt.Fprintf(w, "  }\n")
		for i, a := range templateArgs {
			fmt.Fprintf(w, "  %[1]v = state.Match(%[1]v);\n", a)
			fmt.Fprintf(w, "  if (%v) {\n", argFailedMatch[i])
			fmt.Fprintf(w, "    return nullptr;\n")
			fmt.Fprintf(w, "  }\n")
		}
		fmt.Fprintf(w, "  return build_%v(%v);\n", t.Name, strings.Join(append([]string{"state"}, templateArgs...), ", "))
		fmt.Fprintf(w, "}\n")
		fmt.Fprintf(w, "\n")

		if t.DisplayName != "" {
			fmt.Fprintf(w, "std::string %v::String(MatchState& state) const {\n", class)
			for _, d := range stringArgDecls {
				fmt.Fprintf(w, "  %v;\n", d)
			}
			parts := []string{}
			pending := strings.Builder{}
			for _, r := range t.DisplayName {
				switch r {
				case '{':
					if pending.Len() > 0 {
						parts = append(parts, fmt.Sprintf(`"%v"`, pending.String()))
						pending.Reset()
					}
				case '}':
					if pending.Len() > 0 {
						parts = append(parts, pending.String())
						pending.Reset()
					}
				default:
					pending.WriteRune(r)
				}
			}
			if pending.Len() > 0 {
				parts = append(parts, fmt.Sprintf(`"%v"`, pending.String()))
			}
			if len(parts) > 0 {
				fmt.Fprintf(w, "  std::stringstream ss;\n")
				fmt.Fprintf(w, "  ss << %v;\n", strings.Join(parts, " << "))
				fmt.Fprintf(w, "  return ss.str();\n")
			} else {
				fmt.Fprintf(w, "  return \"\";\n")
			}
			fmt.Fprintf(w, "}\n")
		} else {
			if len(t.TemplateParams) > 0 {
				fmt.Fprintf(w, "std::string %v::String(MatchState& state) const {\n", class)
				for _, d := range stringArgDecls {
					fmt.Fprintf(w, "  %v;\n", d)
				}
				fmt.Fprintf(w, `  return "%v<"`, t.Name)
				for i, s := range t.TemplateParams {
					if i > 0 {
						fmt.Fprintf(w, ` + ", "`)
					}
					fmt.Fprintf(w, " + %v", s.GetName())
				}
				fmt.Fprintf(w, " + \">\";\n")
				fmt.Fprintf(w, "}\n")
			} else {
				fmt.Fprintf(w, "std::string %v::String(MatchState&) const {\n", class)
				fmt.Fprintf(w, "  return \"%v\";\n", t.Name)
				fmt.Fprintf(w, "}\n")
			}
		}
		fmt.Fprintf(w, "\n")
	}
	for _, m := range s.TypeMatchers {
		class := matcherName(m.Name)
		fmt.Fprintf(w, `/// TypeMatcher for '%v'
class %v : public TypeMatcher {
 public:
  /// Checks whether the given type matches the matcher rules.
  /// Match may close open types and numbers in state.
  /// @param state the MatchState
  /// @param type the type to match
  /// @returns the canonicalized type on match, otherwise nullptr
  const sem::Type* Match(MatchState& state, const sem::Type* type) const override;
  /// @param state the MatchState
  /// @return a string representation of the matcher.
  std::string String(MatchState& state) const override;
};

`, m.Name, class)
		fmt.Fprintf(w, "const sem::Type* %v::Match(MatchState& state, const sem::Type* ty) const {\n", class)
		for _, t := range m.Types {
			fmt.Fprintf(w, "  if (match_%v(ty)) {\n", t.Name)
			fmt.Fprintf(w, "    return build_%v(state);\n", t.Name)
			fmt.Fprintf(w, "  }\n")
		}
		fmt.Fprintf(w, "  return nullptr;\n")
		fmt.Fprintf(w, "}\n")
		fmt.Fprintf(w, "\n")
		fmt.Fprintf(w, "std::string %v::String(MatchState&) const {\n", class)
		fmt.Fprintf(w, `  return "`)
		for i, t := range m.Types {
			if i > 0 {
				if i == len(m.Types)-1 {
					fmt.Fprintf(w, " or ")
				} else {
					fmt.Fprintf(w, ", ")
				}
			}
			fmt.Fprint(w, t.Name)
		}
		fmt.Fprintf(w, "\";\n")
		fmt.Fprintf(w, "}\n")
		fmt.Fprintf(w, "\n")
	}
	for _, m := range s.EnumMatchers {
		class := matcherName(m.Name)
		fmt.Fprintf(w, `/// NumberMatcher for %v enums
class %v : public NumberMatcher {`, m.Name, class)
		fmt.Fprint(w, `
 public:
  /// @param state the MatchState
  /// @param number the enum value as a Number
  /// @return true if the enum value matches the set
  Number Match(MatchState& state, Number number) const override;`)
		fmt.Fprint(w, `
  /// @param state the MatchState
  /// @return a string representation of the matcher.
  std::string String(MatchState& state) const override;
};

`)
		fmt.Fprintf(w, "Number %v::Match(MatchState&, Number number) const {\n", class)
		if len(m.Options) == 1 {
			fmt.Fprintf(w, "  if (number.IsAny() || number.Value() == static_cast<uint32_t>(%v)) {\n", enumEntryName(m.Options[0]))
			fmt.Fprintf(w, "    return Number(%v);\n", enumEntryName(m.Options[0]))
			fmt.Fprintf(w, "  }\n")
			fmt.Fprintf(w, "  return Number();\n")
		} else {
			fmt.Fprintf(w, "  switch (static_cast<%v>(number.Value())) {\n", enumName(m.Enum))
			for _, o := range m.Options {
				fmt.Fprintf(w, "    case %v: \n", enumEntryName(o))
			}
			fmt.Fprintf(w, "      return number;\n")
			fmt.Fprintf(w, "    default: \n")
			fmt.Fprintf(w, "      return Number();\n")
			fmt.Fprintf(w, "  }\n")
		}
		fmt.Fprintf(w, "}\n")
		fmt.Fprintf(w, "\n")
		fmt.Fprintf(w, "std::string %v::String(MatchState&) const {\n", class)
		fmt.Fprintf(w, "  return \"%v\";\n", m.Name)
		fmt.Fprintf(w, "}\n")
		fmt.Fprintf(w, "\n")
	}

	typeMatcherIndex := map[sem.Named]int{}
	numberMatcherIndex := map[sem.Named]int{}
	fmt.Fprintln(w, `
/// Matchers holds type and number matchers
class Matchers {`)
	fmt.Fprintln(w, " private:")
	for i := 0; i < s.MaxOpenTypes; i++ {
		fmt.Fprintf(w, "  OpenTypeMatcher open_type_%d_{%d};\n", i, i)
	}
	for i := 0; i < s.MaxOpenNumbers; i++ {
		fmt.Fprintf(w, "  OpenNumberMatcher open_number_%d_{%d};\n", i, i)
	}
	for _, t := range s.Types {
		name := builderName(t.Name)
		fmt.Fprintf(w, "  %v %v_;\n", name, name)
	}
	for _, m := range s.TypeMatchers {
		name := matcherName(m.Name)
		fmt.Fprintf(w, "  %v %v_;\n", name, name)
	}
	for _, m := range s.EnumMatchers {
		name := matcherName(m.Name)
		fmt.Fprintf(w, "  %v %v_;\n", name, name)
	}
	fmt.Fprintf(w, " public:\n")
	fmt.Fprintf(w, "\n")
	fmt.Fprintf(w, "   /// Constructor\n")
	fmt.Fprintf(w, "   Matchers();\n")
	fmt.Fprintf(w, "\n")
	fmt.Fprintf(w, "   /// Destructor\n")
	fmt.Fprintf(w, "   ~Matchers();\n")
	fmt.Fprintf(w, "\n")
	fmt.Fprintf(w, "  /// The type matchers\n")
	fmt.Fprintf(w, "  TypeMatcher const * const type[%v] = {\n",
		s.MaxOpenTypes+len(s.Types)+len(s.TypeMatchers))
	for i := 0; i < s.MaxOpenTypes; i++ {
		fmt.Fprintf(w, "    /* [%v] */ &open_type_%d_,\n", i, i)
	}
	for _, m := range s.Types {
		idx := s.MaxOpenTypes + len(typeMatcherIndex)
		fmt.Fprintf(w, "    /* [%v] */ &%v_,\n", idx, builderName(m.Name))
		typeMatcherIndex[m] = idx
	}
	for _, m := range s.TypeMatchers {
		idx := s.MaxOpenTypes + len(typeMatcherIndex)
		fmt.Fprintf(w, "    /* [%v] */ &%v_,\n", idx, matcherName(m.Name))
		typeMatcherIndex[m] = idx
	}
	fmt.Fprintf(w, "  };\n")
	fmt.Fprintf(w, "\n")
	fmt.Fprintf(w, "  /// The number matchers\n")
	fmt.Fprintf(w, "  NumberMatcher const * const number[%v] = {\n",
		s.MaxOpenNumbers+len(s.EnumMatchers))
	for i := 0; i < s.MaxOpenNumbers; i++ {
		fmt.Fprintf(w, "    /* [%v] */ &open_number_%d_,\n", i, i)
	}
	for _, m := range s.EnumMatchers {
		idx := s.MaxOpenNumbers + len(numberMatcherIndex)
		fmt.Fprintf(w, "    /* [%v] */ &%v_,\n", idx, matcherName(m.Name))
		numberMatcherIndex[m] = idx
	}
	fmt.Fprintf(w, "  };\n")
	fmt.Fprintf(w, "};\n")
	fmt.Fprintf(w, "\n")
	fmt.Fprintf(w, "Matchers::Matchers() = default;\n")
	fmt.Fprintf(w, "Matchers::~Matchers() = default;\n")

	fmt.Fprintln(w, `
/// ParameterInfo describes a parameter
struct ParameterInfo {
	/// The parameter usage (parameter name in definition file)
	ParameterUsage const usage;

	/// Pointer to a list of matcher indices that index on Matchers::type and
	/// Matchers::number. These indices are consumed by the matchers themselves.
	/// The first index is always a TypeMatcher.
	uint8_t const * const matcher_indices;
};

/// Index value used for open types / numbers that do not have a contraint
constexpr uint8_t kNoMatcher = 255;

/// OpenTypeInfo describes an open type
struct OpenTypeInfo {
	/// Name of the open type (e.g. 'T')
	const char* name;
	/// Optional type matcher constraint.
	/// Either an index in Matchers::type, or kNoMatcher
	uint8_t const matcher_index;
};

/// OpenNumberInfo describes an open number
struct OpenNumberInfo {
	/// Name of the open number (e.g. 'N')
	const char* name;
	/// Optional number matcher constraint.
	/// Either an index in Matchers::number, or kNoMatcher
	uint8_t const matcher_index;
};

/// OverloadInfo describes a single function overload
struct OverloadInfo {
  /// Total number of parameters for the overload
  uint8_t const num_parameters;
  /// Total number of open types for the overload
  uint8_t const num_open_types;
  /// Total number of open numbers for the overload
  uint8_t const num_open_numbers;
  /// Pointer to the first open type
  OpenTypeInfo const * const open_types;
  /// Pointer to the first open number
  OpenNumberInfo const * const open_numbers;
  /// Pointer to the first parameter
  ParameterInfo const * const parameters;
  /// Pointer to a list of matcher indices that index on Matchers::type and
  /// Matchers::number, used to build the return type. If the function has no
  /// return type then this is null.
  uint8_t const * const return_matcher_indices;
};

/// IntrinsicInfo describes an intrinsic function
struct IntrinsicInfo {
  /// Number of overloads of the intrinsic function
  uint8_t const num_overloads;
  /// Pointer to the start of the overloads for the function
  OverloadInfo const* const overloads;
};`)

	fmt.Fprintln(w)

	openTypes := keyedMap{}
	openNumbers := keyedMap{}
	overloads := keyedMap{}
	parameters := keyedMap{}
	matcherIndices := keyedMap{}

	firstOverloadIndex := map[*sem.Function]int{}
	for _, f := range s.Functions {
		var functionOverloads []keyedMapItem
		for _, o := range f.Overloads {
			openTypeIndex := map[sem.TemplateParam]int{}
			openNumberIndex := map[sem.TemplateParam]int{}

			getMatcherIndex := func(n sem.Named) int {
				switch n := n.(type) {
				case *sem.Type, *sem.TypeMatcher:
					if i, ok := typeMatcherIndex[n]; ok {
						return i
					}
					panic(fmt.Errorf("matcherIndex missing entry for %v %T", n.GetName(), n))
				case *sem.TemplateTypeParam:
					if i, ok := openTypeIndex[n]; ok {
						return i
					}
					panic(fmt.Errorf("openTypeIndex missing entry for %v %T", n.Name, n))
				case *sem.EnumMatcher:
					if i, ok := numberMatcherIndex[n]; ok {
						return i
					}
					panic(fmt.Errorf("matcherIndex missing entry for %v %T", n.GetName(), n))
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
				matcherIndex := -1
				if t.Type != nil {
					matcherIndex = getMatcherIndex(t.Type)
				}
				overloadOpenTypes[i] = openType{
					name:         t.Name,
					matcherIndex: matcherIndex,
				}
			}

			overloadOpenNumbers := make([]keyedMapItem, len(o.OpenNumbers))
			for i, t := range o.OpenNumbers {
				openNumberIndex[t] = i
				matcherIndex := -1
				if e, ok := t.(*sem.TemplateEnumParam); ok && e.Matcher != nil {
					matcherIndex = getMatcherIndex(e.Matcher)
				}
				overloadOpenNumbers[i] = openNumber{
					name:         t.GetName(),
					matcherIndex: matcherIndex,
				}
			}

			var collectMatcherIndices func(fqn sem.FullyQualifiedName) []keyedMapItem
			collectMatcherIndices = func(fqn sem.FullyQualifiedName) []keyedMapItem {
				idx := getMatcherIndex(fqn.Target)
				out := []keyedMapItem{index(idx)}
				for _, arg := range fqn.TemplateArguments {
					out = append(out, collectMatcherIndices(arg)...)
				}
				return out
			}

			var overloadParameters []keyedMapItem
			for _, p := range o.Parameters {
				indices := collectMatcherIndices(p.Type)
				overloadParameters = append(overloadParameters, parameter{
					usage:                p.Name,
					matcherIndicesOffset: matcherIndices.add(indices...),
				})
			}

			var overloadReturnMatcherIndices []keyedMapItem
			if o.ReturnType != nil {
				overloadReturnMatcherIndices = collectMatcherIndices(*o.ReturnType)
			}

			functionOverloads = append(functionOverloads, overload{
				numParameters:        len(overloadParameters),
				numOpenTypes:         len(overloadOpenTypes),
				numOpenNumbers:       len(overloadOpenNumbers),
				openTypesOffset:      openTypes.add(overloadOpenTypes...),
				openNumbersOffset:    openNumbers.add(overloadOpenNumbers...),
				parametersOffset:     parameters.add(overloadParameters...),
				returnMatcherIndices: matcherIndices.add(overloadReturnMatcherIndices...),
			})
		}

		firstOverloadIndex[f] = overloads.add(functionOverloads...)
	}

	fmt.Fprintln(w, "constexpr uint8_t kMatcherIndices[] = {")
	fmt.Fprint(w, matcherIndices)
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
	fmt.Fprintf(w, "constexpr IntrinsicInfo kIntrinsics[%v] = {\n", len(s.Functions))
	for i, f := range s.Functions {
		fmt.Fprintf(w, "  { /* [%v] */\n", i)
		for _, o := range f.Overloads {
			fmt.Fprintf(w, "    /* %v */\n", o.Decl)
		}
		fmt.Fprintf(w, "    /* num overloads */ %v,\n", len(f.Overloads))
		fmt.Fprintf(w, "    /* overloads */ &kOverloads[%v],\n", firstOverloadIndex[f])
		fmt.Fprintf(w, "  },\n")
	}
	fmt.Fprintf(w, "};\n")
	return nil
}

type openType struct {
	name         string
	matcherIndex int
}

func (t openType) write(w io.Writer, i int) {
	fmt.Fprintf(w, "  { /* [%v] */\n", i)
	fmt.Fprintf(w, "    /* name */ \"%v\",\n", t.name)
	if t.matcherIndex >= 0 {
		fmt.Fprintf(w, "    /* matcher index */ %v,\n", t.matcherIndex)
	} else {
		fmt.Fprintf(w, "    /* matcher index */ kNoMatcher,\n")
	}
	fmt.Fprintf(w, "  },\n")
}

type openNumber struct {
	name         string
	matcherIndex int
}

func (t openNumber) write(w io.Writer, i int) {
	fmt.Fprintf(w, "  { /* [%v] */\n", i)
	fmt.Fprintf(w, "    /* name */ \"%v\",\n", t.name)
	if t.matcherIndex >= 0 {
		fmt.Fprintf(w, "    /* matcher index */ %v,\n", t.matcherIndex)
	} else {
		fmt.Fprintf(w, "    /* matcher index */ kNoMatcher,\n")
	}
	fmt.Fprintf(w, "  },\n")
}

type overload struct {
	numParameters        int
	numOpenTypes         int
	numOpenNumbers       int
	openTypesOffset      int
	openNumbersOffset    int
	parametersOffset     int
	returnMatcherIndices int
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
	if t.returnMatcherIndices >= 0 {
		fmt.Fprintf(w, "    /* return matcher indices */ &kMatcherIndices[%v],\n", t.returnMatcherIndices)
	} else {
		fmt.Fprintf(w, "    /* return matcher indices */ nullptr,\n")
	}
	fmt.Fprintf(w, "  },\n")
}

type parameter struct {
	usage                string
	matcherIndicesOffset int
}

func (t parameter) write(w io.Writer, i int) {
	fmt.Fprintf(w, "  { /* [%v] */\n", i)
	if t.usage != "" {
		fmt.Fprintf(w, "    /* usage */ ParameterUsage::%v,\n", parameterUsage(t.usage))
	} else {
		fmt.Fprintf(w, "    /* usage */ ParameterUsage::kNone,\n")
	}
	fmt.Fprintf(w, "    /* matcher indices */ &kMatcherIndices[%v],\n", t.matcherIndicesOffset)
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
