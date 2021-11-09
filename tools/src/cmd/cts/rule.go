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
	"strings"

	"golang.org/x/net/html"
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

func makeRulesMap(rules *[]Rule) RuleMap {
	result := make(RuleMap, len(*rules))
	for _, x := range *rules {
		result[UniqueId(x.Sha)] = RuleMapValue{true, x}
		debx(string(x.Sha))
		// debx(dr(&x))
	}
	// printMap(result)
	return result
}

// debug concatnates rule slices to make an output string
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

type cache struct {
	// maps a spec version to a map of the rules in that version
	versions map[Version]RuleMap
	rules    [][]Rule
	cnt      int
}

func (m *cache) add() (rulesPtr *[]Rule, err error) {
	if m.cnt > 20 {
		return nil, fmt.Errorf("rules cache overflow")
	}
	rulesPtr = &m.rules[m.cnt]
	m.cnt++
	debx("added to cnt")
	return rulesPtr, nil
}

func (m *cache) init() {
	m.versions = make(map[Version]RuleMap)
	m.rules = make([][]Rule, 20)
	m.cnt = 0
}

func getHTMLNode(path string) (node *html.Node, scheme string, err error) {
	scheme, inter, err := readPath(path)
	if err != nil {
		return nil, "", err
	}
	if scheme != "http" && scheme != "https" && scheme != "file" {
		return nil, scheme, fmt.Errorf("cannot add version of type '%v', from '%v'", scheme, path)
	}
	node, ok := inter.(*html.Node)
	if !ok {
		return nil, "", fmt.Errorf("failed to load the WGSL spec from '%v' of type: %v", path, scheme)
	}
	return node, scheme, nil
}
func (m *cache) addVersion(path string, node *html.Node, v Version) (*[]Rule, error) {

	parser, err := Parse(node, path)
	if err != nil {
		return nil, err
	}

	rules, err := m.add()
	if err != nil {
		return nil, err
	}
	*rules = parser.rules

	m.versions[v] = makeRulesMap(rules)
	debx("new version added")
	debi(m.cnt)
	debi(len(m.rules))
	return rules, nil
}

func (m *cache) getVersion(path string) (RuleMap, error) {
	var s specURL
	s.init(path)
	if m.versions[s.version] == nil {
		node, _, err := getHTMLNode(path)
		if err != nil {
			return nil, err
		}
		if err != nil {
			return nil, err
		}
		if _, err := m.addVersion(path, node, s.version); err != nil {
			return nil, err
		}
	}

	return m.versions[s.version], nil
}

func pathToVersion(path, scheme string) (Version, error) {
	s := specURL{}
	if scheme == "file" {
		s.version = "path-is-file"
	} else {
		if err := s.init(path); err != nil {
			return "", err
		}
	}
	return s.version, nil
}

// debug concatnate rule slice to and makes two string output
// txt is a human readable string
// tsv is a tab saparated string
func debug(rules []Rule) (txt string) {
	txtLines := []string{}
	for _, r := range rules {
		txtLines = append(txtLines, strings.Join([]string{
			"testName: 		" + r.TestName,
			"UniqueId: 		" + r.Sha,
			"specURL:		" + r.URL,
			r.Description,
			"---------------",
			// "*NEARST:",
			// "*nearstRule.testName: " + r.nearest.name,
			// "*nearstRule.uniqueId: " + r.nearest.uniqueId,
			// "*nearstRule.Index:    " + strconv.Itoa(r.nearest.index),
			// "*nearstRule.desc:     " + r.nearest.desc + "\n",
		}, "\n"))
	}
	txt = strings.Join(txtLines, "\n")
	return txt
}
