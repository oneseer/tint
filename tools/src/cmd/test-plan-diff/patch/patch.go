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

package patch

import (
	"bufio"
	"fmt"
	"sort"
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/cts"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/plan"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/rule"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/unique"
)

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

// patchesToString creates the final patch string by combining individual patch information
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

// Get returns a string that when applied ie. "git apply --unidiff-zero patch.diff"
// it transforms the tests in 'ctsPath' to the ones created from the 'specPath'
func Get(ctsPath, specPath string, cts *cts.Tests) (string, error) {
	patches := patches{}
	for _, c := range *cts {
		if !c.IsValid {
			return "", fmt.Errorf("invalid cts rule info")
		}
		if c.Nearest.EditDistance < 0 || c.Nearest.Rule == nil {
			return "", fmt.Errorf("nearest distance is less than 0, test name: %v", c.Rule.TestName)
		}
		if c.Nearest.EditDistance < 0 || c.Nearest.Rule == nil {
			return "", fmt.Errorf("nearest rule is nil, test name: %v", c.Rule.TestName)
		}

		if c.Nearest.EditDistance == 0 {
			if c.Rule.SpecURL != (*c.Nearest.Rule).SpecURL {
				p, err := getPatchSpecURL(c.Rule.TestName, c.Position.Path, c.Rule.SpecURL.Path, c.Nearest.Rule.SpecURL.Path, c.Position.SpecUrlLine)
				if err != nil {
					return "", err
				}

				patches = append(patches, p)
			}
		} else {
			if !c.IsImplemented {
				//update the whole test plan
				p, err := getPatchUnimplemented(c.Rule.TestName,
					c.Position.Gtest,
					c.Position.Path,
					*c.Nearest.Rule,
					c.Position.Line)
				if err != nil {
					return "", err
				}
				patches = append(patches, p)
			} else {
				// update uniqueId and SpecURL and add a comment to mark this test as requiring a manual check.
				p, err := getPatchSpecURLAndUniqueId(
					c.Rule.TestName, c.Position.Path,
					c.Rule.UniqueId, c.Nearest.Rule.UniqueId,
					c.Rule.SpecURL.Path, c.Nearest.Rule.SpecURL.Path,
					c.Position.UniqueIdLine, c.Position.SpecUrlLine)
				if err != nil {
					return "", err
				}
				patches = append(patches, p)
			}
		}
	}

	// TODO(sarahmashay): add the new test plans to the patch.
	// ie. the ones from the specPath that are not used as a nearest rule.
	return patches.patchesToString(), nil
}

const (
	titleTemplate    = `diff --git a/%v b/%v`
	subTitleTemplate = `--- a/%v
+++ b/%v`
	whichLinesTemplate = `@@ -%d,%d +%d,%d @@`
	uniqueIdTemplate   = `  .uniqueId('%v')`
	urlTemplate        = `  .SpecURL('%v')`
	manualCheckMarker  = "  //TODO(sarahM0): Update this test"
)

// getPatchSpecURL creates and returns the patch information if SpecURL is changed.
// TestName: the name of the test requiring SpecURL update.
// filePath: the path to the file ending in '.*.spec.ts' where test is read from.
// oldURL: the old SpecURL.
// newURL: the new SpecURL that is going to replace the old one.
// line: the line# of the '.SpecURL(oldURL)' requiring an update.
func getPatchSpecURL(testName, filePath string, oldURL, newURL string, line int) (patch, error) {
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
	p.change = joinWithNewLine(prependLines(p.minus.change, "-"), prependLines(p.plus.change, "+"))
	return p, nil
}

// getPatchSpecURLAndUniqueId creates and returns the patch information if uniqueId and SpecURL is changed.
// TestName: the name of the test requiring the update.
// filePath: the path to the file ending in '.*.spec.ts' where test is read from.
// oldUniqueId: the old uniqueId.
// newUniqueId: the new uniqueId that is going to replace the old one.
// oldURL: the old SpecURL.
// newURL: the new SpecURL that is going to replace the old one.
// uniqueIdLine: the line# of the '.uniqueId(oldUniqueId)' requiring an update.
// specUrlLine: the line# of the '.SpecURL(oldURL)' requiring an update.
func getPatchSpecURLAndUniqueId(testName, filePath string, oldUniqueId, newUniqueId unique.Id, oldURL, newURL string, uniqueIdLine, specUrlLine int) (patch, error) {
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
	p.change = joinWithNewLine(prependLines(p.minus.change, "-"), prependLines(p.plus.change, "+"))
	return p, nil
}

// getPatchUnimplemented creates and returns the patch information to update an unimplemented test plan.
// TestName: the name of the test requiring the update. used in error msg.
// oldTest: the old test string that needs update.
// filePath: the path to the file ending in '.*.spec.ts' where test is read from.
// newRule: the new rule that is going to replace the old one.
// startLine: the line# of the old test starts in 'filePath'.
func getPatchUnimplemented(TestName, oldTest, filePath string, newRule rule.Rule, startLine int) (patch, error) {
	p := patch{}
	if startLine < 0 {
		return patch{}, fmt.Errorf("start line number is less than zero: %d. test name: %s", startLine, TestName)
	}
	i := strings.Index(filePath, "src/webgpu/")
	if i < 0 {
		return patch{}, fmt.Errorf("invalid file path:%s. test name: %s", filePath, TestName)
	}
	p.filePath = filePath[i:]
	p.title = sprint(titleTemplate, p.filePath, p.filePath)
	p.subTitle = sprint(subTitleTemplate, p.filePath, p.filePath)

	newTest := plan.GetTest(newRule)
	if newTest == "" {
		return patch{}, fmt.Errorf("empty new test. test name: %s", TestName)
	}
	p.minus.change, p.plus.change = trimEqualEnd(oldTest, newTest)
	p.minus.start = startLine
	p.minus.count = strings.Count(p.minus.change, "\n") + 1
	p.plus.count = strings.Count(p.plus.change, "\n") + 1
	p.change = prependLines(p.minus.change, "-") + "\n" + prependLines(p.plus.change, "+")
	return p, nil
}

// joinWithNewLine return a string created from joining the input strings with a new line
func joinWithNewLine(s ...string) string {
	return strings.Join(s, "\n")
}

// sprint returns the string that is generated by populating the format string with 'a'.
func sprint(format string, a ...interface{}) string {
	sb := strings.Builder{}
	sb.WriteString(fmt.Sprintf(format, a...))
	return sb.String()
}

// getLines for a given multiline string it returns an array of strings, each element is a line of 'srt'.
func getLines(str string) []string {
	lines := []string{}
	scanner := bufio.NewScanner(strings.NewReader(str))
	for scanner.Scan() {
		lines = append(lines, scanner.Text())
	}
	return lines
}

// trimEqualEnd given two multiline strings, removes the equal lines from the end and returns the trimmed copies.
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

// prependLines prefixes each line of the string 's' with string 'a' and returns it.
func prependLines(s, a string) string {
	return a + strings.ReplaceAll(s, "\n", "\n"+a)
}
