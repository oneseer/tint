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

package resolver

import (
	"fmt"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/ast"
	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/sem"
	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/tok"
)

// Resolve processes the AST
func Resolve(a *ast.AST) (*sem.Sem, error) {
	r := resolver{
		a:                 a,
		s:                 sem.New(),
		globals:           newScope(nil),
		functions:         map[string]*sem.Function{},
		enumEntryMatchers: map[*sem.EnumEntry]*sem.EnumMatcher{},
	}
	// Declare and resolve all the enumerators
	for _, e := range a.Enums {
		if err := r.enum(e); err != nil {
			return nil, err
		}
	}
	// Declare and resolve all the ty types
	for _, p := range a.Types {
		if err := r.ty(p); err != nil {
			return nil, err
		}
	}
	// Declare and resolve the type matchers
	for _, m := range a.Matchers {
		if err := r.matcher(m); err != nil {
			return nil, err
		}
	}
	// Declare and resolve the functions
	for _, f := range a.Functions {
		if err := r.function(f); err != nil {
			return nil, err
		}
	}

	return r.s, nil
}

type resolver struct {
	a *ast.AST
	s *sem.Sem

	globals           scope
	functions         map[string]*sem.Function
	enumEntryMatchers map[*sem.EnumEntry]*sem.EnumMatcher
}

type symbol struct {
	source   tok.Source
	resolved interface{}
}

func (r *resolver) enum(e ast.EnumDecl) error {
	s := &sem.Enum{
		Decl: e,
		Name: e.Name,
	}
	if err := r.globals.declare(e.Name, symbol{e.Source, s}); err != nil {
		return err
	}

	for _, ast := range e.Entries {
		entry := &sem.EnumEntry{
			Name: ast,
			Enum: s,
		}
		if err := r.globals.declare(entry.Name, symbol{e.Source, entry}); err != nil {
			return err
		}
		s.Entries = append(s.Entries, entry)
	}

	return nil
}

func (r *resolver) ty(t ast.TypeDecl) error {
	templateParams, err := r.templateParams(t.TemplateParams)
	if err != nil {
		return err
	}

	paramsByName := map[string]sem.TemplateParam{}
	for _, t := range templateParams {
		paramsByName[t.GetName()] = t
	}

	s := &sem.Type{
		Decl:           t,
		Name:           t.Name,
		TemplateParams: templateParams,
	}

	if d := t.Decorations.Take("display"); d != nil {
		if len(d.Values) != 1 {
			return fmt.Errorf("%v expected a single value for 'display' decoration", d.Source)
		}
		s.DisplayName = d.Values[0]
	}
	if len(t.Decorations) != 0 {
		return fmt.Errorf("%v unknown decoration", t.Decorations[0].Source)
	}

	r.s.Types = append(r.s.Types, s)
	if err := r.globals.declare(t.Name, symbol{t.Source, s}); err != nil {
		return err
	}
	return nil
}

func (r *resolver) matcher(a ast.MatcherDecl) error {
	if len(a.Options) == 0 {
		return fmt.Errorf("%v matcher requires at least one option", a.Name)
	}

	// Determine whether this is a type matcher or enum matcher by resolving the
	// first option
	firstOption, err := r.lookupNamed(&r.globals, a.Options[0])
	if err != nil {
		return err
	}
	kind := kindOf(firstOption)

	if kind == sem.KindType {
		m := &sem.TypeMatcher{
			Decl: a,
			Name: a.Name,
		}

		for _, ast := range m.Decl.Options {
			rty, err := r.lookupType(&r.globals, ast)
			if err != nil {
				return err
			}
			ty, ok := rty.(*sem.Type)
			if !ok {
				return fmt.Errorf("%v matcher options must resolve to a type", ast.Source)
			}
			m.Types = append(m.Types, ty)
		}

		r.s.TypeMatchers = append(r.s.TypeMatchers, m)
		if err := r.globals.declare(a.Name, symbol{a.Source, m}); err != nil {
			return err
		}
		return nil
	}

	if enum, ok := kind.(*sem.Enum); ok {
		m := &sem.EnumMatcher{
			Decl: a,
			Name: a.Name,
			Enum: enum,
		}

		for _, ast := range m.Decl.Options {
			entry := enum.FindEntry(ast.Name)
			if entry == nil {
				return fmt.Errorf("%v %v does not contain '%v'", ast.Source, enum.Name, entry.Name)
			}
			m.Options = append(m.Options, entry)
		}

		r.s.EnumMatchers = append(r.s.EnumMatchers, m)
		if err := r.globals.declare(a.Name, symbol{a.Source, m}); err != nil {
			return err
		}
		return nil
	}

	return fmt.Errorf("%v %v cannot be used for matcher", a.Name, kind)
}

func (r *resolver) function(a ast.FunctionDecl) error {
	f := r.functions[a.Name]
	if f == nil {
		f = &sem.Function{Name: a.Name}
		r.functions[a.Name] = f
		r.s.Functions = append(r.s.Functions, f)
	}

	s := newScope(&r.globals)

	overload := sem.Overload{
		Decl:       a,
		Parameters: make([]sem.Parameter, len(a.Parameters)),
	}

	// Declare the template parameters
	for _, ast := range a.TemplateParams {
		param, err := r.templateParam(ast)
		if err != nil {
			return err
		}

		switch param := param.(type) {
		case *sem.TemplateTypeParam:
			overload.OpenTypes = append(overload.OpenTypes, param)
		case *sem.TemplateEnumParam, *sem.TemplateNumberParam:
			overload.OpenNumbers = append(overload.OpenNumbers, param)
		}
		overload.TemplateParams = append(overload.TemplateParams, param)
		s.declare(ast.Name, symbol{ast.Source, param})
	}

	if r.s.MaxOpenTypes < len(overload.OpenTypes) {
		r.s.MaxOpenTypes = len(overload.OpenTypes)
	}
	if r.s.MaxOpenNumbers < len(overload.OpenNumbers) {
		r.s.MaxOpenNumbers = len(overload.OpenNumbers)
	}

	// Resolve the parameters
	for i, p := range a.Parameters {
		usage, err := r.namedUsage(&s, p.Type)
		if err != nil {
			return err
		}
		overload.Parameters[i] = sem.Parameter{
			Name: p.Name,
			Type: usage,
		}
	}

	// Resolve the return type
	if a.ReturnType != nil {
		usage, err := r.namedUsage(&s, *a.ReturnType)
		if err != nil {
			return err
		}
		switch usage.Target.(type) {
		case *sem.Type, *sem.TemplateTypeParam:
			overload.ReturnType = &usage
		default:
			return fmt.Errorf("%v cannot use '%v' as return type. Must be a 'type' or template type", a.ReturnType.Source, a.ReturnType.Name)
		}
	}

	f.Overloads = append(f.Overloads, overload)
	return nil
}

func (r *resolver) namedUsage(s *scope, arg ast.TemplatedName) (sem.NamedUsage, error) {
	target, err := r.lookupNamed(s, arg)
	if err != nil {
		return sem.NamedUsage{}, err
	}

	if entry, ok := target.(*sem.EnumEntry); ok {
		// The target resolved to an enum entry. Transform this into a matcher.
		matcher, ok := r.enumEntryMatchers[entry]
		if !ok {
			matcher = &sem.EnumMatcher{
				Name:    entry.Name,
				Enum:    entry.Enum,
				Options: []*sem.EnumEntry{entry},
			}
			r.enumEntryMatchers[entry] = matcher
			r.s.EnumMatchers = append(r.s.EnumMatchers, matcher)
		}
		target = matcher
	}

	usage := sem.NamedUsage{
		Target:            target,
		TemplateArguments: make([]sem.NamedUsage, len(arg.TemplateArgs)),
	}
	for i, a := range arg.TemplateArgs {
		arg, err := r.namedUsage(s, a)
		if err != nil {
			return sem.NamedUsage{}, err
		}
		usage.TemplateArguments[i] = arg
	}
	return usage, nil
}

func (r *resolver) templateParams(l ast.TemplateParams) ([]sem.TemplateParam, error) {
	out := []sem.TemplateParam{}
	for _, ast := range l {
		param, err := r.templateParam(ast)
		if err != nil {
			return nil, err
		}
		out = append(out, param)
	}
	return out, nil
}

func (r *resolver) templateParam(a ast.TemplateParam) (sem.TemplateParam, error) {
	if a.Type.Name == "num" {
		return &sem.TemplateNumberParam{Name: a.Name}, nil
	}

	if a.Type.Name != "" {
		resolved, err := r.lookupNamed(&r.globals, a.Type)
		if err != nil {
			return nil, err
		}
		switch r := resolved.(type) {
		case *sem.Enum:
			return &sem.TemplateEnumParam{Name: a.Name, Enum: r}, nil
		case *sem.EnumMatcher:
			return &sem.TemplateEnumParam{Name: a.Name, Enum: r.Enum, Matcher: r}, nil
		case *sem.Type:
			return &sem.TemplateTypeParam{Name: a.Name, Type: r}, nil
		case *sem.TypeMatcher:
			return &sem.TemplateTypeParam{Name: a.Name, Type: r}, nil
		default:
			return nil, fmt.Errorf("%v invalid template parameter type '%v'", a.Source, a.Type.Name)
		}
	}

	return &sem.TemplateTypeParam{Name: a.Name}, nil
}

func (r *resolver) lookupType(s *scope, a ast.TemplatedName) (sem.ResolvableType, error) {
	resolved, err := r.lookupNamed(s, a)
	if err != nil {
		return nil, err
	}
	if ty, ok := resolved.(sem.ResolvableType); ok {
		return ty, nil
	}
	return nil, fmt.Errorf("%v '%v' does not resolve to a type", a.Source, a.Name)
}

func (r *resolver) lookupNamed(s *scope, a ast.TemplatedName) (sem.Named, error) {
	target := s.lookup(a.Name)
	if target == nil {
		return nil, fmt.Errorf("%v cannot resolve '%v'", a.Source, a.Name)
	}

	var params []sem.TemplateParam
	var ty sem.ResolvableType
	switch target := target.resolved.(type) {
	case *sem.Type:
		ty = target
		params = target.TemplateParams
	case *sem.TypeMatcher:
		ty = target
		params = target.TemplateParams
	case sem.TemplateParam:
		if len(a.TemplateArgs) != 0 {
			return nil, fmt.Errorf("%v '%v' template parameters do not accept template arguments", a.Source, a.Name)
		}
		return target.(sem.Named), nil
	case sem.Named:
		return target, nil
	default:
		panic(fmt.Errorf("Unknown resolved type %T", target))
	}

	args := a.TemplateArgs
	if len(params) != len(args) {
		return nil, fmt.Errorf("%v '%v' requires %d template arguments, but %d were provided", a.Source, a.Name, len(params), len(args))
	}

	// Check typename template argument kinds match the parameter kinds
	for i := range args {
		param := params[i]
		arg, err := r.lookupNamed(s, args[i])
		if err != nil {
			return nil, err
		}

		paramKind := kindOf(param)
		argKind := kindOf(arg)
		if argKind != paramKind {
			return nil, fmt.Errorf("%v cannot use %v '%v' as %v", a.Source, argKind, args[i].Name, paramKind)
		}
	}
	return ty, nil
}

func kindOf(v interface{}) sem.Kind {
	switch v := v.(type) {
	case *sem.TemplateTypeParam, *sem.Type:
		return sem.KindType
	case *sem.TypeMatcher:
		return sem.KindType
	case *sem.EnumMatcher:
		return v.Enum
	case *sem.TemplateNumberParam:
		return sem.KindNumber
	case *sem.TemplateEnumParam:
		return kindOf(v.Enum)
	case *sem.EnumEntry:
		return kindOf(v.Enum)
	case *sem.Enum:
		return v
	default:
		panic(fmt.Errorf("unhandled type %T", v))
	}
}

type scope struct {
	symbols map[string]symbol
	parent  *scope
}

func newScope(parent *scope) scope {
	return scope{symbols: map[string]symbol{}, parent: parent}
}

func (s *scope) lookup(name string) *symbol {
	if sym, found := s.symbols[name]; found {
		return &sym
	}
	if s.parent == nil {
		return nil
	}
	return s.parent.lookup(name)
}

func (s *scope) declare(name string, sym symbol) error {
	if existing := s.lookup(name); existing != nil {
		return fmt.Errorf("%v '%v' already declared\nFirst declared here: %v", sym.source, name, existing.source)
	}
	s.symbols[name] = sym
	return nil
}
