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
		listOfrules []Rule
		expected    Rule
	}

	for _, test := range []test{
		{
			name: "a",
			rule: Rule{Description: "a"},
			listOfrules: []Rule{
				{Description: "a1"},
				{Description: "b1"},
				{Description: "d1"},
			},
			expected: Rule{Description: "a1"},
		},
		{
			name: "abs",
			rule: Rule{Description: "abs"},
			listOfrules: []Rule{
				{Description: "clampped"},
				{Description: "tangant"},
				{Description: "absolute"},
			},
			expected: Rule{Description: "absolute"},
		},
	} {

		out := nearstRule(test.rule, test.listOfrules)

		if !reflect.DeepEqual(out, test.expected) {
			t.Errorf(test.name+" FAILED:\nOUTPUT: %v\nEXPECTED: %v\n", out.Description, test.expected.Description)
		}
	}
}
