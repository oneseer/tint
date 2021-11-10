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
	"testing"
)

func TestNearstRule(t *testing.T) {
	type test struct {
		name        string
		rule        Rule
		listOfRules []Rule
		expected    Rule
	}

	for _, test := range []test{
		{
			name: "a",
			rule: Rule{description: "a"},
			listOfRules: []Rule{
				{description: "a1"},
				{description: "b1"},
				{description: "d1"},
			},
			expected: Rule{description: "a1"},
		},
		{
			name: "abs",
			rule: Rule{description: "abs"},
			listOfRules: []Rule{
				{description: "clampped"},
				{description: "tangant"},
				{description: "absolute"},
			},
			expected: Rule{description: "absolute"},
		},
	} {

		_, result, err := getNearestRule(test.rule, &test.listOfRules)
		if err != nil {
			t.Errorf(test.name+" ", err)
		}

		if !reflect.DeepEqual(*result, test.expected) {
			t.Errorf(test.name+" FAILED:\nOUTPUT: %v\nEXPECTED: %v\n", result.description, test.expected.description)
		}
	}
}
