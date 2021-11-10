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
	"io/ioutil"
	"path/filepath"
	"regexp"
	"strconv"
	"strings"
)

type nearestRule struct {
	editDistance int
	rule         *Rule
}

// ctsPosition holds the information about the position of a CTS test in a file
type ctsPosition struct {
	path          string // the path to the file containing this CTS test
	index         int    // the index where this CTS test starts
	line          int    // the line number where this CTS test starts
	nextTestIndex int    // the index where the next cts test starts
	uniqueIdLine  int    // the line number of UniquId of this test
	specUrlLine   int    // the line number of specURL of this test
	gtest         string // the text of test plan if unimplemented. Empty string otherwise.
}
type ctsRuleInfo struct {
	isValid       bool        // true if this rule is extracted by parsing a CTS test
	isImplemented bool        // true if this CTS test is implemented
	position      ctsPosition // the ctsPosition of this CTS test
	rule          Rule        // the rule created for this CTS test
	from          Rule        // a rule read from specURL that has the same UniqueId
	to            Rule        // a rule to replace this CTS test with
	nearest       nearestRule
}

func printCtsInfo(info *[]ctsRuleInfo, s *[]Status) string {
	outLines := []string{}
	for j, i := range *info {
		status := ""
		if len(*s) > j {
			if (*s)[j] == MATCHED {
				status = "status: MATCHED"
			} else {
				status = "status: NOT MATCHED"
			}
		}
		if i.isValid {
			outLines = append(outLines, strings.Join([]string{
				"------------------------------------------",
				status,
				"path: " + i.position.path,
				"isImplemented: " + strconv.FormatBool(i.isImplemented),
				"start index: " + strconv.Itoa(i.position.index),
				"RULE:\n" + i.rule.toStr(),
				"FROM:\n" + i.from.toStr(),
				"TO:\n" + i.to.toStr(),
				"NEAREST Edit Distance: " + strconv.Itoa(i.nearest.editDistance),
				"NEAREST:\n" + i.nearest.rule.toStr(),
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

// readCTS reads each 'file' and parses the cts tests to populate ctsRuleInfo.
// TODO(sarahmashay): this function works assuming the order of uniqueId(),
// specURL(), desc(), and ... is fixed. Make this work in case the order .
func readCTS(files []string, rules *[]Rule, ctsInfo *[]ctsRuleInfo) error {
	for _, file := range files {

		uniqueIdList := []string{}
		specURLList := []string{}
		isImplList := []bool{}
		testNameList := []string{}
		positions := []ctsPosition{}
		if filepath.Ext(file) == ".ts" {
			buff, err := ioutil.ReadFile(file)
			if err != nil {
				return err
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
				uniqueIdList = append(uniqueIdList, string(uniqueId))
				uniqueIdIndex := strings.Index(content, string(uniqueId))
				p.uniqueIdLine = strings.Count(content[:uniqueIdIndex], "\n") + 1

				// specURL
				specURL = re.ExpandString(specURL, specURLTemplate, content, submatch)
				specURLList = append(specURLList, string(specURL))
				// assumed the order is not changed
				p.specUrlLine = p.uniqueIdLine + 1

				// testName
				testName = re.ExpandString(testName, testNameTemplate, content, submatch)
				testNameList = append(testNameList, string(testName))

				// gtest('testName')
				gtest = re.ExpandString(gtest, startTemplate, content, submatch)
				p.index = strings.Index(content, string(gtest))
				if p.index == -1 {
					return fmt.Errorf("unable to find: %v", string(gtest))
				}
				p.line = strings.Count(content, "\n") + 1
				p.path = file

				// params(<params>)
				params = re.ExpandString(params, paramsTemplate, content, submatch)

				// unimplemented|fn
				unImplIndex := strings.Index(content[p.index:], "\n  .unimplemented()")
				fnIndex := strings.Index(content[p.index:], "\n  .fn(")
				if unImplIndex == -1 && fnIndex == -1 {
					return fmt.Errorf("unable to find .fn() and .unimplemented() %v", string(params))
				}

				if fnIndex != -1 && (unImplIndex == -1 || unImplIndex > fnIndex) {
					isImplList = append(isImplList, true)
					p.gtest = ""
				} else {
					isImplList = append(isImplList, false)
					nextGTestIndex := strings.Index(content[p.index:], "\ng.test(")
					if nextGTestIndex == -1 {
						p.nextTestIndex = len(content)
					} else {
						p.nextTestIndex = nextGTestIndex + p.index
					}
					p.gtest = content[p.index:p.nextTestIndex]
				}
				positions = append(positions, p)
			}
		}

		for i := range uniqueIdList {
			rule := Rule{
				number:   i,
				uniqueId: string(uniqueIdList[i]),
				specURL:  string(specURLList[i]),
				testName: string(testNameList[i]),
			}
			*rules = append(*rules, rule)

			info := ctsRuleInfo{
				isValid:       true,
				isImplemented: isImplList[i],
				rule:          rule,
				position:      positions[i],
				// from:          nil,
				// to:            nil,
			}
			*ctsInfo = append(*ctsInfo, info)
		}
	}

	return nil
}
