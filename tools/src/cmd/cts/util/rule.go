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

package util

import (
	"strconv"
	"strings"
)

// Holds all the information about a wgsl rule
type Rule struct {
	Number      int      // the index of this obj in an array of 'rules'
	TestName    string   // the suggested test name to use when writing CTS test plan
	UniqueId    UniqueId // the unique id of this rule created form sha1(section + description)
	SpecURL     URL      // the URL of this rule, ie. path + name of this rule's section
	Description string   // the rule's description
	Section     Section  // the section this rule belongs to
	IsBuiltin   bool     // true if this rule describes a builtin function, false otherwise
	Keyword     string   // the keyword eg. MUST, ALGORITHM, ..., ie. Indicating why the rule is added
}

// str returns a human readable string output created from rule 'r'
func (r *Rule) str() string {
	return strings.Join([]string{
		"testName: 		" + r.TestName,
		"UniqueId: 		" + string(r.UniqueId),
		"specURL:		" + r.SpecURL.Str(),
	}, "\n")
}

// strVerbose concatnate rule slice to and makes two string output
// txt is a human readable string
// tsv is a tab saparated string
func (r *Rule) strVerbose() (string, string) {
	x := strings.Join([]string{
		"number " + strconv.Itoa(r.Number) + ":",
		"uniqueId: " + string(r.UniqueId),
		"section: " + r.Section.Str(),
		"keyword: " + r.Keyword,
		"testName: " + r.TestName,
		"spec: " + r.SpecURL.Str(),
		r.Description,
		"---------------------------------------------------"}, "\n")

	v := strings.Join([]string{
		strconv.Itoa(r.Number),
		string(r.UniqueId),
		r.SpecURL.Str(),
		strings.Trim(r.Description, "\n\t "),
		r.Keyword,
		r.TestName}, "\t")
	return x, v
}

// RulesToString concatnate rule slice to make human readable output
// first return value is a human readable string
// second return value tsv is a tab saparated string
func RulesToString(rules *[]Rule, verbose bool) (string, string) {
	txt := []string{}
	tsv := []string{}
	if verbose {
		tsv = []string{"number\tuniqueId\tsection\tspecURL\tdescription\ttestName\tkeyword"}
	}
	for _, r := range *rules {
		if !verbose {
			txt = append(txt, r.str())
		} else {
			x, s := r.strVerbose()
			txt = append(txt, x)
			tsv = append(tsv, s)
		}
	}
	return strings.Join(txt, "\n"), strings.Join(tsv, "\n")
}
