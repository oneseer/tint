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

package main

import (
	"reflect"
	"sort"
	"testing"
)

func TestDiffRuleSlices(t *testing.T) {
	equal := func(res []*Rule, expectation []Rule, title string) (isEqual bool, msg string) {
		result := deRefRules(res)
		if reflect.DeepEqual(result, expectation) || (len(result) == 0 && len(expectation) == 0) {
			return true, ""
		}

		msg = printRulesWithTitle(result, "*GOT "+title)
		msg += printRulesWithTitle(expectation, "*EXPECTED "+title)
		msg += "\n---------------------------------------------------"

		return false, msg
	}

	type test struct {
		name               string
		old                []Rule
		new                []Rule
		expected_added     []Rule
		expected_removed   []Rule
		expected_unchanged []Rule
	}

	for _, test := range []test{
		{
			name:               "empty",
			old:                []Rule{},
			new:                []Rule{},
			expected_added:     []Rule{},
			expected_removed:   []Rule{},
			expected_unchanged: []Rule{},
		},
		{
			name: "oneRemoved",
			old: []Rule{
				{uniqueId: "59ff84968a839124"},
			},
			new:            []Rule{},
			expected_added: []Rule{},
			expected_removed: []Rule{
				{uniqueId: "59ff84968a839124"},
			},
			expected_unchanged: []Rule{},
		},
		{
			name: "abc->abd",
			old: []Rule{
				{uniqueId: "a"},
				{uniqueId: "b"},
				{uniqueId: "c"},
			},
			new: []Rule{
				{uniqueId: "a"},
				{uniqueId: "b"},
				{uniqueId: "d"},
			},
			expected_added: []Rule{
				{uniqueId: "d"},
			},
			expected_removed: []Rule{
				{uniqueId: "c"},
			},
			expected_unchanged: []Rule{
				{uniqueId: "a"},
				{uniqueId: "b"},
			},
		},
		{
			name: "a<x>bc -> a<y>bd",
			old: []Rule{
				{uniqueId: "a", specURL: "https:x"},
				{uniqueId: "b"},
				{uniqueId: "c"},
			},
			new: []Rule{
				{uniqueId: "a", specURL: "https:y"},
				{uniqueId: "b"},
				{uniqueId: "d"},
			},
			expected_added: []Rule{
				{uniqueId: "d"},
			},
			expected_removed: []Rule{
				{uniqueId: "c"},
			},
			expected_unchanged: []Rule{
				{uniqueId: "a", specURL: "https:x"},
				{uniqueId: "b"},
			},
		},
		{
			name: "onlyCompareUniqueId",
			old: []Rule{
				{uniqueId: "a", description: "abs(x) = y"},
			},
			new: []Rule{
				{uniqueId: "a", description: "xyz"},
			},
			expected_added:   []Rule{},
			expected_removed: []Rule{},
			expected_unchanged: []Rule{
				{uniqueId: "a", description: "abs(x) = y"},
			},
		},
		{
			name: "onlyCompareUniqueId2",
			old: []Rule{
				{uniqueId: "a", specURL: "https:y"},
				{uniqueId: "b"},
				{uniqueId: "c"},
			},
			new: []Rule{
				{uniqueId: "a"},
				{uniqueId: "b", specURL: "https:x"},
				{uniqueId: "c"},
			},
			expected_added:   []Rule{},
			expected_removed: []Rule{},
			expected_unchanged: []Rule{
				{uniqueId: "a", specURL: "https:y"},
				{uniqueId: "b"},
				{uniqueId: "c"},
			},
		},
	} {

		c := Compare{}
		c.old = cmpRule{rules: test.old}
		c.new = cmpRule{rules: test.new}
		sort.Sort(c.old)
		sort.Sort(c.new)
		var err error
		c.unchangedRules, c.removedRules, err = compareRules(&c.old, &c.new)
		if err != nil {
			t.Errorf(test.name+" FAILED:\n", err)
		}
		_, c.addedRules, err = compareRules(&c.new, &c.old)
		if err != nil {
			t.Errorf(test.name+" FAILED:\n", err)
		}
		errMsg := ""
		fail := false
		if isEqual, msg := equal(c.addedRules, test.expected_added, "ADDED"); !isEqual {
			errMsg += msg
			fail = true
		}
		if isEqual, msg := equal(c.removedRules, test.expected_removed, "REMOVED"); !isEqual {
			errMsg += msg
			fail = true
		}
		if isEqual, msg := equal(c.unchangedRules, test.expected_unchanged, "UNCHANGED"); !isEqual {
			errMsg += msg
			fail = true
		}

		if fail {
			t.Errorf(test.name + " FAILED:\n" + errMsg)
		}
	}
}

func printRulesWithTitle(rules []Rule, title string) string {
	txt, _ := printRules(rules, false)
	return "\n" + title + ":\n" + txt
}

// deRefRules given a slice of pointers to Rule, returns a slice of Rules
func deRefRules(rules []*Rule) []Rule {
	result := []Rule{}
	for _, r := range rules {
		result = append(result, *r)
	}
	return result
}
