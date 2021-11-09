package main

import (
	"fmt"
	"io/ioutil"
	"os"
	"path/filepath"
	"regexp"
	"strconv"
	"strings"
)

type nearestRule struct {
	editDistance int
	rule         Rule
}
type ctsPosition struct {
	path           string // the path to the file containing this CTS test
	dotGTestIndex  int
	dotGTestLine   int
	dotParamsIndex int
	dotParamsLine  int
	uniqueIdLine   int // the line number of UniquId of this test
	specUrlLine    int // the line number of specURL of this test
	nextGTestIndex int
	gtest          string // the text of test plan if unimplemented. Empty string otherwise.
}
type ctsRuleInfo struct {
	isValid       bool        // true if this rule is extracted by parsing a CTS test
	isImplemented bool        // true if this CTS test is implemented
	position      ctsPosition // the postion of this CTS test in it's file
	rule          Rule        // the rule created for this CTS test
	from          Rule        // a rule read from specURL that has the same UniqueId
	to            Rule        // a rule to replace this CTS test with
	nearest       nearestRule
}

func dr(r *Rule) string {
	if r != nil {
		return debugR(*r)
	}
	return ""
}

func printCtsInfoWithStatus(info *[]ctsRuleInfo, s *[]Status) string {
	outLines := []string{}
	for j, i := range *info {
		st := ""
		if len(*s) > j {
			if (*s)[j] == FOUND {
				st = "status: FOUND"
			} else {
				st = "status: NOT FOUND"
			}
		}
		if i.isValid {
			outLines = append(outLines, strings.Join([]string{
				"------------------------------------------",
				st,
				"isImplemented: " + strconv.FormatBool(i.isImplemented),
				"file: " + i.position.path,
				"position: " + strconv.Itoa(i.position.dotGTestIndex) + " " + strconv.Itoa(i.position.dotParamsIndex),
				"Line: " + strconv.Itoa(i.position.dotGTestLine) + " " + strconv.Itoa(i.position.dotParamsLine),
				"cts path: " + i.position.path,
				"*THIS:\n" + dr(&i.rule),
				"*FROM:\n" + dr(&i.from),
				"*TO:\n" + dr(&i.to),
				"*NEAREST Edit Distance: " + strconv.Itoa(i.nearest.editDistance),
				"*NEAREST:\n" + dr(&i.nearest.rule),
			}, "\n"))
		}
	}
	return strings.Join(outLines, "\n")
}

var (
	backtik = string('`')
	// assumed the order is not changed
	tRe   = `g\.test\(\'(?P<testName>[^']*)\'\)\s*`
	uidRe = `.uniqueId\(\'(?P<uniqueId>[0-9a-f]+)\'\)\s*`
	urlRe = `.specURL\(\'(?P<specUrl>[^']*)\'\)\s*`
	desRe = `\.desc\(\n\s*\` + backtik + `(?P<desc>[^\` + backtik + `]*)\` + backtik + `\s*\)\s*`
	pRe   = `\.params\((?P<params>.*)\s*`
	re    = regexp.MustCompile(tRe + uidRe + urlRe + desRe + pRe)
)

func readCTSRules(dir string, rules *[]Rule, ctsInfo *[]ctsRuleInfo) error {
	var files []string
	err := filepath.Walk(dir, func(path string, info os.FileInfo, err error) error {
		files = append(files, path)
		return nil
	})
	if err != nil {
		panic(err)
	}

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
				// UniqueId
				uniqueId = re.ExpandString(uniqueId, idTemplate, content, submatch)
				uniqueIdList = append(uniqueIdList, string(uniqueId))
				uniqueIdIndex := strings.Index(content, string(uniqueId))
				p.uniqueIdLine = strings.Count(content[:uniqueIdIndex], "\n") + 1

				// URL
				specURL = re.ExpandString(specURL, specURLTemplate, content, submatch)
				specURLList = append(specURLList, string(specURL))
				// assumed the order is not changed
				p.specUrlLine = p.uniqueIdLine + 1

				// Test Name
				testName = re.ExpandString(testName, testNameTemplate, content, submatch)
				testNameList = append(testNameList, string(testName))

				// gtest('testName')
				gtest = re.ExpandString(gtest, startTemplate, content, submatch)
				p.dotGTestIndex = strings.Index(content, string(gtest))
				if p.dotGTestIndex == -1 {
					return fmt.Errorf("unable to find: %v", string(gtest))
				}
				p.dotGTestLine = strings.Count(content[:p.dotGTestIndex], "\n") + 1
				p.path = file

				// .params(<params>)
				params = re.ExpandString(params, paramsTemplate, content, submatch)
				testNameIndex := strings.Index(content, string(testName))
				p.dotParamsIndex = testNameIndex + strings.Index(content[testNameIndex:], string(params))
				if p.dotParamsIndex == -1 {
					return fmt.Errorf("unable to find %v", string(params))
				}
				p.dotParamsLine = strings.Count(content[:p.dotParamsIndex], "\n") + 1

				// .unimplemented|fn
				unImplIndex := strings.Index(content[p.dotParamsIndex:], "\n  .unimplemented()")
				fnIndex := strings.Index(content[p.dotParamsIndex:], "\n  .fn(")
				if unImplIndex == -1 && fnIndex == -1 {
					return fmt.Errorf("unable to find .fn() and .unimplemented() %v", string(params))
				}

				if fnIndex != -1 && (unImplIndex == -1 || unImplIndex > fnIndex) {
					isImplList = append(isImplList, true)
					p.gtest = ""
				} else {
					isImplList = append(isImplList, false)
					nextGTestIndex := strings.Index(content[p.dotGTestIndex:], "\ng.test(")
					if nextGTestIndex == -1 {
						p.nextGTestIndex = len(content)
					} else {
						p.nextGTestIndex = nextGTestIndex + p.dotGTestIndex
					}

					// debx(p.path)
					// debx(string(testName))
					// debi(p.dotGTestIndex)
					// debi(p.nextGTestIndex)
					p.gtest = content[p.dotGTestIndex:p.nextGTestIndex]
				}

				positions = append(positions, p)
			}
		}

		for i := range uniqueIdList {
			rule := Rule{
				Number:   i,
				Sha:      string(uniqueIdList[i]),
				URL:      string(specURLList[i]),
				TestName: string(testNameList[i]),
			}
			*rules = append(*rules, rule)

			info := ctsRuleInfo{
				isValid:       true,
				isImplemented: isImplList[i],
				rule:          rule,
				position:      positions[i],
				from:          Rule{},
				to:            Rule{},
			}
			*ctsInfo = append(*ctsInfo, info)
		}
	}

	return nil
}

func isCTS(path string) (isCTS bool, err error) {
	if !strings.Contains(path, "http") {
		fileInfo, err := os.Stat(path)
		if err != nil {
			return true, err
		}

		if fileInfo.IsDir() {
			return true, nil
		}
	}
	return false, nil
}
