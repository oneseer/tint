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

// diff-test-plan outputs the differences between two WGSL specifications.
//
// The tool parses the two WGSL specifications, creates the test
// plan for them, then compares them.
//
// To run:
//   go get golang.org/x/net/html # Only required once
//   go run tools/diff-test-plan/main.go --a=<path-to-first-spec> --b=<path-to-second-spec>

package main

import (
	"flag"
	"fmt"
	"sort"
	"strconv"

	"golang.org/x/net/html"
)

const (
	toolName88             = "diff-test-plan"
	latestPublishedVersion = "https://www.w3.org/TR/WGSL/"
	v20211101              = "https://www.w3.org/TR/2021/WD-WGSL-20211101/"
	previousVersion        = "https://www.w3.org/TR/2021/WD-WGSL-20211018/"
	v20211029              = "https://www.w3.org/TR/2021/WD-WGSL-20211029/"
	v20210929              = "https://www.w3.org/TR/2021/WD-WGSL-20210929/"
	// ctsPath                = "https://github.com/gpuweb/cts/tree/main/src/webgpu/sher"
	localCtsDirectory = "/Users/sarahmashay/Desktop/git-clone/cts/src/webgpu/shader"
	htmlFile          = "/Users/sarahmashay/Desktop/git-clone/gpuweb/wgsl/index.html"
)

func DiffRun() error {
	output := flag.String("output", "", "output file")
	patchFile := flag.String("patch", "", "patch file")
	oldPath := flag.String("a", localCtsDirectory+"/execution/builtin", "test-plan-a")
	newPath := flag.String("b", v20211101, "test-plan-b")
	flag.Parse()

	diff, err := getDiff(*oldPath, *newPath)
	if err != nil {
		return err
	}

	if *output != "" {
		writeFile(*output, result(diff))
	} else {
		fmt.Println(result(diff))
	}

	if diff.src.isCTS && !diff.dst.isCTS {
		if len(diff.src.rules) != len(diff.src.ctsInfo) {
			return fmt.Errorf("expected equal length")
		}
		// diff.setCtsFrom(&diff.src)
		if err := diff.setFrom(&diff.src); err != nil {
			return err
		}
		// diff.setCtsTo()
		if err := diff.setTo(); err != nil {
			return err
		}

		patch, err := PatchCTS(*oldPath, *newPath, &diff.src.ctsInfo)
		if err != nil {
			return err
		}
		debx(printCtsInfoWithStatus(&diff.src.ctsInfo, &diff.src.status))

		if *patchFile != "" {
			writeFile(*patchFile, patch)
		} else {
			fmt.Println(patch)
		}
	}
	return err
}

func result(diff *Compare) string {
	res := ""
	res += "removed: " + strconv.Itoa(len(diff.removedRules)) + "\n"
	res += "added: " + strconv.Itoa(len(diff.addedRules)) + "\n"
	res += "unchanged: " + strconv.Itoa(len(diff.unchangedRules)) + "\n"

	return res
}

type Status int

const (
	NOTFOUND Status = 0
	FOUND    Status = 1
	INVALID  Status = -2
)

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
	str := []string{c.rules[i].Sha, c.rules[j].Sha}
	sort.Strings(str)
	return str[0] == c.rules[i].Sha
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

func (c *Compare) setTo() error {
	for i := range c.src.ctsInfo {
		info := &c.src.ctsInfo[i]
		if (info.from == Rule{}) {
			// mark as error
			debx("FROM is empty")
			debx(c.src.rules[i].TestName)
			debx(debugR(c.src.rules[i]))
		} else {
			info.nearest.editDistance, _ = getNearestRule(info.from, &c.dst.rules, &info.nearest.rule)
			switch c.src.status[i] {
			case FOUND:
				if info.nearest.editDistance != 0 {
					return fmt.Errorf("setCtsTo: FOUND but nearest edit distance is nonzero")
				} else {
					info.to.URL = info.nearest.rule.URL
				}
			case NOTFOUND:
				info.to = info.nearest.rule

			default:
				// mark as error
				debx("status is invalid")
			}
		}
	}
	return nil
}

func (c *Compare) setFrom(a *cmpRule) error {
	if len(c.src.rules) != len(c.src.ctsInfo) {
		return fmt.Errorf("getCTSInfo: len(*rules) != len(*info)")
	}
	for i, r := range a.rules {
		info := a.ctsInfo[i]
		if info.isValid {
			v, err := c.mem.getVersion(r.URL)
			if err != nil {
				return err
			}
			if f := v[UniqueId(r.Sha)]; f.isValid {
				a.ctsInfo[i].from = f.rule
			}
		}
	}

	return nil
}

type Compare struct {
	srcPath        string
	dstPath        string
	src            cmpRule
	dst            cmpRule
	addedRules     []Rule
	removedRules   []Rule
	unchangedRules []Rule
	mem            cache
}

func getDiff(oldPath, newPath string) (*Compare, error) {
	var c *Compare = new(Compare)
	c.srcPath = oldPath
	c.dstPath = newPath
	c.removedRules = []Rule{}
	c.addedRules = []Rule{}
	c.unchangedRules = []Rule{}
	c.mem.init()

	if err := getRules(c.srcPath, &c.src, &c.mem); err != nil {
		return nil, err
	}
	if err := getRules(c.dstPath, &c.dst, &c.mem); err != nil {
		return nil, err
	}

	sort.Sort(c.src)
	sort.Sort(c.dst)

	c.unchangedRules, c.removedRules = c.diff(c.src, c.dst, &c.src.status)
	_, c.addedRules = c.diff(c.dst, c.src, &c.dst.status)

	return c, nil
}

func (c *Compare) diff(from cmpRule, to cmpRule, status *[]Status) (matched, unMatched []Rule) {
	toMap := makeRulesMap(&to.rules)
	for _, f := range from.rules {
		var s Status = INVALID
		if value := toMap[UniqueId(f.Sha)]; value.isValid {
			s = FOUND
			matched = append(matched, f)
		} else {
			s = NOTFOUND
			unMatched = append(unMatched, f)
		}
		*status = append(*status, s)
	}
	return matched, unMatched
}

func getRules(path string, cmp *cmpRule, mem *cache) error {
	scheme, inter, err := readPath(path)
	if err != nil {
		return err
	}
	switch scheme {
	case "http", "https", "file":
		node, ok := inter.(*html.Node)
		if !ok {
			return fmt.Errorf("failed to load the WGSL spec from '%v' of type: %v", path, scheme)
		}

		v, err := pathToVersion(path, scheme)
		if err != nil {
			return err
		}

		rs, err := mem.addVersion(path, node, v)
		if err != nil {
			return err
		}
		cmp.rules = *rs
		cmp.isCTS = false

	case "directory":
		files, ok := inter.([]string)
		if !ok {
			return fmt.Errorf("failed to load the WGSL spec of type: '%v', from '%v' ", scheme, path)
		}
		if err := readCTSRules(files, &cmp.rules, &cmp.ctsInfo); err != nil {
			return err
		}
		cmp.isCTS = true
	default:
		return fmt.Errorf("failed to load the WGSL spec of type: '%v', from '%v' ", scheme, path)
	}

	return nil
}

func debi(s int) {
	fmt.Println(strconv.Itoa(s))
}

func debx(s string) {
	fmt.Println(s)
}
