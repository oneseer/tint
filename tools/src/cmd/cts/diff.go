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

// test-plan-diff outputs the differences between two WGSL specifications.
//
// The tool parses the two WGSL specifications, creates the test
// plan for them, then compares them.
//
// To run:
//   go get golang.org/x/net/html # Only required once
//   go run cmd/cts/main.go cmd/cts/plan.go cmd/cts/diff.go cmd/cts/rule.go cmd/cts/url.go cmd/cts/cts.go cmd/cts/levenshtein.go cmd/cts/patch.go cmd/cts/read.go --a=<path-to-first-spec> --b=<path-to-second-spec>

// TODO(sarahmashay) figure out how to upload these files as packages.
// Then import them in main.go instead of writing each on the command.

package main

import (
	"flag"
	"fmt"
	"sort"
	"strconv"

	"golang.org/x/net/html"
)

const (
	latestPublishedVersion = "https://www.w3.org/TR/WGSL/"
	prevVersion            = "https://www.w3.org/TR/2021/WD-WGSL-20211018/"
	// v20211101              = "https://www.w3.org/TR/2021/WD-WGSL-20211101/"
	// v20211029              = "https://www.w3.org/TR/2021/WD-WGSL-20211029/"
	// v20210929              = "https://www.w3.org/TR/2021/WD-WGSL-20210929/"
	// localCtsDirectory      = "/Users/sarahmashay/Desktop/git-clone/cts/src/webgpu/shader"
	// htmlFile               = "/Users/sarahmashay/Desktop/git-clone/gpuweb/wgsl/index.html"
)

func DiffRun() error {
	output := flag.String("output", "", "a file to write the compare outcome")
	patchFile := flag.String("patch", "", "a file to write the patch")
	oldPath := flag.String("a", prevVersion, "spec")
	newPath := flag.String("b", latestPublishedVersion, "spec")
	// oldPath := flag.String("a", localCtsDirectory+"/execution/builtin", "test-plan-a")
	// newPath := flag.String("b", v20211101, "test-plan-b")
	verbose := flag.Bool("verbose", false, "verbose")
	flag.Parse()

	c, err := compare(*oldPath, *newPath)
	if err != nil {
		return err
	}

	if c.old.isCTS && !c.new.isCTS {
		if len(c.old.rules) != len(c.old.ctsInfo) {
			return fmt.Errorf("expected equal length")
		}
		if err := c.setFrom(); err != nil {
			return err
		}
		if err := c.setTo(); err != nil {
			return err
		}

		patch, err := PatchCTS(*oldPath, *newPath, &c.old.ctsInfo)
		if err != nil {
			return err
		}

		if *patchFile != "" {
			writeFile(*patchFile, patch)
		} else {
			fmt.Println(patch)
		}
	}

	if *output != "" {
		writeFile(*output, c.result(*verbose))
	} else {
		fmt.Println(c.result(*verbose))
	}
	return err
}

// result returns string summering the compare outcome. ie the number of removed/added/unchanged rules.
// if verbose is true and the --old flag is a path cts directory adds cts info to the return string
func (c *Compare) result(verbose bool) string {
	res := ""
	res += "removed: " + strconv.Itoa(len(c.removedRules)) + "\n"
	res += "added: " + strconv.Itoa(len(c.addedRules)) + "\n"
	res += "unchanged: " + strconv.Itoa(len(c.unchangedRules)) + "\n"
	if verbose && c.old.isCTS {
		res += printCtsInfo(&c.old.ctsInfo, &c.old.status)
	}
	return res
}

type Status int

const (
	NOTMATCHED Status = 0
	MATCHED    Status = 1
	INVALID    Status = -2
)

// cmpRule holds the information gathered from a rule
type cmpRule struct {
	isCTS   bool
	rules   []Rule
	ctsInfo []ctsRuleInfo
	status  []Status
}

func (c cmpRule) Len() int {
	return len(c.rules)
}
func (c cmpRule) Less(i, j int) bool {
	str := []string{c.rules[i].uniqueId, c.rules[j].uniqueId}
	sort.Strings(str)
	return str[0] == c.rules[i].uniqueId
}
func (c cmpRule) Swap(i, j int) {
	c.rules[i], c.rules[j] = c.rules[j], c.rules[i]
	if len(c.status) != 0 {
		c.status[i], c.status[i] = c.status[j], c.status[j]
	}
	if c.isCTS {

		c.ctsInfo[i], c.ctsInfo[j] = c.ctsInfo[j], c.ctsInfo[i]
	}
}

// setTo determines the required updates for the old rules
// old rules are must be extracted from a cts directory, errors out otherwise.
func (c *Compare) setTo() error {
	if !c.old.isCTS {
		return fmt.Errorf("cannot set '.to' for rules not extracted from a local cts directory.\n"+
			"ie. '%v' is not a local cts directory", c.oldPath)
	}
	if len(c.old.rules) != len(c.old.status) {
		return fmt.Errorf("unexpected different lengths of 'status' and 'rules' slices")
	}
	for i := range c.old.ctsInfo {
		info := &c.old.ctsInfo[i]
		to := &c.old.ctsInfo[i].to
		testName := c.old.rules[i].testName
		if (info.from == Rule{}) {
			return fmt.Errorf("unexpected empty '.from' rule. testname: %v ", testName)
		} else {
			var err error
			info.nearest.editDistance, info.nearest.rule, err = getNearestRule(info.from, &c.new.rules)
			if err != nil {
				return err
			}
			switch c.old.status[i] {
			case MATCHED:
				if info.nearest.editDistance != 0 {
					return fmt.Errorf("unexpected MATCHED status with nonzero edit distance. testname: %v ", testName)
				} else {
					*to = Rule{}
					(*to).specURL = info.nearest.rule.specURL
				}
			case NOTMATCHED:
				*to = *info.nearest.rule
			default:
				return fmt.Errorf("unexpected invalid status. testname: %v ", testName)
			}
		}
	}
	return nil
}

// setFrom populates the 'old.form'
// 'old' must be extracted from a cts directory, errors out otherwise.
// 'from[i]' is the original test plan based on the 'rule[i]'
// ie. 'from[i]' is a test plan with the same uniqueId as rule[i], extracted from rule[i].specURL.
// the use for from[i]: when determining the nearest edit distance when rule[i] is not matched
func (c *Compare) setFrom() error {
	if !c.old.isCTS {
		return fmt.Errorf("cannot set .from for rules not extracted from a local cts directory")
	}
	if len(c.old.rules) != len(c.old.ctsInfo) {
		return fmt.Errorf("unexpected different lengths of 'rules' and 'ctsInfo'")
	}
	for i, r := range c.old.rules {
		if r.specURL == "" {
			return fmt.Errorf("unexpected empty specURL. test name: %v", r.testName)
		}
		v, err := c.mem.getVersion(r.specURL)
		if err != nil {
			return err
		}
		if f := v[UniqueId(r.uniqueId)]; f.isValid {
			c.old.ctsInfo[i].from = f.rule
		}
	}
	return nil
}

// hold the information for comparing two path containing wgsl rules
type Compare struct {
	oldPath        string  // path to the old wgsl rules. Must be a URL, local html file or a local cts direcotry.
	newPath        string  // path to the new wgsl rules. Must be a URL, local html file or a local cts direcotry.
	old            cmpRule // holds the information gathered on the old wgsl rules based while preforming the compare.
	new            cmpRule // holds the information gathered on the new' wgsl rules based while preforming the compare.
	addedRules     []*Rule // list of added rules.
	removedRules   []*Rule // list of removed rules.
	unchangedRules []*Rule // list of unchanged rules.
	mem            cache   // a cache holing all the extracted versions of wgsl rules.
}

// compare returns a Compare slice by comparing the rules extracted from @oldPath and @newPath
func compare(oldPath, newPath string) (*Compare, error) {
	var c *Compare = new(Compare)
	c.oldPath = oldPath
	c.newPath = newPath
	c.mem.init()

	if err := getRules(c.oldPath, &c.old, &c.mem); err != nil {
		return nil, err
	}
	if err := getRules(c.newPath, &c.new, &c.mem); err != nil {
		return nil, err
	}

	for _, x := range []cmpRule{c.old, c.new} {
		if x.isCTS && len(x.ctsInfo) != len(x.rules) {
			return c, fmt.Errorf("unexpected difference lengths of rules(%d) slice old ctsInfo(%d)",
				len(x.ctsInfo), len(x.rules))
		}
	}

	sort.Sort(c.old)
	sort.Sort(c.new)

	var err error
	c.unchangedRules, c.removedRules, err = compareRules(&c.old, &c.new)
	if err != nil {
		return c, err
	}
	_, c.addedRules, err = compareRules(&c.new, &c.old)
	if err != nil {
		return c, err
	}
	return c, nil
}

// compareRules compares two lists of rules and populates the 'status' slice
// status[i] is set to MATCHED if a rule in 'new' has the same uniqueId as 'old[i].uniqueId'
// otherwise status[i] is set to UNMATCHED
func compareRules(old, new *cmpRule) (matched, unMatched []*Rule, err error) {
	nMap := makeRulesMap(new.rules)
	for i := range old.rules {
		f := &(*old).rules[i]
		s := &(*old).status
		if f.uniqueId == "" {
			return nil, nil, fmt.Errorf("unexpected empty uniqueId. testname: %v ", f.testName)
		}
		if value := nMap[UniqueId(f.uniqueId)]; value.isValid {
			matched = append(matched, f)
			*s = append(*s, MATCHED)
		} else {
			unMatched = append(unMatched, f)
			*s = append(*s, NOTMATCHED)
		}
	}
	return matched, unMatched, nil
}

// getRules reads the 'path' and returns the extracted rules by populating the 'cmp.rules' slice
// if the 'path' points to a URL or an html file it adds a new version to the 'mem' cache
// it the path points to a cts directory it also populates the 'cmp.ctsInfo' slice
// return an error if it could not extract any rules from the path
func getRules(path string, cmp *cmpRule, mem *cache) error {
	scheme, inter, err := readPath(path)
	if err != nil {
		return err
	}
	switch scheme {
	case "http", "https", "file":
		node, ok := inter.(*html.Node)
		if !ok {
			return fmt.Errorf("failed to read the WGSL rules from '%v' of type: %v", path, scheme)
		}

		v, err := pathToVersion(path, scheme)
		if err != nil {
			return err
		}

		if err := mem.addVersion(path, node, v, &cmp.rules); err != nil {
			return err
		}
		cmp.isCTS = false

	case "directory":
		files, ok := inter.([]string)
		if !ok {
			return fmt.Errorf("failed to read the WGSL rules from '%v'. scheme: %v", path, scheme)
		}
		if err := readCTS(files, &cmp.rules, &cmp.ctsInfo); err != nil {
			return err
		}
		cmp.isCTS = true
	default:
		return fmt.Errorf("failed to read the WGSL rules from '%v'. scheme: %v", path, scheme)
	}

	return nil
}
