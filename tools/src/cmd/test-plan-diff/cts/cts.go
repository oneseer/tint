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

package cts

import (
	"fmt"
	"io/ioutil"
	"path/filepath"
	"regexp"
	"strconv"
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/rule"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/spec"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/unique"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/util"
)

// ctsPosition holds the information about the position of a CTS test in a file
type ctsPosition struct {
	Path          string // the path to the file containing this CTS test
	Index         int    // the index where this CTS test starts
	Line          int    // the line number where this CTS test starts
	NextTestIndex int    // the index where the next cts test starts
	UniqueIdLine  int    // the line number of UniquId of this test
	SpecUrlLine   int    // the line number of specURL of this test
	Gtest         string // the text of test plan if unimplemented. Empty string otherwise.
}
type Test struct {
	IsValid       bool        // true if this rule is extracted by parsing a CTS test
	IsImplemented bool        // true if this CTS test is implemented
	Position      ctsPosition // the ctsPosition of this CTS test
	Rule          rule.Rule   // the rule created for this CTS test
	From          rule.Rule   // a rule read from specURL that has the same UniqueId
	To            rule.Rule   // a rule to replace this CTS test with
	Nearest       rule.Nearest
}
type Tests []Test

func ToStr(info *Tests, s *[]util.Status) string {
	outLines := []string{}
	for j, i := range *info {
		status := ""
		if len(*s) > j {
			if (*s)[j] == util.MATCHED {
				status = "status: MATCHED"
			} else {
				status = "status: NOT MATCHED"
			}
		}
		if i.IsValid {
			outLines = append(outLines, strings.Join([]string{
				"------------------------------------------",
				status,
				"path: " + i.Position.Path,
				"isImplemented: " + strconv.FormatBool(i.IsImplemented),
				"start index: " + strconv.Itoa(i.Position.Index),
				"RULE:\n" + i.Rule.ToStr(),
				"FROM:\n" + i.From.ToStr(),
				"TO:\n" + i.To.ToStr(),
				"NEAREST Edit Distance: " + strconv.Itoa(i.Nearest.EditDistance),
				"NEAREST:\n" + i.Nearest.Rule.ToStr(),
			}, "\n"))
		}
	}
	return strings.Join(outLines, "\n")
}

var (
	backtik = string('`')
	tRe     = `g\.test\(\'(?P<testName>[^']*)\'\)\s*`
	uidRe   = `.uniqueId\(\'(?P<uniqueId>[0-9a-f]+)\'\)\s*`
	urlRe   = `.specURL\(\'(?P<specUrl>[^']*)\'\)\s*`
	desRe   = `\.desc\(\n\s*\` + backtik + `(?P<desc>[^\` + backtik + `]*)\` + backtik + `\s*\)\s*`
	pRe     = `\.params\((?P<params>.*)\s*`
	re      = regexp.MustCompile(tRe + uidRe + urlRe + desRe + pRe)
)

// read reads each 'file' and parses the cts tests to populate ctsRuleInfo.
// TODO(sarahmashay): this function works assuming the order of uniqueId(),
// specURL(), desc(), and ... is fixed. Make this work in case the order .
func Read(files []string, ctsInfo *Tests) (rules rule.List, err error) {
	for _, file := range files {

		uniqueIdList := []unique.Id{}
		specURLList := []spec.URL{}
		isImplList := []bool{}
		testNameList := []string{}
		positions := []ctsPosition{}
		if filepath.Ext(file) == ".ts" {
			buff, err := ioutil.ReadFile(file)
			if err != nil {
				return nil, err
			}
			content := string(buff)

			p := ctsPosition{}
			idTemplate := "$uniqueId"
			specURLTemplate := "$specUrl"
			testNameTemplate := "$testName"
			startTemplate := "g.test('$testName')"
			paramsTemplate := ".params($params"

			for _, submatch := range re.FindAllStringSubmatchIndex(content, -1) {
				uniqueId := []byte{}
				specURL := []byte{}
				testName := []byte{}
				gtest := []byte{}
				params := []byte{}
				// uniqueId
				uniqueId = re.ExpandString(uniqueId, idTemplate, content, submatch)
				uid, err := unique.ToId(string(uniqueId))
				if err != nil {
					return nil, err
				}
				uniqueIdList = append(uniqueIdList, uid)
				uniqueIdIndex := strings.Index(content, string(uniqueId))
				p.UniqueIdLine = strings.Count(content[:uniqueIdIndex], "\n") + 1

				// specURL
				specURL = re.ExpandString(specURL, specURLTemplate, content, submatch)
				url, err := spec.GetURL(string(specURL))
				if err != nil {
					return nil, err
				}
				specURLList = append(specURLList, url)
				// assumed the order is not changed
				p.SpecUrlLine = p.UniqueIdLine + 1

				// testName
				testName = re.ExpandString(testName, testNameTemplate, content, submatch)
				testNameList = append(testNameList, string(testName))

				// gtest('testName')
				gtest = re.ExpandString(gtest, startTemplate, content, submatch)
				p.Index = strings.Index(content, string(gtest))
				if p.Index == -1 {
					return nil, fmt.Errorf("unable to find: %v", string(gtest))
				}
				p.Line = strings.Count(content, "\n") + 1
				p.Path = file

				// params(<params>)
				params = re.ExpandString(params, paramsTemplate, content, submatch)

				// unimplemented|fn
				unImplIndex := strings.Index(content[p.Index:], "\n  .unimplemented()")
				fnIndex := strings.Index(content[p.Index:], "\n  .fn(")
				if unImplIndex == -1 && fnIndex == -1 {
					return nil, fmt.Errorf("unable to find .fn() and .unimplemented() %v", string(params))
				}

				if fnIndex != -1 && (unImplIndex == -1 || unImplIndex > fnIndex) {
					isImplList = append(isImplList, true)
					p.Gtest = ""
				} else {
					isImplList = append(isImplList, false)
					nextGTestIndex := strings.Index(content[p.Index:], "\ng.test(")
					if nextGTestIndex == -1 {
						p.NextTestIndex = len(content)
					} else {
						p.NextTestIndex = nextGTestIndex + p.Index
					}
					p.Gtest = content[p.Index:p.NextTestIndex]
				}
				positions = append(positions, p)
			}
		}

		for i := range uniqueIdList {
			rule := rule.Rule{
				Number:   i,
				UniqueId: uniqueIdList[i],
				SpecURL:  specURLList[i],
				TestName: string(testNameList[i]),
			}
			rules = append(rules, rule)

			info := Test{
				IsValid:       true,
				IsImplemented: isImplList[i],
				Rule:          rule,
				Position:      positions[i],
			}
			*ctsInfo = append(*ctsInfo, info)
		}
	}

	return rules, nil
}
