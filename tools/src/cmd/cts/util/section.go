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

package util

import (
	"fmt"
	"regexp"
	"strconv"
	"strings"
)

type Section struct {
	Header  string   // x(.y)* ie. "data-level"
	Root    int      // for "x(.y)*", Root is int(x)
	IntList []int    // for "x(.y)*", is a list of integers, ie. [int(x), int(y), ...]
	StrList []string // for "x(.y)*", is a list of strings, ie. ["x", "y", ...]
	NodeId  string   // "id" attribute of this section's node
	Name    string   // Name of this section. Created by replacing [a-zA-Z0-9_] characters of NodeId with underscore.
}

func (s *Section) Str() string {
	return s.Header + " " + s.Name
}

// Parse return the numbers for any dot-seprated string of numbers
// example: x.y.z.w returns [x, y, z, w]
// returns an error if the string does not match "^\d(.\d)*$"
func (s *Section) Parse(in string) (header string, root int, intList []int, strList []string, err error) {

	return header, root, intList, strList, nil
}

var (
	reHeader                 = regexp.MustCompile(`^\d+(.\d+)*$`)
	reNotLetterNumUnderScore = regexp.MustCompile(`[^a-zA-Z0-9_]`)
	reUnderScore             = regexp.MustCompile(`[_]+`)
	reDoNotBegin             = regexp.MustCompile(`^[0-9_]+|[_]$`)
)

// Sets the Section fields by parsing a node "data-level" attr
func (s *Section) Get(n *Node) (err error) {
	isValid, attr := n.HasSection()
	// n.GetAttr("data-level")
	// for p := n; attr == "" && p != nil; p = (*Node)(p.Parent) {
	// 	attr = p.GetSiblingSection()
	// }
	if !isValid {
		return fmt.Errorf("cannot get 'data-level' attr ie. the node's header. node: '%v'", n)
	}
	if m, err := regexp.MatchString(reHeader.String(), attr); err != nil || !m {
		return fmt.Errorf("cannot parse section header: '%v'", attr)
	}

	s.Header = attr
	s.StrList = strings.Split(attr, ".")
	for _, x := range s.StrList {
		dim, err := strconv.Atoi(x)
		if err != nil {
			return fmt.Errorf(`cannot parse section header: "%v": %v`, attr, err)
		}
		s.IntList = append(s.IntList, dim)
	}

	if len(s.IntList) == 0 || len(s.IntList) != len(s.StrList) {
		return fmt.Errorf("cannot set section: %v", s.Header)
	}
	s.Root = s.IntList[0]

	id := n.getID()
	s.NodeId = id
	// replace any characters other than letters, numbers and underscore
	name := reNotLetterNumUnderScore.ReplaceAllString(id, "_")
	// remove underscore repetitions
	name = reUnderScore.ReplaceAllString(name, "_")
	// section name must not start with an underscore or a number
	// and it must not end with an underscore
	name = reDoNotBegin.ReplaceAllString(name, "")
	// fmt.Println(name)
	s.Name = name

	if len(s.Name) == 0 {
		return fmt.Errorf("cannot set name for section: %v", s.Header)
	}
	return nil
}
