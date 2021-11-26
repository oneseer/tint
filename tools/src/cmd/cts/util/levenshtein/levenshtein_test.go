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

package levenshtein_test

import (
	"testing"

	"dawn.googlesource.com/tint/tools/src/cmd/cts/util/levenshtein"
)

func Test(t *testing.T) {
	type test struct {
		a        string
		b        string
		expected int
	}

	for _, test := range []test{
		{
			a:        "abc",
			b:        "ab",
			expected: 1,
		},
		{
			a:        "abc",
			b:        "abcd",
			expected: 1,
		},
		{
			a:        "abc",
			b:        "abd",
			expected: 1,
		},
		{
			a:        "samples",
			b:        "example",
			expected: 3,
		},
		{
			a:        "engineer",
			b:        "manager",
			expected: 6,
		},
		{
			a:        "apples",
			b:        "oranges",
			expected: 5,
		},
		{
			a:        "levenshtein",
			b:        "frankenstein",
			expected: 6,
		},
		{
			a:        "distance",
			b:        "difference",
			expected: 5,
		},
		{
			a:        "a__b",
			b:        "a_insert_b",
			expected: 6,
		},
		{
			a:        "hello_1234567890_bye",
			b:        "hello_substitute_bye",
			expected: 10,
		},
	} {
		result := levenshtein.Get(test.a, test.b)
		if result != test.expected {
			t.Errorf(test.a+"->"+test.b+" FAILED:\nOUTPUT: %v\nEXPECTED: %v\n", result, test.expected)
		}
	}
}
