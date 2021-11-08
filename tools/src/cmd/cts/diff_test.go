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
	"fmt"
	"reflect"
	"testing"
)

func TestDiffRuleSlices(t *testing.T) {
	compare := func(result, expectation []Rule, title string) (isEqual bool, msg string) {
		if reflect.DeepEqual(result, expectation) || (len(result) == 0 && len(expectation) == 0) {
			return true, ""
		}

		msg = getPrintRules(result, "*GOT "+title)
		msg += getPrintRules(expectation, "*EXPECTED "+title)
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
				{Sha: "59ff84968a839124"},
			},
			new:            []Rule{},
			expected_added: []Rule{},
			expected_removed: []Rule{
				{Sha: "59ff84968a839124"},
			},
			expected_unchanged: []Rule{},
		},
		{
			name: "abc->abd",
			old: []Rule{
				{Sha: "a"},
				{Sha: "b"},
				{Sha: "c"},
			},
			new: []Rule{
				{Sha: "a"},
				{Sha: "b"},
				{Sha: "d"},
			},
			expected_added: []Rule{
				{Sha: "d"},
			},
			expected_removed: []Rule{
				{Sha: "c"},
			},
			expected_unchanged: []Rule{
				{Sha: "a"},
				{Sha: "b"},
			},
		},
		{
			name: "a<x>bc -> a<y>bd",
			old: []Rule{
				{Sha: "a", URL: "https:x"},
				{Sha: "b"},
				{Sha: "c"},
			},
			new: []Rule{
				{Sha: "a", URL: "https:y"},
				{Sha: "b"},
				{Sha: "d"},
			},
			expected_added: []Rule{
				{Sha: "d"},
			},
			expected_removed: []Rule{
				{Sha: "c"},
			},
			expected_unchanged: []Rule{
				{Sha: "a", URL: "https:x"},
				{Sha: "b"},
			},
		},
		{
			name: "onlyCompareUniqueId",
			old: []Rule{
				{Sha: "a", Description: "abs(x) = y"},
			},
			new: []Rule{
				{Sha: "a", Description: "xyz"},
			},
			expected_added:   []Rule{},
			expected_removed: []Rule{},
			expected_unchanged: []Rule{
				{Sha: "a", Description: "abs(x) = y"},
			},
		},
		{
			name: "onlyCompareUniqueId2",
			old: []Rule{
				{Sha: "a", URL: "https:y"},
				{Sha: "b"},
				{Sha: "c"},
			},
			new: []Rule{
				{Sha: "a"},
				{Sha: "b", URL: "https:x"},
				{Sha: "c"},
			},
			expected_added:   []Rule{},
			expected_removed: []Rule{},
			expected_unchanged: []Rule{
				{Sha: "a", URL: "https:y"},
				{Sha: "b"},
				{Sha: "c"},
			},
		},
	} {

		sortRules(test.old)
		sortRules(test.new)
		added, _ := getDiffRuleSlices(&test.new, &test.old)
		removed, unchanged := getDiffRuleSlices(&test.old, &test.new)

		errMsg := ""
		fail := false
		if isEqual, msg := compare(added, test.expected_added, "ADDED"); !isEqual {
			errMsg += msg
			fail = true
		}
		if isEqual, msg := compare(removed, test.expected_removed, "REMOVED"); !isEqual {
			errMsg += msg
			fail = true
		}
		if isEqual, msg := compare(unchanged, test.expected_unchanged, "UNCHANGED"); !isEqual {
			errMsg += msg
			fail = true
		}

		if fail {
			t.Errorf(test.name + " FAILED:\n" + errMsg)
		}
	}
}

func TestDiffChecker(t *testing.T) {
	compare := func(out, expected []string) string {
		if len(out) != len(expected) {
			return fmt.Sprintf("  mismatched length: expectedLength = %d, outLength = %d\n  output: %v\n  expected: %v\n", len(out), len(expected), out, expected)
		}
		for i, e := range expected {
			if e != out[i] {
				return fmt.Sprintf("  mismatched element %d:\n  expected[%d] = %v\n  out[%d] = %v,\n  output: %v\n  expected: %v\n", i, i, e, i, out[i], out, expected)
			}

		}
		return ""
	}

	type test struct {
		old                []string
		new                []string
		expected_added     []string
		expected_removed   []string
		expected_unchanged []string
	}

	for _, test := range []test{
		{
			old:                []string{},
			new:                []string{},
			expected_added:     []string{},
			expected_removed:   []string{},
			expected_unchanged: []string{},
		},
		{
			old:                []string{"a"},
			new:                []string{"a"},
			expected_added:     []string{},
			expected_removed:   []string{},
			expected_unchanged: []string{"a"},
		},
		{
			old:                []string{"a"},
			new:                []string{},
			expected_added:     []string{},
			expected_removed:   []string{"a"},
			expected_unchanged: []string{},
		},
		{
			old:                []string{},
			new:                []string{"a"},
			expected_added:     []string{"a"},
			expected_removed:   []string{},
			expected_unchanged: []string{},
		},
		{
			old:                []string{"a", "b", "c"},
			new:                []string{"a", "d"},
			expected_added:     []string{"d"},
			expected_removed:   []string{"b", "c"},
			expected_unchanged: []string{"a"},
		},
		{
			old:                []string{"a", "b", "c"},
			new:                []string{"d", "e", "f"},
			expected_added:     []string{"d", "e", "f"},
			expected_removed:   []string{"a", "b", "c"},
			expected_unchanged: []string{},
		},
		{
			old:                []string{"a", "b", "c"},
			new:                []string{"a", "f"},
			expected_added:     []string{"f"},
			expected_removed:   []string{"b", "c"},
			expected_unchanged: []string{"a"},
		},
	} {
		added, _ := getDiffStringSlices(test.new, test.old)
		removed, unchanged := getDiffStringSlices(test.old, test.new)

		errMsg := ""
		a := compare(added, test.expected_added)
		if a != "" {
			errMsg += "unexpected ADDED output:\n" + a
		}

		r := compare(removed, test.expected_removed)
		if r != "" {
			errMsg += "unexpected REMOVED output:\n" + r
		}

		u := compare(unchanged, test.expected_unchanged)
		if u != "" {
			errMsg += "unexpected UNCHANGED output:\n" + u
		}

		if errMsg != "" {
			errMsg = fmt.Sprintf("\nold: %v\nnew: %v\n", test.old, test.new) + errMsg
			t.Errorf(errMsg)
		}

	}
}

func getPrintRules(rules []Rule, title string) string {
	txt, _ := concatRules(rules)
	separator := "\n---------------------------------------------------\n"
	return title + ":\n" + txt + separator
}
