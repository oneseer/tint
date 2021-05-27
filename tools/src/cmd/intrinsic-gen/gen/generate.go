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
	"reflect"
	"sort"
	"strings"
	"text/template"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/sem"
)

// Generate returns a string from the provided template and semantic
// information.
// See https://golang.org/pkg/text/template/ for documentation on the template
// syntax.
func Generate(s *sem.Sem, tmpl string) (string, error) {
	intrinsicTable, err := buildIntrinsicTable(s)
	if err != nil {
		return "", err
	}

	t := template.New("")
	t.Funcs(map[string]interface{}{
		"Map":                   func() Map { return newMap() },
		"Iterate":               iterate,
		"PascalCase":            pascalCase,
		"SplitDisplayName":      splitDisplayName,
		"IsTemplateTypeParam":   is(&sem.TemplateTypeParam{}),
		"IsTemplateNumberParam": is(&sem.TemplateNumberParam{}),
		"IsTemplateEnumParam":   is(&sem.TemplateEnumParam{}),
		"IsFirstIn":             isFirstIn,
		"IsLastIn":              isLastIn,
	})
	t, err = t.Parse(tmpl)
	if err != nil {
		return "", err
	}
	sb := strings.Builder{}
	err = t.Execute(&sb, map[string]interface{}{
		"Sem":             s,
		"IntrinsicTypes":  intrinsicTypes(s),
		"ParameterUsages": parameterUsages(s),
		"IntrinsicTable":  intrinsicTable,
	})
	if err != nil {
		return "", err
	}
	return sb.String(), nil
}

type EnumEntry struct {
	Name  string
	Entry string
}

type Map struct {
	i2o map[int]interface{}
	o2i map[interface{}]int
}

func newMap() Map {
	return Map{map[int]interface{}{}, map[interface{}]int{}}
}

func (m Map) Add(o interface{}) string {
	index := len(m.o2i)
	m.o2i[o] = index
	m.i2o[index] = o
	return ""
}

func (m Map) Index(i int) interface{} {
	return m.i2o[i]
}

func (m Map) Count() int {
	return len(m.i2o)
}

func intrinsicTypes(s *sem.Sem) []EnumEntry {
	out := make([]EnumEntry, len(s.Functions))
	for i, f := range s.Functions {
		out[i] = EnumEntry{
			Name:  f.Name,
			Entry: intrinsicType(f),
		}
	}
	return out
}

func parameterUsages(s *sem.Sem) []EnumEntry {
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

	out := make([]EnumEntry, 0, len(set))
	for usage := range set {
		out = append(out, EnumEntry{
			Name:  usage,
			Entry: parameterUsage(usage),
		})
	}
	sort.Slice(out, func(i, j int) bool { return out[i].Name < out[j].Name })
	return out
}

func is(ty interface{}) func(interface{}) bool {
	rty := reflect.TypeOf(ty)
	return func(v interface{}) bool {
		return reflect.TypeOf(v) == rty
	}
}

func isFirstIn(v, slice interface{}) bool {
	s := reflect.ValueOf(slice)
	count := s.Len()
	if count == 0 {
		return false
	}
	return s.Index(0).Interface() == v
}

func isLastIn(v, slice interface{}) bool {
	s := reflect.ValueOf(slice)
	count := s.Len()
	if count == 0 {
		return false
	}
	return s.Index(count-1).Interface() == v
}

func iterate(n int) []int {
	out := make([]int, n)
	for i := range out {
		out[i] = i
	}
	return out
}
