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
	"bufio"
	"fmt"
	"sort"
	"strings"
)

// TODO
// nearest sort the ones your mapping to. map the one with least distance.

type FilePath string
type subPatch struct {
	start  int    // The line number this patch starts.
	count  int    // The number of modified lines.
	change string // The text to be added or removed.
}
type patch struct {
	filePath string   // the file this patch applies to.
	title    string   // The file names of the subsequent changes
	subTitle string   // The file names of the subsequent changes
	change   string   // Added/removed lines. Each line must start with "-" and "+".
	plus     subPatch // Info of the added part of the patch.
	minus    subPatch // Info of the removed part of the patch.
}

type patches []patch

func (p patches) Len() int {
	return len(p)
}
func (p patches) Less(i, j int) bool {

	if p[i].filePath != p[j].filePath {
		str := []string{p[i].filePath, p[j].filePath}
		sort.Strings(str)
		return str[0] == p[i].filePath
	}

	return p[i].minus.start < p[j].minus.start
}
func (p patches) Swap(i, j int) {
	p[i], p[j] = p[j], p[i]
}

func (ps patches) patchesToString() string {
	sort.Sort(ps)
	s := ""
	prevFile := ""
	extraLines := 0
	for _, p := range ps {
		if prevFile == "" || prevFile != p.filePath {
			s += p.title + "\n" + p.subTitle + "\n"
			prevFile = p.filePath
			extraLines = 0
		}
		whichLines := sprint(whichLinesTemplate, p.minus.start, p.minus.count, p.plus.start, p.plus.count+extraLines)
		extraLines += p.plus.count - p.minus.count
		s += joinWithNewLine(whichLines, p.change) + "\n"
	}
	return s
}

func PatchCTS(ctsPath string, specPath string, cts *[]ctsRuleInfo) (string, error) {
	var patches patches
	for _, c := range *cts {
		if !c.isValid {
			return "", fmt.Errorf("invalid cts rule info")
		}

		if c.nearest.editDistance < 0 {
			return "", fmt.Errorf("unexpected edit distance: %d", c.nearest.editDistance)
		}

		if c.nearest.editDistance == 0 {
			if c.rule.URL != c.nearest.rule.URL {
				p, err := getPatchSpecURL(c.rule.TestName, c.position.path, c.position.specUrlLine, c.rule.URL, c.nearest.rule.URL)
				if err != nil {
					return "", err
				}

				patches = append(patches, p)
			}
		} else {
			if !c.isImplemented {
				//update the test plan
				p, err := getPatchUnimplemented(c.rule.TestName, c.position.gtest, c.nearest.rule, c.position.dotGTestLine, c.position.path)
				if err != nil {
					return "", err
				}
				patches = append(patches, p)
			} else {
				// update UniqueId and specURL. Add a comment for manual check.
				p, err := getPatchSpecURLAndUniqueId(
					c.rule.TestName, c.position.path,
					c.rule.Sha, c.nearest.rule.Sha,
					c.rule.URL, c.nearest.rule.URL,
					c.position.uniqueIdLine, c.position.specUrlLine)
				if err != nil {
					return "", err
				}
				patches = append(patches, p)
			}
		}
	}
	return patches.patchesToString(), nil
}

const (
	titleTemplate    = `diff --git a/%v b/%v`
	subTitleTemplate = `--- a/%v
+++ b/%v`
	whichLinesTemplate = `@@ -%d,%d +%d,%d @@`
	uniqueIdTemplate   = `  .uniqueId('%v')`
	urlTemplate        = `  .specURL('%v')`
	manualCheckMarker  = "  //TODO(sarahM0): Update this test"
)

func getPatchSpecURL(testName string, filePath string, line int, oldURL string, newURL string) (patch, error) {
	var p patch
	if line < 0 {
		return patch{}, fmt.Errorf("line number less than zero: %d. test name: %s", line, testName)
	}
	i := strings.Index(filePath, "src/webgpu/")
	if i < 0 {
		return patch{}, fmt.Errorf("invalid filePath:%s test name: %s", filePath, testName)
	}
	p.filePath = filePath[i:]
	p.title = sprint(titleTemplate, p.filePath, p.filePath)
	p.subTitle = sprint(subTitleTemplate, p.filePath, p.filePath)

	p.minus.start = line
	p.minus.count = 1
	p.minus.change = sprint(urlTemplate, oldURL)

	p.plus.start = line
	p.plus.count = 1
	p.plus.change = sprint(urlTemplate, newURL)
	p.change = joinWithNewLine(appendLines(p.minus.change, "-"), appendLines(p.plus.change, "+"))
	return p, nil
}

func getPatchSpecURLAndUniqueId(testName, filePath, oldUniqueId, newUniqueId, oldURL, newURL string, uniqueIdLine, specUrlLine int) (patch, error) {
	p := patch{}

	if uniqueIdLine < 0 {
		return patch{}, fmt.Errorf("uniqueId line number is less than zero: %d. test name: %s", uniqueIdLine, testName)
	}
	if specUrlLine != uniqueIdLine+1 {
		return patch{}, fmt.Errorf("specUrlline != uniqueIdLine+1: %d != %d + 1. test name: %s", specUrlLine, uniqueIdLine, testName)
	}

	i := strings.Index(filePath, "src/webgpu/")
	if i < 0 {
		return patch{}, fmt.Errorf("invalid filePath:%s. test name: %s", filePath, testName)
	}
	p.filePath = filePath[i:]
	p.title = sprint(titleTemplate, p.filePath, p.filePath)
	p.subTitle = sprint(subTitleTemplate, p.filePath, p.filePath)

	p.minus.start = uniqueIdLine
	p.minus.count = 2
	p.minus.change = joinWithNewLine(sprint(uniqueIdTemplate, oldUniqueId), sprint(urlTemplate, oldURL))

	p.plus.start = uniqueIdLine
	p.plus.count = 3
	p.plus.change = joinWithNewLine(
		manualCheckMarker,
		sprint(uniqueIdTemplate, newUniqueId),
		sprint(urlTemplate, newURL))
	p.change = joinWithNewLine(appendLines(p.minus.change, "-"), appendLines(p.plus.change, "+"))
	return p, nil
}

func getPatchUnimplemented(testName string, oldTest string, newRule Rule, startLine int, filePath string) (patch, error) {
	p := patch{}
	if startLine < 0 {
		return patch{}, fmt.Errorf("start line number is less than zero: %d. test name: %s", startLine, testName)
	}
	i := strings.Index(filePath, "src/webgpu/")
	if i < 0 {
		return patch{}, fmt.Errorf("invalid file path:%s. test name: %s", filePath, testName)
	}
	p.filePath = filePath[i:]
	p.title = sprint(titleTemplate, p.filePath, p.filePath)
	p.subTitle = sprint(subTitleTemplate, p.filePath, p.filePath)

	newTest := testPlan(newRule)
	if newTest == "" {
		return patch{}, fmt.Errorf("empty new test. test name: %s", testName)
	}
	p.minus.change, p.plus.change = trimEqualEnd(oldTest, newTest)
	p.minus.start = startLine
	p.minus.count = strings.Count(p.minus.change, "\n") + 1
	p.plus.count = strings.Count(p.plus.change, "\n") + 1
	p.change = appendLines(p.minus.change, "-") + "\n" + appendLines(p.plus.change, "+")
	return p, nil
}

func joinWithNewLine(s ...string) string {
	return strings.Join(s, "\n")
}
func sprint(format string, a ...interface{}) string {
	sb := strings.Builder{}
	sb.WriteString(fmt.Sprintf(format, a...))
	return sb.String()
}

func getLines(str string) []string {
	lines := []string{}
	scanner := bufio.NewScanner(strings.NewReader(str))
	for scanner.Scan() {
		lines = append(lines, scanner.Text())
	}
	return lines
}

func trimEqualEnd(aStr string, bStr string) (aTrim, bTrim string) {
	aLines := getLines(aStr)
	bLines := getLines(bStr)
	a := len(aLines) - 1
	b := len(bLines) - 1
	for a > 0 && b > 0 && aLines[a] == bLines[b] {
		a--
		b--
	}
	return strings.Join(aLines[:a+1], "\n"), strings.Join(bLines[:b+1], "\n")
}
func appendLines(s, a string) string {
	return a + strings.ReplaceAll(s, "\n", "\n"+a)
}
