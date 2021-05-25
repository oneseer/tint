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

package sem

import "dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/ast"

// Sem is the root of the semantic tree
type Sem struct {
	Types        map[string]*Type
	TypeMatchers map[string]*TypeMatcher
	EnumMatchers map[string]*EnumMatcher
	Functions    map[string]*Function
}

// New returns a newly created Sem
func New() *Sem {
	return &Sem{
		Types:        map[string]*Type{},
		TypeMatchers: map[string]*TypeMatcher{},
		EnumMatchers: map[string]*EnumMatcher{},
		Functions:    map[string]*Function{},
	}
}

type Kind interface {
	isKind()
}

var (
	KindType   = kind("type")
	KindNumber = kind("number")
)

type kind string

func (kind) isKind() {}

// Enum declares an enumerator
type Enum struct {
	Decl    ast.EnumDecl
	Name    string
	Entries []*EnumEntry
}

// Enum is its own kind
func (Enum) isKind() {}

// FindEntry returns the enum entry with the given name
func (e *Enum) FindEntry(name string) *EnumEntry {
	for _, entry := range e.Entries {
		if entry.Name == name {
			return entry
		}
	}
	return nil
}

// EnumEntry is an entry in an enumerator
type EnumEntry struct {
	Enum *Enum
	Name string
}

// Type declares a type
type Type struct {
	TemplateParams []TemplateParam
	Decl           ast.TypeDecl
	Name           string
}

// TypeMatcher declares a type matcher
type TypeMatcher struct {
	TemplateParams []TemplateParam
	Decl           ast.MatcherDecl
	Name           string
	Types          []*Type
}

// EnumMatcher declares a enum matcher
type EnumMatcher struct {
	TemplateParams []TemplateParam
	Decl           ast.MatcherDecl
	Name           string
	Enum           *Enum
	Options        []*EnumEntry
}

// MatcherCondition is a condition on a matcher option
type MatcherCondition struct {
	Int  int
	Enum *EnumEntry
}

// TemplateEnumParam is a template enum parameter
type TemplateEnumParam struct {
	Name string
	Enum *Enum
}

// TemplateTypeParam is a template type parameter
type TemplateTypeParam struct {
	Name string
	Type ResolvableType
}

// TemplateNumberParam is a template type parameter
type TemplateNumberParam struct {
	Name string
}

// Function describes the overloads of an intrinsic function
type Function struct {
	Name      string
	Overloads []Overload
}

// Overload describes a single overload of a function
type Overload struct {
	TemplateParams []TemplateParam
	ReturnType     ResolvableType
	Parameters     []Parameter
	Bindings       map[*TemplateTypeParam]*TemplateTypeParam
}

// Parameter describes a single parameter of a function overload
type Parameter struct {
	Name string
	Type ResolvableType
}

// TemplateParam is a TemplateEnumParam, TemplateTypeParam or TemplateNumberParam
type TemplateParam interface {
	isTemplateParam()
}

func (*TemplateEnumParam) isTemplateParam()   {}
func (*TemplateTypeParam) isTemplateParam()   {}
func (*TemplateNumberParam) isTemplateParam() {}

// ResolvableType is a Type, Matcher or TemplateTypeParam
type ResolvableType interface {
	Named // All resolvable types are also named
	isResolvableType()
}

func (*Type) isResolvableType()              {}
func (*TypeMatcher) isResolvableType()       {}
func (*TemplateTypeParam) isResolvableType() {}

// Named is something that can be looked up by name
type Named interface {
	isNamed()
}

func (*Enum) isNamed()                {}
func (*EnumEntry) isNamed()           {}
func (*Type) isNamed()                {}
func (*TypeMatcher) isNamed()         {}
func (*EnumMatcher) isNamed()         {}
func (*TemplateTypeParam) isNamed()   {}
func (*TemplateEnumParam) isNamed()   {}
func (*TemplateNumberParam) isNamed() {}
