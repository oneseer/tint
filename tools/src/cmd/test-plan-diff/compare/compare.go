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
// This tool parses the two WGSL specifications, extracts their rules then compares them.
//
// To run:
//   go get golang.org/x/net/html # Only required once
//   go run cmd/test-plan-diff/main.go cmd/test-plan-diff/plan.go cmd/test-plan-diff/diff.go cmd/test-plan-diff/rule.go cmd/test-plan-diff/url.go cmd/test-plan-diff/cts.go cmd/test-plan-diff/levenshtein.go cmd/test-plan-diff/patch.go cmd/test-plan-diff/read.go --a=<path-to-first-spec> --b=<path-to-second-spec>

// TODO(sarahmashay) figure out how to upload these files as packages.
// Then import them in main.go instead of writing each on the command.

package compare

import (
	"flag"
	"fmt"
	"sort"
	"strconv"

	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/cmp"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/cts"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/patch"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/read"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/rule"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/spec"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/unique"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/util"
)

const (
	latestPublishedVersion = "https://www.w3.org/TR/WGSL/"
	// prevVersion            = "https://www.w3.org/TR/2021/WD-WGSL-20211018/"
	prevVersion = "/Users/sarahmashay/Desktop/git-clone/cts/src/webgpu/shader/execution"
)

func Run() error {
	output := flag.String("output", "", "a file to write the compare outcome")
	patchFile := flag.String("patch", "", "a file to write the patch")
	oldPath := flag.String("a", prevVersion, "spec")
	newPath := flag.String("b", latestPublishedVersion, "spec")
	verbose := flag.Bool("verbose", false, "verbose")
	flag.Parse()

	c, err := compare(*oldPath, *newPath)
	if err != nil {
		return err
	}

	if c.old.HasTest() && !c.new.HasTest() {
		// if len(c.old.Tests) != len(c.old.Tests) {
		// 	return fmt.Errorf("expected equal length")
		// }
		if err := c.setFrom(); err != nil {
			return err
		}
		if err := c.setTo(); err != nil {
			return err
		}

		patch, err := patch.Get(*oldPath, *newPath, &c.old.Tests)
		if err != nil {
			return err
		}

		if *patchFile != "" {
			util.WriteFile(*patchFile, patch)
		} else {
			fmt.Println(patch)
		}
	}

	if *output != "" {
		util.WriteFile(*output, c.result(*verbose))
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
	if verbose && c.old.HasTest() {
		res += cts.ToStr(&c.old.Tests, &c.old.Status)
	}
	return res
}

// setTo determines the required updates for the old rules
// old rules are must be extracted from a cts directory, errors out otherwise.
func (c *Compare) setTo() error {
	if !c.old.HasTest() {
		return fmt.Errorf("cannot set '.to' for rules not extracted from a local cts directory.\n"+
			"ie. '%v' is not a local cts directory", c.oldPath)
	}
	if len(c.old.Raw) != len(c.old.Status) {
		return fmt.Errorf("unexpected different lengths of 'status' and 'Rules' slices")
	}
	for i := range c.old.Tests {
		info := &c.old.Tests[i]
		to := &c.old.Tests[i].To
		testName := c.old.Raw[i].TestName
		if (info.From == rule.Rule{}) {
			return fmt.Errorf("unexpected empty '.from' rule. testname: %v ", testName)
		} else {
			var err error
			info.Nearest.EditDistance, info.Nearest.Rule, err = info.From.GetNearest(&c.new.Raw)
			if err != nil {
				return err
			}
			switch c.old.Status[i] {
			case util.MATCHED:
				if info.Nearest.EditDistance != 0 {
					return fmt.Errorf("unexpected MATCHED status with nonzero edit distance. testname: %v ", testName)
				} else {
					*to = rule.Rule{}
					(*to).SpecURL = info.Nearest.Rule.SpecURL
				}
			case util.NOTMATCHED:
				*to = *info.Nearest.Rule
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
	if !c.old.HasTest() {
		return fmt.Errorf("cannot set .from for rules not extracted from a local cts directory")
	}
	for i, r := range c.old.Raw {
		if (r.SpecURL == spec.URL{}) {
			return fmt.Errorf("unexpected empty specURL. test name: %v", r.TestName)
		}
		err := c.lookup(r.UniqueId, r.SpecURL, &c.old.Tests[i].From)
		if err != nil {
			return err
		}
	}
	return nil
}

func (c *Compare) lookup(uid unique.Id, url spec.URL, r *rule.Rule) error {
	result, err := c.getRules(url.Path)
	if err != nil {
		return err
	}
	*r = result.Map.Map[uid].Rule
	return nil
}

func (c *Compare) getRules(path string) (cmp cmp.Info, err error) {
	var orig spec.Origin
	if err := orig.Set(path); err != nil {
		return cmp, err
	}

	// this version of spec is already cached
	if result, valid := c.mem.Get(orig); valid {
		cmp.Raw = result.Rules
		cmp.Map = result
		return cmp, nil
	}
	// read this spec and cache it
	if cmp, err = read.Run(orig, &c.mem); err != nil {
		return cmp, err
	}
	return cmp, nil
}

// hold the information for comparing two path containing wgsl rules
type Compare struct {
	oldPath        string       // path to the old wgsl rules. Must be a URL, local html file or a local cts direcotry.
	newPath        string       // path to the new wgsl rules. Must be a URL, local html file or a local cts direcotry.
	old            cmp.Info     // holds the information gathered on the old wgsl rules based while preforming the compare.
	new            cmp.Info     // holds the information gathered on the new' wgsl rules based while preforming the compare.
	addedRules     []*rule.Rule // list of added rules.
	removedRules   []*rule.Rule // list of removed rules.
	unchangedRules []*rule.Rule // list of unchanged rules.
	mem            rule.Cache   // a cache holing all the extracted versions of wgsl rules.
}

// compare returns a Compare slice by comparing the rules extracted from @oldPath and @newPath
func compare(oldPath, newPath string) (c *Compare, err error) {
	c = new(Compare)
	c.oldPath = oldPath
	c.newPath = newPath
	c.mem.Make()

	if c.old, err = c.getRules(c.oldPath); err != nil {
		return nil, err
	}
	if c.new, err = c.getRules(c.newPath); err != nil {
		return nil, err
	}

	for _, x := range []cmp.Info{c.old, c.new} {
		if x.HasTest() && len(x.Tests) != len(x.Raw) {
			return c, fmt.Errorf("unexpected difference lengths of rules(%d) slice old Info(%d)",
				len(x.Tests), len(x.Raw))
		}
	}

	sort.Sort(c.old)
	sort.Sort(c.new)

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
func compareRules(old, new *cmp.Info) (matched, unMatched []*rule.Rule, err error) {
	for i := range old.Raw {
		f := &(*old).Raw[i]
		s := &(*old).Status
		if f.UniqueId == "" {
			return nil, nil, fmt.Errorf("unexpected empty uniqueId. testname: %v ", f.TestName)
		}
		if value := new.Map.Map[f.UniqueId]; value.Valid {
			matched = append(matched, f)
			*s = append(*s, util.MATCHED)
		} else {
			unMatched = append(unMatched, f)
			*s = append(*s, util.NOTMATCHED)
		}
	}
	return matched, unMatched, nil
}
