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

package levenshtein

// Get returns the minimum number of single-character edits (insertions, deletions or substitutions) required to change one word into the other.
func Get(aStr, bStr string) int {
	a := []rune(aStr)
	b := []rune(bStr)
	lenA := len(a)
	lenB := len(b)
	column := make([]int, len(a)+1)

	for y := 1; y <= lenA; y++ {
		column[y] = y
	}

	for x := 1; x <= lenB; x++ {
		column[0] = x
		last := x - 1
		for y := 1; y <= lenA; y++ {
			oldkey := column[y]
			inc := 0
			if a[y-1] != b[x-1] {
				inc = 1
			}

			column[y] = min(column[y]+1, column[y-1]+1, last+inc)
			last = oldkey
		}
	}
	return column[lenA]
}

func min(a, b, c int) int {
	if a < b {
		if a < c {
			return a
		}
	} else {
		if b < c {
			return b
		}
	}
	return c
}
