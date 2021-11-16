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

package rule

import (
	"fmt"
	"strconv"
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/levenshtein"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/spec"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/unique"
)

type List []Rule

// Holds all the information about a wgsl rule
type Rule struct {
	Number      int       // the index of this obj in an array of 'rules'
	SpecURL     spec.URL  // ???
	Description string    // the rule's description
	TestName    string    // the suggested test name to use when writing CTS
	Keyword     string    // the keyword eg. MUST, ALGORITHM, ..., ie. Indicating why the rule is added
	UniqueId    unique.Id // the unique id of this rule created form sha1(section + description)
	Section     int       // the section this rule belongs to
	SubSection  string    // the sub section this rule belongs to

}

// toStr returns a human readable string output created from 'r'
func (r Rule) ToStr() string {
	return strings.Join([]string{
		"testName: 		" + r.TestName,
		"UniqueId: 		" + string(r.UniqueId),
		"specURL:		" + r.SpecURL.Path,
	}, "\n")
}

// printRules concatnate rule slice to make human readable output
// first return value is a human readable string
// second return value tsv is a tab saparated string
func (rules List) ToStr(verbose bool) (string, string) {
	txt := []string{}
	tsv := []string{}
	if verbose {
		tsv = []string{"number\tuniqueId\tsection\tspecURL\tdescription\ttestName\tkeyword"}
	}
	for _, r := range rules {
		if !verbose {
			txt = append(txt, r.ToStr())
		} else {
			x, s := r.ToStrVerbose()
			txt = append(txt, x)
			tsv = append(tsv, s)
		}
	}
	return strings.Join(txt, "\n"), strings.Join(tsv, "\n")
}

// concatRules concatnate rule slice to and makes two string output
// txt is a human readable string
// tsv is a tab saparated string
func (r Rule) ToStrVerbose() (string, string) {
	x := strings.Join([]string{
		"number " + strconv.Itoa(r.Number) + ":",
		"uniqueId: " + string(r.UniqueId),
		"section: " + r.SubSection,
		"keyword: " + r.Keyword,
		"testName: " + r.TestName,
		"spec: " + r.SpecURL.Path,
		r.Description,
		"---------------------------------------------------"}, "\n")

	v := strings.Join([]string{
		strconv.Itoa(r.Number),
		string(r.UniqueId),
		r.SubSection,
		r.SpecURL.Path,
		strings.Trim(r.Description, "\n\t "),
		r.Keyword,
		r.TestName}, "\t")
	return x, v
}

type Nearest struct {
	EditDistance int
	Rule         *Rule
}

// getNearestRule calculates the levenstin edit distance between 'r.description'
// and the description of each element of 'rules' slice
// sets 'res' to the one with the least edit distance
// returns the minimun edit distance found
// TODO(sarahmashay): improve this naive algorithm.
func (r Rule) GetNearest(rules *List) (editDistance int, minRule *Rule, err error) {
	if r.Description == "" {
		return -1, nil, fmt.Errorf("unexpected empty description")
	}
	if len(*rules) == 0 {
		return -1, nil, fmt.Errorf("unexpected empty 'rules' slice")

	}

	editDistance = -1
	for i := range *rules {
		if r.Description == "" {
			return -1, nil, fmt.Errorf("unexpected empty description, test name: %v", r.TestName)
		}
		dis := levenshtein.Run([]rune((*rules)[i].Description), []rune(r.Description))
		if dis < editDistance || editDistance == -1 {
			editDistance = dis
			minRule = &(*rules)[i]
		}
	}
	return editDistance, minRule, nil
}

type Value struct {
	Valid bool
	Rule  Rule
}
type Map struct {
	Map   map[unique.Id]Value
	Rules []Rule
}

// Map
func MakeMap(rules *[]Rule, result *Map) {
	(*result).Map = make(map[unique.Id]Value, len(*rules))
	for _, r := range *rules {
		result.Map[r.UniqueId] = Value{true, r}
	}
}

// cache maps a version to a map of the rules from that version of WGSL spec
type Cache map[spec.Version]Map

func (mem Cache) Make() {
	mem = make(map[spec.Version]Map, 10)
}

// ?? error?
func (m *Cache) Add(url spec.URL, rules *[]Rule) (Map, error) {
	var ruleMem Map
	MakeMap(rules, &ruleMem)
	ruleMem.Rules = *rules
	if url.Version == "" {
		return Map{}, fmt.Errorf("unexpected error: version is empty ")
	}
	if len(ruleMem.Rules) == 0 {
		return Map{}, fmt.Errorf("unexpected error length of rules is 0")
	}
	(*m)[url.Version] = ruleMem
	return (*m)[url.Version], nil
}

func (mem Cache) Get(orig spec.Origin) (Map, bool) {
	url := orig.SpecURL
	if orig.Type == spec.HTTP {
		result := mem[url.Version]
		return result, len(result.Map) > 0
	}
	return Map{}, false
}

func (mem Cache) GetURL(url spec.URL) (Map, bool) {
	result := mem[url.Version]
	return result, len(result.Map) > 0
}

func (mem Cache) Find(uid unique.Id, url spec.URL) (rule Rule, err error) {
	if result, valid := mem.GetURL(url); valid {
		value := result.Map[uid]
		if value.Valid {
			return value.Rule, nil
		}
	}
	return Rule{}, fmt.Errorf("unable to find %v in %v", uid, url.Path)
}
