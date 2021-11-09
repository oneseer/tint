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
	"strings"
)

// Holds all the information about a wgsl rule
type Rule struct {
	Number      int    // The index of this obj in an array of 'rules'
	Section     int    // The section this rule belongs to
	SubSection  string // The section this rule belongs to
	URL         string // The section's URL of this rule
	Description string // The rule's description
	TestName    string // The suggested test name to use when writing CTS
	Keyword     string // The keyword eg. MUST, ALGORITHM, ..., ie. Indicating why the rule is added
	Sha         string
}

type RuleMapValue struct {
	isValid bool
	rule    Rule
}
type RuleMap map[UniqueId]RuleMapValue

func GetSpecRules(path string, rules *[]Rule) error {
	for t := range testNamesSet {
		delete(testNamesSet, t)
	}
	for s := range sha1sSet {
		delete(sha1sSet, s)
	}
	// Parse spec
	spec, err := ParseSpec([]string{path}, path)
	if err != nil {
		return err
	}

	parser, err := Parse(spec, path)
	if err != nil {
		return err
	}
	*rules = parser.rules
	// for _, r := range parser.rules {
	// 	*rules = append(*rules, r)
	// }
	return nil
}

// func printRules(rules []Rule, title string) {
// 	txt := debug(rules)
// 	dash := strings.Repeat("-", 20)
// 	fmt.Println(dash + title + dash + "\n" + txt)
// }

func makeRulesMap(rules *[]Rule) RuleMap {
	result := make(RuleMap, len(*rules))
	for _, x := range *rules {
		result[UniqueId(x.Sha)] = RuleMapValue{true, x}
		// debb(string(x.Sha))
		// debb(dr(&x))
	}
	// printMap(result)
	return result
}

// // debug concatnate rule slice to and makes two string output
// // txt is a human readable string
// // tsv is a tab saparated string
// func debug(rules []Rule) (txt string) {
// 	txtLines := []string{}
// 	for _, r := range rules {
// 		txtLines = append(txtLines, strings.Join([]string{
// 			"testName: 		" + r.TestName,
// 			"UniqueId: 		" + r.Sha,
// 			"specURL:		" + r.URL,
// 			r.Description,
// 			// "*NEARST:",
// 			// "*nearstRule.testName: " + r.nearest.name,
// 			// "*nearstRule.uniqueId: " + r.nearest.uniqueId,
// 			// "*nearstRule.Index:    " + strconv.Itoa(r.nearest.index),
// 			// "*nearstRule.desc:     " + r.nearest.desc + "\n",
// 		}, "\n"))
// 	}
// 	txt = strings.Join(txtLines, "\n")
// 	return txt
// }

// debug concatnate rule slice to and makes two string output
// txt is a human readable string
func debugR(r Rule) string {
	txtLines := []string{}
	txtLines = append(txtLines, strings.Join([]string{
		"testName: 		" + r.TestName,
		"UniqueId: 		" + r.Sha,
		"specURL:		" + r.URL,
		r.Description,
	}, "\n"))
	txt := strings.Join(txtLines, "\n")
	return txt
}

// TODO(sarahmashay): sort the ones your mapping to. map the one with least distance.
func getNearestRule(r Rule, rules *[]Rule, res *Rule) (editDistance int, n Rule) {

	l := Rule{}
	// printRules(*rules, "nearest")
	editDistance = -1
	for _, l = range *rules {
		dis := levenshtein([]rune(l.Description), []rune(r.Description))

		// out += fmt.Sprintf("Distance between %v and %v: %d\n", l, "abs", dis)
		if dis < editDistance || editDistance == -1 {
			editDistance = dis
			n = l
		}
	}
	*res = n
	return editDistance, l
}
