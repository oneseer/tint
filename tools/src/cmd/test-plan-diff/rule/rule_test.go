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

package rule_test

import (
	"reflect"
	"testing"

	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/rule"
)

func TestGetNearst(t *testing.T) {
	type test struct {
		name        string
		r           rule.Rule
		listOfRules rule.List
		expected    rule.Rule
	}

	for _, test := range []test{
		{
			name: "a",
			r:    rule.Rule{Description: "a"},
			listOfRules: rule.List{
				{Description: "a1"},
				{Description: "b1"},
				{Description: "d1"},
			},
			expected: rule.Rule{Description: "a1"},
		},
		{
			name: "abs",
			r:    rule.Rule{Description: "abs"},
			listOfRules: rule.List{
				{Description: "clampped"},
				{Description: "tangant"},
				{Description: "absolute"},
			},
			expected: rule.Rule{Description: "absolute"},
		},
	} {

		_, result, err := test.r.GetNearest(&test.listOfRules)
		if err != nil {
			t.Errorf(test.name+" ", err)
		}

		if !reflect.DeepEqual(*result, test.expected) {
			t.Errorf(test.name+" FAILED:\nOUTPUT: %v\nEXPECTED: %v\n", result.Description, test.expected.Description)
		}
	}
}
