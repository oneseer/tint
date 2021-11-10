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
	"strconv"
	"strings"

	"golang.org/x/net/html"
)

// Holds all the information about a wgsl rule
type Rule struct {
	number      int    // the index of this obj in an array of 'rules'
	section     int    // the section this rule belongs to
	subSection  string // the sub section this rule belongs to
	specURL     string // the section's URL of this rule
	description string // the rule's description
	testName    string // the suggested test name to use when writing CTS
	keyword     string // the keyword eg. MUST, ALGORITHM, ..., ie. Indicating why the rule is added
	uniqueId    string // the unique id of this rule created form sha1(section + description)
}

// toStr returns a human readable string output created from 'r'
func (r Rule) toStr() string {
	return strings.Join([]string{
		"testName: 		" + r.testName,
		"UniqueId: 		" + r.uniqueId,
		"specURL:		" + r.specURL,
	}, "\n")
}

// printRules concatnate rule slice to make human readable output
// first return value is a human readable string
// second return value tsv is a tab saparated string
func printRules(rules []Rule, verbose bool) (string, string) {
	txt := []string{}
	tsv := []string{}
	if verbose {
		tsv = []string{"number\tuniqueId\tsection\tspecURL\tdescription\ttestName\tkeyword"}
	}
	for _, r := range rules {
		if !verbose {
			txt = append(txt, r.toStr())
		} else {
			x, s := r.toStrVerbose()
			txt = append(txt, x)
			tsv = append(tsv, s)
		}
	}
	return strings.Join(txt, "\n"), strings.Join(tsv, "\n")
}

// concatRules concatnate rule slice to and makes two string output
// txt is a human readable string
// tsv is a tab saparated string
func (r Rule) toStrVerbose() (string, string) {
	x := strings.Join([]string{
		"number " + strconv.Itoa(r.number) + ":",
		"uniqueId: " + r.uniqueId,
		"section: " + r.subSection,
		"keyword: " + r.keyword,
		"testName: " + r.testName,
		"specURL: " + r.specURL,
		r.description,
		"---------------------------------------------------"}, "\n")

	v := strings.Join([]string{
		strconv.Itoa(r.number),
		r.uniqueId,
		r.subSection,
		r.specURL,
		strings.Trim(r.description, "\n\t "),
		r.keyword,
		r.testName}, "\t")
	return x, v
}

type RuleMapValue struct {
	isValid bool
	rule    Rule
}
type RuleMap map[UniqueId]RuleMapValue

// func makeRulesMap(rules *[]Rule) RuleMap {
// 	result := make(RuleMap, len(*rules))
// 	for i := range *rules {
// 		result[UniqueId((*rules)[i].uniqueId)] = RuleMapValue{true, &((*rules)[i])}
// 	}
// 	return result
// }
func makeRulesMap(rules []Rule) RuleMap {
	result := make(RuleMap, len(rules))
	for _, r := range rules {
		result[UniqueId(r.uniqueId)] = RuleMapValue{true, r}
	}
	return result
}

// getNearestRule calculates the levenstin edit distance between 'r.description'
// and the description of each element of 'rules' slice
// sets 'res' to the one with the least edit distance
// returns the minimun edit distance found
// TODO(sarahmashay): improve this naive algorithm.
func getNearestRule(r Rule, rules *[]Rule) (editDistance int, minRule *Rule, err error) {
	if r.description == "" {
		return -1, nil, fmt.Errorf("unexpected empty description")
	}
	if len(*rules) == 0 {
		return -1, nil, fmt.Errorf("unexpected empty 'rules' slice")

	}

	editDistance = -1
	for i := range *rules {
		if r.description == "" {
			return -1, nil, fmt.Errorf("unexpected empty description, test name: %v", r.testName)
		}
		dis := levenshtein([]rune((*rules)[i].description), []rune(r.description))
		if dis < editDistance || editDistance == -1 {
			editDistance = dis
			minRule = &(*rules)[i]
		}
	}
	return editDistance, minRule, nil
}

type cache struct {
	versions map[Version]RuleMap // maps a version to a map of the rules from that version of WGSL spec
}

func (m *cache) init() {
	m.versions = make(map[Version]RuleMap)
}
func (m *cache) addVersion(path string, node *html.Node, v Version, rules *[]Rule) error {

	parser, err := Parse(node, path)
	if err != nil {
		return err
	}
	*rules = parser.rules
	m.versions[v] = makeRulesMap(*rules)
	return nil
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
		if err := m.addVersion(path, node, s.version, &[]Rule{}); err != nil {
			return nil, err
		}
	}
	return m.versions[s.version], nil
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
