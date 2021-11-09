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

import "fmt"

func levenshtein(str1, str2 []rune) int {
	s1len := len(str1)
	s2len := len(str2)
	column := make([]int, len(str1)+1)

	for y := 1; y <= s1len; y++ {
		column[y] = y
	}
	for x := 1; x <= s2len; x++ {
		column[0] = x
		lastkey := x - 1
		for y := 1; y <= s1len; y++ {
			oldkey := column[y]
			var incr int
			if str1[y-1] != str2[x-1] {
				incr = 1
			}

			column[y] = minimum(column[y]+1, column[y-1]+1, lastkey+incr)
			lastkey = oldkey
		}
	}
	return column[s1len]
}

func minimum(a, b, c int) int {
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

func x() {
	var str1 = []rune("Asheville")
	var str2 = []rune("Arizona")
	fmt.Println("Distance between Asheville and Arizona:", levenshtein(str1, str2))

	str1 = []rune("Python")
	str2 = []rune("Peithen")
	fmt.Println("Distance between Python and Peithen:", levenshtein(str1, str2))

	str1 = []rune("Orange")
	str2 = []rune("Apple")
	fmt.Println("Distance between Orange and Apple:", levenshtein(str1, str2))
}

func x2() {
	desc := []rune("abs")
	list := []string{"abs2", "clamp"}
	out := ""

	minDis := -1
	minStr := ""
	for _, l := range list {
		dis := levenshtein([]rune(l), desc)

		out += fmt.Sprintf("Distance between %v and %v: %d\n", l, "abs", dis)
		if dis < minDis || minDis == -1 {
			minDis = dis
			minStr = l
		}
	}
	fmt.Println(out)
	fmt.Println(minDis)
	fmt.Println(minStr)
}

func nearstRule(r Rule, rules []Rule) (int, Rule) {
	minDis := -1
	l := Rule{}
	for _, l = range rules {
		dis := levenshtein([]rune(l.Description), []rune(r.Description))

		// out += fmt.Sprintf("Distance between %v and %v: %d\n", l, "abs", dis)
		if dis < minDis || minDis == -1 {
			minDis = dis
		}
	}
	return minDis, l
}
