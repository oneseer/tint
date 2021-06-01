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
	"crypto/sha256"
	"encoding/hex"
	"fmt"
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/sem"
)

type Permutator struct {
	sem      *sem.Sem
	allTypes []sem.FullyQualifiedName
}

func buildPermutator(s *sem.Sem) (*Permutator, error) {
	allTypes := []sem.FullyQualifiedName{}
	for _, ty := range s.Types {
		if len(ty.TemplateParams) > 0 {
			continue
		}
		if ty.Name == "ptr" {
			continue // TODO(bclayton): Skip over these for now
		}
		allTypes = append(allTypes, sem.FullyQualifiedName{
			Target: ty,
		})
	}
	return &Permutator{
		sem:      s,
		allTypes: allTypes,
	}, nil
}

type Permutation struct {
	sem.Overload
	Desc string
	Hash string
}

// Permutate generates a set of permutations for the given intrinsic overload
func (p *Permutator) Permutate(overload *sem.Overload) ([]Permutation, error) {
	state := permutationState{
		Permutator:    p,
		closedTypes:   map[sem.TemplateParam]sem.FullyQualifiedName{},
		closedNumbers: map[sem.TemplateParam]interface{}{},
		parameters:    map[int]sem.FullyQualifiedName{},
	}

	out := []Permutation{}

	permutate := func() error {
		o := sem.Overload{
			Decl:     overload.Decl,
			Function: overload.Function,
		}
		for i, p := range overload.Parameters {
			ty := state.parameters[i]
			if !validate(ty) {
				return nil
			}
			o.Parameters = append(o.Parameters, sem.Parameter{
				Name: p.Name,
				Type: ty,
			})
		}
		if overload.ReturnType != nil {
			retTys, err := state.possibleFQNs(*overload.ReturnType)
			if err != nil {
				return fmt.Errorf("while permutating return type: %w", err)
			}
			if len(retTys) != 1 {
				return fmt.Errorf("result type not pinned")
			}
			o.ReturnType = &retTys[0]
		}
		desc := fmt.Sprint(o)
		hash := sha256.Sum256([]byte(desc))
		out = append(out, Permutation{
			Overload: o,
			Desc:     desc,
			Hash:     hex.EncodeToString(hash[:])[:6],
		})
		return nil
	}
	for i, param := range overload.Parameters {
		next, i, param := permutate, i, param
		permutate = func() error {
			fqns, err := state.possibleFQNs(param.Type)
			if err != nil {
				return fmt.Errorf("while processing parameter %v: %w", i, err)
			}
			if len(fqns) == 0 {
				return fmt.Errorf("parameter %v has no permutations", i)
			}
			for _, fqn := range fqns {
				state.parameters[i] = fqn
				if err := next(); err != nil {
					return err
				}
			}
			return nil
		}
	}
	for _, ot := range overload.OpenTypes {
		next, ot := permutate, ot
		types := p.allTypes
		if ot.Type != nil {
			var err error
			types, err = state.possibleTypes(ot.Type)
			if err != nil {
				return nil, fmt.Errorf("while permutating open types: %w", err)
			}
		}
		if len(types) == 0 {
			return nil, fmt.Errorf("open type %v has no permutations", ot.Name)
		}
		permutate = func() error {
			for _, t := range types {
				state.closedTypes[ot] = t
				if err := next(); err != nil {
					return err
				}
			}
			return nil
		}
	}
	for _, on := range overload.OpenNumbers {
		next, on := permutate, on
		numbers, err := state.possibleNumbers(on)
		if err != nil {
			return nil, fmt.Errorf("while permutating open numbers: %w", err)
		}
		if len(numbers) == 0 {
			return nil, fmt.Errorf("open type %v has no permutations", on.GetName())
		}
		permutate = func() error {
			for _, n := range numbers {
				state.closedNumbers[on] = n
				if err := next(); err != nil {
					return err
				}
			}
			return nil
		}
	}

	if err := permutate(); err != nil {
		return nil, fmt.Errorf("%v %v %w\nState: %v", overload.Decl.Source, overload.Decl, err, state)
	}

	return out, nil
}

type permutationState struct {
	*Permutator
	closedTypes   map[sem.TemplateParam]sem.FullyQualifiedName
	closedNumbers map[sem.TemplateParam]interface{}
	parameters    map[int]sem.FullyQualifiedName
}

func (s permutationState) String() string {
	sb := &strings.Builder{}
	sb.WriteString("Closed types:\n")
	for ct, ty := range s.closedTypes {
		fmt.Fprintf(sb, "  %v: %v\n", ct.GetName(), ty)
	}
	sb.WriteString("Closed numbers:\n")
	for cn, v := range s.closedNumbers {
		fmt.Fprintf(sb, "  %v: %v\n", cn.GetName(), v)
	}
	return sb.String()
}

func (s *permutationState) possibleFQNs(in sem.FullyQualifiedName) ([]sem.FullyQualifiedName, error) {
	args := append([]interface{}{}, in.TemplateArguments...)

	out := []sem.FullyQualifiedName{}

	permutate := func() error {
		fqn := sem.FullyQualifiedName{Target: in.Target, TemplateArguments: args}
		switch target := fqn.Target.(type) {
		case *sem.Type:
			out = append(out, fqn)
		case sem.TemplateParam:
			if ty, ok := s.closedTypes[target]; ok {
				out = append(out, ty)
			} else {
				return fmt.Errorf("'%v' was not found in closedTypes", target.GetName())
			}
		default:
			return fmt.Errorf("unhandled target type: %T", fqn.Target)
		}

		args = append([]interface{}{}, in.TemplateArguments...)
		return nil
	}

	for i, arg := range in.TemplateArguments {
		i, arg := i, arg
		switch arg := arg.(type) {
		case sem.FullyQualifiedName:
			switch target := arg.Target.(type) {
			case sem.TemplateParam:
				if ty, ok := s.closedTypes[target]; ok {
					args[i] = ty
				} else if num, ok := s.closedNumbers[target]; ok {
					args[i] = num
				} else {
					return nil, fmt.Errorf("'%v' was not found in closedTypes or closedNumbers", target.GetName())
				}
			case *sem.EnumMatcher:
				next := permutate
				perms, err := s.possibleNumbers(target)
				if err != nil {
					return nil, fmt.Errorf("while processing template argument %v: %v", i, err)
				}
				permutate = func() error {
					for _, n := range perms {
						args[i] = n
						if err := next(); err != nil {
							return err
						}
					}
					return nil
				}
			default:
				next := permutate
				perms, err := s.possibleFQNs(arg)
				if err != nil {
					return nil, fmt.Errorf("while processing template argument %v: %v", i, err)
				}
				if len(perms) == 0 {
					return nil, fmt.Errorf("template argument %v has no permutations", i)
				}
				permutate = func() error {
					for _, f := range perms {
						args[i] = f
						if err := next(); err != nil {
							return err
						}
					}
					return nil
				}
			}
		default:
			return nil, fmt.Errorf("possibleFQNs() unhandled template argument type: %T", arg)
		}
	}

	if err := permutate(); err != nil {
		return nil, fmt.Errorf("while processing fully qualified name '%v': %w", in.Target.GetName(), err)
	}

	return out, nil
}

func (s *permutationState) possibleTypes(n interface{}) ([]sem.FullyQualifiedName, error) {
	out := []sem.FullyQualifiedName{}

	switch n := n.(type) {
	case *sem.Type:
		fqn := sem.FullyQualifiedName{
			Target:            n,
			TemplateArguments: make([]interface{}, len(n.TemplateParams)),
		}

		permutate := func() error {
			out = append(out, fqn)
			return nil
		}

		for i, p := range n.TemplateParams {
			next, i := permutate, i
			switch p.(type) {
			case *sem.TemplateTypeParam:
				permutate = func() error {
					for _, ty := range s.allTypes {
						fqn.TemplateArguments[i] = ty
						if err := next(); err != nil {
							return err
						}
					}
					return nil
				}
			// case *sem.TemplateEnumParam, *sem.TemplateNumberParam:
			// 	nums, err := s.possibleNumbers(p)
			// 	if err != nil {
			// 		return nil, fmt.Errorf("while processing template parameter %v: %v", i, n.GetName())
			// 	}
			// 	permutate = func() error {
			// 		for _, num := range nums {
			// 			fqn.TemplateArguments[i] = num
			// 			if err := next(); err != nil {
			// 				return err
			// 			}
			// 		}
			// 		return nil
			// 	}
			default:
				return nil, fmt.Errorf("possibleTypes() unhandled template parameter type: %T", n)
			}
		}

		if err := permutate(); err != nil {
			return nil, fmt.Errorf("while processing type '%v': %v", n.Name, n.GetName())
		}

	case *sem.TypeMatcher:
		for _, ty := range n.Types {
			out = append(out, sem.FullyQualifiedName{Target: ty})
		}
	// case sem.TemplateParam:
	// 	if ty, ok := s.closedTypes[n]; ok {
	// 		out = append(out, ty)
	// 	} else {
	// 		return nil, fmt.Errorf("unhandled template parameter: %v", n.GetName())
	// 	}
	default:
		return nil, fmt.Errorf("possibleTypes() unhandled argument type: %T", n)
	}

	return out, nil
}

func (s *permutationState) possibleNumbers(n sem.Named) ([]interface{}, error) {
	out := []interface{}{}

	switch n := n.(type) {
	case *sem.TemplateEnumParam:
		if n.Matcher != nil {
			perms, err := s.possibleNumbers(n.Matcher)
			if err != nil {
				return nil, err
			}
			out = append(out, perms...)
		} else {
			perms, err := s.possibleNumbers(n.Enum)
			if err != nil {
				return nil, err
			}
			out = append(out, perms...)
		}
	case *sem.TemplateNumberParam:
		return []interface{}{2, 3, 4}, nil
	case *sem.EnumMatcher:
		for _, o := range n.Options {
			out = append(out, o)
		}
	case *sem.Enum:
		for _, e := range n.Entries {
			if !e.IsInternal {
				out = append(out, e)
			}
		}
	default:
		return nil, fmt.Errorf("possibleNumbers() unhandled argument type: %T", n)
	}

	return out, nil
}

func validate(fqn sem.FullyQualifiedName) bool {
	switch fqn.Target.GetName() {
	case "array":
		elTy := fqn.TemplateArguments[0].(sem.FullyQualifiedName)
		elTyName := elTy.Target.GetName()
		switch {
		case elTyName == "bool" ||
			strings.Contains(elTyName, "sampler"),
			strings.Contains(elTyName, "texture"):
			return false // Not storable
		}
	case "ptr":
		storage := fqn.TemplateArguments[0].(*sem.EnumEntry)
		return storage.Name == "function"
	}

	for _, arg := range fqn.TemplateArguments {
		if argFQN, ok := arg.(sem.FullyQualifiedName); ok {
			if !validate(argFQN) {
				return false
			}
		}
	}

	return true
}
