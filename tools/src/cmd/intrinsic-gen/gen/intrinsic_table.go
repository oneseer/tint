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
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/lut"
	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/sem"
)

type IntrinsicTable struct {
	Sem                *sem.Sem
	TypeMatcherIndex   map[sem.Named]int
	NumberMatcherIndex map[sem.Named]int
	MatcherIndices     Indices
	OpenTypes          OpenTypes
	OpenNumbers        OpenNumbers
	Parameters         Parameters
	Overloads          Overloads

	Functions []Function
}

type Indices struct {
	Items      []int
	Compressor lut.Compressor
}

func (l *Indices) Add(items ...int) *int {
	offset := l.Compressor.AddSequence(len(l.Items), len(items))
	l.Items = append(l.Items, items...)
	return offset
}

type OpenTypes struct {
	Items      []OpenType
	Compressor lut.Compressor
}

func (l *OpenTypes) Add(items ...OpenType) *int {
	offset := l.Compressor.AddSequence(len(l.Items), len(items))
	l.Items = append(l.Items, items...)
	return offset
}

type OpenNumbers struct {
	Items      []OpenNumber
	Compressor lut.Compressor
}

func (l *OpenNumbers) Add(items ...OpenNumber) *int {
	offset := l.Compressor.AddSequence(len(l.Items), len(items))
	l.Items = append(l.Items, items...)
	return offset
}

type Parameters struct {
	Items      []Parameter
	Compressor lut.Compressor
}

func (l *Parameters) Add(items ...Parameter) *int {
	offset := l.Compressor.AddSequence(len(l.Items), len(items))
	l.Items = append(l.Items, items...)
	return offset
}

type Overloads struct {
	Items      []Overload
	Compressor lut.Compressor
}

func (l *Overloads) Add(items []Overload) *int {
	offset := l.Compressor.AddSequence(len(l.Items), len(items))
	l.Items = append(l.Items, items...)
	return offset
}

type OpenType struct {
	Name         string
	MatcherIndex int
}

type OpenNumber struct {
	Name         string
	MatcherIndex int
}

type Parameter struct {
	Usage                string
	MatcherIndicesOffset *int
}

type Overload struct {
	NumParameters              int
	NumOpenTypes               int
	NumOpenNumbers             int
	OpenTypesOffset            *int
	OpenNumbersOffset          *int
	ParametersOffset           *int
	ReturnMatcherIndicesOffset *int
}

type Function struct {
	OverloadDescriptions []string
	NumOverloads         int
	OverloadsOffset      *int
}

// Calculate the indices of the TypeMatcher and NumberMatchers
func (t *IntrinsicTable) calculateIndices(s *sem.Sem) {
	for _, m := range s.Types {
		idx := s.MaxOpenTypes + len(t.TypeMatcherIndex)
		t.TypeMatcherIndex[m] = idx
	}
	for _, m := range s.TypeMatchers {
		idx := s.MaxOpenTypes + len(t.TypeMatcherIndex)
		t.TypeMatcherIndex[m] = idx
	}
	for _, m := range s.EnumMatchers {
		idx := s.MaxOpenNumbers + len(t.NumberMatcherIndex)
		t.NumberMatcherIndex[m] = idx
	}
}

func (t *IntrinsicTable) buildOverload(o *sem.Overload) (Overload, error) {
	b := overloadBuilder{
		t:               t,
		openTypeIndex:   map[sem.TemplateParam]int{},
		openNumberIndex: map[sem.TemplateParam]int{},
	}
	if err := b.buildOpenTypes(o); err != nil {
		return Overload{}, err
	}
	if err := b.buildOpenNumbers(o); err != nil {
		return Overload{}, err
	}
	if err := b.buildParameters(o); err != nil {
		return Overload{}, err
	}
	if err := b.buildReturnType(o); err != nil {
		return Overload{}, err
	}

	openTypesOffset := t.OpenTypes.Add(b.openTypes...)
	openNumbersOffset := t.OpenNumbers.Add(b.openNumbers...)
	parametersOffset := t.Parameters.Add(b.parameters...)

	return Overload{
		NumParameters:              len(b.parameters),
		NumOpenTypes:               len(b.openTypes),
		NumOpenNumbers:             len(b.openNumbers),
		OpenTypesOffset:            openTypesOffset,
		OpenNumbersOffset:          openNumbersOffset,
		ParametersOffset:           parametersOffset,
		ReturnMatcherIndicesOffset: b.returnTypeMatcherIndicesOffset,
	}, nil
}

type overloadBuilder struct {
	t                              *IntrinsicTable
	openTypeIndex                  map[sem.TemplateParam]int
	openNumberIndex                map[sem.TemplateParam]int
	openTypes                      []OpenType
	openNumbers                    []OpenNumber
	parameters                     []Parameter
	returnTypeMatcherIndicesOffset *int
}

func (b *overloadBuilder) buildOpenTypes(o *sem.Overload) error {
	b.openTypes = make([]OpenType, len(o.OpenTypes))
	for i, t := range o.OpenTypes {
		b.openTypeIndex[t] = i
		matcherIndex := -1
		if t.Type != nil {
			var err error
			matcherIndex, err = b.matcherIndex(t.Type)
			if err != nil {
				return err
			}
		}
		b.openTypes[i] = OpenType{
			Name:         t.Name,
			MatcherIndex: matcherIndex,
		}
	}
	return nil
}

func (b *overloadBuilder) buildOpenNumbers(o *sem.Overload) error {
	b.openNumbers = make([]OpenNumber, len(o.OpenNumbers))
	for i, t := range o.OpenNumbers {
		b.openNumberIndex[t] = i
		matcherIndex := -1
		if e, ok := t.(*sem.TemplateEnumParam); ok && e.Matcher != nil {
			var err error
			matcherIndex, err = b.matcherIndex(e.Matcher)
			if err != nil {
				return err
			}
		}
		b.openNumbers[i] = OpenNumber{
			Name:         t.GetName(),
			MatcherIndex: matcherIndex,
		}
	}
	return nil
}

func (b *overloadBuilder) buildParameters(o *sem.Overload) error {
	b.parameters = make([]Parameter, len(o.Parameters))
	for i, p := range o.Parameters {
		indices, err := b.collectMatcherIndices(p.Type)
		if err != nil {
			return err
		}

		b.parameters[i] = Parameter{
			Usage:                p.Name,
			MatcherIndicesOffset: b.t.MatcherIndices.Add(indices...),
		}
	}
	return nil
}

func (b *overloadBuilder) buildReturnType(o *sem.Overload) error {
	if o.ReturnType != nil {
		indices, err := b.collectMatcherIndices(*o.ReturnType)
		if err != nil {
			return err
		}
		b.returnTypeMatcherIndicesOffset = b.t.MatcherIndices.Add(indices...)
	}
	return nil
}

func (b *overloadBuilder) matcherIndex(n sem.Named) (int, error) {
	switch n := n.(type) {
	case *sem.Type, *sem.TypeMatcher:
		if i, ok := b.t.TypeMatcherIndex[n]; ok {
			return i, nil
		}
		return 0, fmt.Errorf("matcherIndex missing entry for %v %T", n.GetName(), n)
	case *sem.TemplateTypeParam:
		if i, ok := b.openTypeIndex[n]; ok {
			return i, nil
		}
		return 0, fmt.Errorf("openTypeIndex missing entry for %v %T", n.Name, n)
	case *sem.EnumMatcher:
		if i, ok := b.t.NumberMatcherIndex[n]; ok {
			return i, nil
		}
		return 0, fmt.Errorf("matcherIndex missing entry for %v %T", n.GetName(), n)
	case *sem.TemplateEnumParam:
		if i, ok := b.openNumberIndex[n]; ok {
			return i, nil
		}
		return 0, fmt.Errorf("openNumberIndex missing entry for %v %T", n, n)
	case *sem.TemplateNumberParam:
		if i, ok := b.openNumberIndex[n]; ok {
			return i, nil
		}
		return 0, fmt.Errorf("openNumberIndex missing entry for %v %T", n, n)
	default:
		return 0, fmt.Errorf("overload.matcherIndex() does not handle %v %T", n, n)
	}
}

func (b *overloadBuilder) collectMatcherIndices(fqn sem.FullyQualifiedName) ([]int, error) {
	idx, err := b.matcherIndex(fqn.Target)
	if err != nil {
		return nil, err
	}
	out := []int{idx}
	for _, arg := range fqn.TemplateArguments {
		indices, err := b.collectMatcherIndices(arg)
		if err != nil {
			return nil, err
		}
		out = append(out, indices...)
	}
	return out, nil
}

func buildIntrinsicTable(s *sem.Sem) (*IntrinsicTable, error) {
	table := IntrinsicTable{
		Sem:                s,
		TypeMatcherIndex:   map[sem.Named]int{},
		NumberMatcherIndex: map[sem.Named]int{},
	}
	table.MatcherIndices.Compressor = lut.NewCompressor(lut.SliceStorage(&table.MatcherIndices.Items))
	table.OpenTypes.Compressor = lut.NewCompressor(lut.SliceStorage(&table.OpenTypes.Items))
	table.OpenNumbers.Compressor = lut.NewCompressor(lut.SliceStorage(&table.OpenNumbers.Items))
	table.Parameters.Compressor = lut.NewCompressor(lut.SliceStorage(&table.Parameters.Items))
	table.Overloads.Compressor = lut.NewCompressor(lut.SliceStorage(&table.Overloads.Items))

	table.calculateIndices(s)

	for _, f := range s.Functions {
		overloads := make([]Overload, len(f.Overloads))
		overloadDescriptions := make([]string, len(f.Overloads))
		for i, o := range f.Overloads {
			overloadDescriptions[i] = fmt.Sprint(o.Decl)
			var err error
			if overloads[i], err = table.buildOverload(o); err != nil {
				return nil, err
			}
		}

		table.Functions = append(table.Functions, Function{
			OverloadDescriptions: overloadDescriptions,
			NumOverloads:         len(overloads),
			OverloadsOffset:      table.Overloads.Add(overloads),
		})
	}

	table.MatcherIndices.Compressor.Compact()
	table.OpenTypes.Compressor.Compact()
	table.OpenNumbers.Compressor.Compact()
	table.Parameters.Compressor.Compact()
	table.Overloads.Compressor.Compact()

	return &table, nil
}

func splitDisplayName(displayName string) []string {
	parts := []string{}
	pending := strings.Builder{}
	for _, r := range displayName {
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
	return parts
}
