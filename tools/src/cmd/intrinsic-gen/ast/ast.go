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

package ast

import (
	"fmt"
	"io"
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/tok"
)

// AST is the parsed syntax tree of the intrinsic definition file
type AST struct {
	Enums     []EnumDecl
	Types     []TypeDecl
	Matchers  []MatcherDecl
	Functions []FunctionDecl
}

func (a AST) String() string {
	sb := strings.Builder{}
	for _, e := range a.Enums {
		e.print(&sb)
		fmt.Fprintln(&sb)
	}
	for _, p := range a.Types {
		p.print(&sb)
		fmt.Fprintln(&sb)
	}
	for _, m := range a.Matchers {
		m.print(&sb)
		fmt.Fprintln(&sb)
	}
	for _, f := range a.Functions {
		f.print(&sb)
		fmt.Fprintln(&sb)
	}
	return sb.String()
}

// EnumDecl describes an enumerator
type EnumDecl struct {
	Source  tok.Source
	Name    string
	Entries []string
}

func (e EnumDecl) print(w io.Writer) {
	fmt.Fprintf(w, "enum %v {\n", e.Name)
	for _, e := range e.Entries {
		fmt.Fprintf(w, "  %s\n", e)
	}
	fmt.Fprintf(w, "}\n")
}

// MatcherDecl describes a matcher declaration
type MatcherDecl struct {
	Source  tok.Source
	Name    string
	Options MatcherOptions
}

func (m MatcherDecl) print(w io.Writer) {
	fmt.Fprintf(w, "match %v", m.Name)
	fmt.Fprintf(w, ": ")
	m.Options.print(w)
}

// FunctionDecl describes a function declaration
type FunctionDecl struct {
	Source         tok.Source
	Name           string
	TemplateParams TemplateParams
	Parameters     Parameters
	ReturnType     *TemplatedName
}

func (f FunctionDecl) print(w io.Writer) {
	fmt.Fprintf(w, "fn %v", f.Name)
	f.TemplateParams.print(w)
	f.Parameters.print(w)
	if f.ReturnType != nil {
		fmt.Fprintf(w, " -> ")
		f.ReturnType.print(w)
	}
}

// Parameters is a list of parameter
type Parameters []Parameter

func (l Parameters) print(w io.Writer) {
	fmt.Fprintf(w, "(")
	for i, p := range l {
		if i > 0 {
			fmt.Fprintf(w, ", ")
		}
		p.print(w)
	}
	fmt.Fprintf(w, ")")
}

// Parameter describes a single parameter of a function
type Parameter struct {
	Source tok.Source
	Name   string
	Type   TemplatedName
}

func (p Parameter) print(w io.Writer) {
	if p.Name != "" {
		fmt.Fprintf(w, "%v ", p.Name)
	}
	p.Type.print(w)
}

// MatcherOptions is a list of TemplatedName
type MatcherOptions []TemplatedName

func (o MatcherOptions) print(w io.Writer) {
	for i, mo := range o {
		if i > 0 {
			fmt.Fprintf(w, " | ")
		}
		mo.print(w)
	}
}

// TemplatedName is an identifier with optional templated arguments
// Example:
//  vec<N, T>
type TemplatedName struct {
	Source       tok.Source
	Name         string
	TemplateArgs []TemplatedName
}

func (t TemplatedName) print(w io.Writer) {
	fmt.Fprintf(w, "%v", t.Name)
	if len(t.TemplateArgs) > 0 {
		fmt.Fprintf(w, "<")
		for i, a := range t.TemplateArgs {
			if i > 0 {
				fmt.Fprintf(w, ", ")
			}
			a.print(w)
		}
		fmt.Fprintf(w, ">")
	}
}

// TypeDecl describes a type declaration
type TypeDecl struct {
	Source         tok.Source
	Name           string
	TemplateParams TemplateParams
}

func (p TypeDecl) print(w io.Writer) {
	fmt.Fprintf(w, "type %v", p.Name)
	p.TemplateParams.print(w)
}

// TemplateParams is a list of TemplateParam
// Example:
//   <A, B : TyB>
type TemplateParams []TemplateParam

func (p TemplateParams) print(w io.Writer) {
	if len(p) > 0 {
		fmt.Fprintf(w, "<")
		for i, tp := range p {
			if i > 0 {
				fmt.Fprintf(w, ", ")
			}
			tp.print(w)
		}
		fmt.Fprintf(w, ">")
	}
}

// TemplateParam describes a template parameter with optional type
// Example:
//   <Name>
//   <Name: Type>
type TemplateParam struct {
	Source tok.Source
	Name   string
	Type   TemplatedName // Optional
}

func (t TemplateParam) print(w io.Writer) {
	fmt.Fprintf(w, "%v", t.Name)
	if t.Type.Name != "" {
		fmt.Fprintf(w, " : ")
		t.Type.print(w)
	}
}
