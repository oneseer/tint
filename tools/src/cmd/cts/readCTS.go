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
	path           string
	dotGTestIndex  int
	dotParamsIndex int
}
type ctsRuleInfo struct {
	isValid       bool        // true if this rule is extracted by parsing a CTS test
	isImplemented bool        // true if this CTS test is implemented
	position      ctsPosition // the postion of this CTS test in it's file
	rule          Rule        // the rule created for this CTS test
	from          Rule        // a rule read from specURL that has the same UniqueId
	to            Rule        // a rule to replace this CTS test with
	nearest       nearestRule
	// file          string      // the path to the file containing this CTS test
	// testName      string      // the name of this CTS test
	// specURL       string      // the specURL of this CTS test
	// UniqueId      UniqueId    // the UniqueId of this CTS test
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
				"position: " + strconv.Itoa(i.position.dotGTestIndex) + " " + strconv.Itoa(i.position.dotParamsIndex),
				"cts path: " + i.position.path,
				"*THIS:\n" + dr(&i.rule),
				"*NEAREST:\n" + dr(&i.nearest.rule),
				"*NEAREST Edit Distance: " + strconv.Itoa(i.nearest.editDistance),
				"*TO:\n" + dr(&i.to),
				"*FROM:\n" + dr(&i.from),
			}, "\n"))
		}
	}
	return strings.Join(outLines, "\n")
}
func printCtsInfo(info *[]ctsRuleInfo) string {
	outLines := []string{}
	for _, i := range *info {
		if i.isValid {
			outLines = append(outLines, strings.Join([]string{
				"isImplemented: " + strconv.FormatBool(i.isImplemented),
				"position: " + strconv.Itoa(i.position.dotGTestIndex) + " " + strconv.Itoa(i.position.dotParamsIndex),
				"cts path: " + i.position.path,
				"*THIS:\n" + dr(&i.rule),
				"*NEAREST:\n" + dr(&i.nearest.rule),
				"*NEAREST Edit Distance: " + strconv.Itoa(i.nearest.editDistance),
				"*TO:\n" + dr(&i.to),
				"*FROM:\n" + dr(&i.from),
				// "FROM:\n" + i.from.TestName,
			}, "\n"))
		}
	}
	return strings.Join(outLines, "\n")
}

var (
	reTestName   = regexp.MustCompile(`\ng\.test\(\'(?P<testName>.*)\'\)\n  .uniqueId`)
	reUniqueId   = regexp.MustCompile(`uniqueId\(\'(?P<uniqueId>[0-9a-f]+)\'\)`)
	reCTSSpecURL = regexp.MustCompile(`specURL\(\'(?P<specUrl>[https:\/\/www.w3.org\/TR\/].*)\'\)`)
	reGen        = regexp.MustCompile(`g.test(.*)\s*.uniqueId([0-9a-f]+)`)
)

func readCTSRules(dir string, rules *[]Rule, ctsInfo *[]ctsRuleInfo) ([]string, error) {
	// debz2("readCTSRules")
	var files []string
	err := filepath.Walk(dir, func(path string, info os.FileInfo, err error) error {
		files = append(files, path)
		return nil
	})
	if err != nil {
		panic(err)
	}

	allIds := []string{}
	foundIds := []string{}
	foundURLs := []string{}
	foundTestNames := []string{}
	isImpl := []bool{}
	positions := []ctsPosition{}

	for _, file := range files {
		if filepath.Ext(file) == ".ts" {
			buff, err := ioutil.ReadFile(file)
			if err != nil {
				return []string{}, err
			}
			content := string(buff)

			p := ctsPosition{}
			p.path = file
			idTemplate := "$uniqueId"
			specURLTemplate := "$specUrl"
			testNameTemplate := "$testName"
			startTemplate := "g.test($testName"
			for _, submatch := range reUniqueId.FindAllStringSubmatchIndex(content, -1) {
				id := []byte{}
				id = reUniqueId.ExpandString(id, idTemplate, content, submatch)
				foundIds = append(foundIds, string(id))
				allIds = append(allIds, string(id))

				idIndex := strings.Index(content, string(id))
				nextUnimplementedIndex := strings.Index(content[idIndex:], "\n  .unimplemented();")
				nextTestIndex := strings.Index(content[idIndex:], "\ng.test(")
				nextFnIndex := strings.Index(content[idIndex:], "\n  .fn(")
				nextParamIndex := strings.Index(content[idIndex:], "\n  .params(")
				if nextUnimplementedIndex != -1 && (nextUnimplementedIndex < nextTestIndex || nextTestIndex == -1) {
					isImpl = append(isImpl, false)
				} else if nextFnIndex != -1 && (nextFnIndex < nextTestIndex || nextTestIndex == -1) {
					isImpl = append(isImpl, true)
				} else {
					return nil, fmt.Errorf("cannot to find .fn() nor .unimplemented()")
				}
				p.dotParamsIndex = nextParamIndex
			}
			for _, submatch := range reCTSSpecURL.FindAllStringSubmatchIndex(content, -1) {
				specUrl := []byte{}
				specUrl = reCTSSpecURL.ExpandString(specUrl, specURLTemplate, content, submatch)
				foundURLs = append(foundURLs, string(specUrl))
			}
			for _, submatch := range reTestName.FindAllStringSubmatchIndex(content, -1) {
				testName := []byte{}
				testName = reTestName.ExpandString(testName, testNameTemplate, content, submatch)
				foundTestNames = append(foundTestNames, string(testName))
				gtest := []byte{}
				testName = reTestName.ExpandString(gtest, startTemplate, content, submatch)
				p.dotGTestIndex = strings.Index(content, string(gtest))
				if p.dotGTestIndex == -1 {
					return nil, fmt.Errorf("unable to find .gtest(.*)")
				}
				positions = append(positions, p)
			}
		}
	}
	if len(foundIds) != len(foundURLs) || len(foundURLs) != len(foundTestNames) {
		return []string{}, fmt.Errorf("unexpected difference in length of submatches")
	}
	for i, id := range foundIds {
		rule := Rule{
			Number:   i,
			Sha:      string(id),
			URL:      foundURLs[i],
			TestName: foundTestNames[i],
		}
		*rules = append(*rules, rule)
		info := ctsRuleInfo{
			isValid:       true,
			isImplemented: isImpl[i],
			rule:          rule,
			position:      positions[i],
			from:          Rule{},
			to:            Rule{},
		}
		*ctsInfo = append(*ctsInfo, info)
	}
	// debz2(debug(*rules))
	return allIds, nil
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
