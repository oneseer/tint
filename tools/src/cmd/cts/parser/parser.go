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

package parser

import (
	"fmt"
	"regexp"
	"strconv"
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/cts/util"
	"golang.org/x/net/html"
)

var (
	defaultKeywords = []string{
		"MUST ", "MUST NOT ", "REQUIRED ", "SHALL ",
		"SHALL NOT ", "SHOULD ", "SHOULD NOT ",
		"RECOMMENDED ", "MAY ", "OPTIONAL ",
	}
)

// parser holds the information extracted by parsing a spec
type Parser struct {
	Rules         []util.Rule            // a slice to store the rules extracted from the spec
	spec          util.Spec              // information of a specification, used for creating SpecURL of the rules
	keywords      []string               // the keywords used to identify a rule
	testNamesSet  map[string]bool        // a set of used test names, used for preveting repetition
	usedUniqueIds map[util.UniqueId]bool // a set of created uniqueIds, used for preveting repetition
	visitedNodes  map[*util.Node]bool    // a set of pointers to visited nodes to prevent using a node more once in creating rule description
	ignoreMap     map[util.UniqueId]bool // a set of uniqueIds that their corresponding rules will not be added to this parser's Rules
}

// Parser traverses 'node' and extracts the Rules
func Parse(node *html.Node, spec util.Spec, ignoreMap map[util.UniqueId]bool, experimentalKeywords string) (*Parser, error) {
	if node == nil {
		return nil, fmt.Errorf("node is nil")
	}

	var p *Parser = new(Parser)

	// set keywords
	if experimentalKeywords != "" {
		p.keywords = []string{experimentalKeywords}
	} else {

		p.keywords = defaultKeywords
	}

	p.spec = spec
	p.testNamesSet = make(map[string]bool)
	p.usedUniqueIds = make(map[util.UniqueId]bool)
	p.visitedNodes = make(map[*util.Node]bool)
	p.ignoreMap = ignoreMap
	err := p.getRules((*util.Node)(node))
	return p, err
}

// getRules populates the rule slice by scanning HTML node and its children
func (p *Parser) getRules(n *util.Node) error {
	if marked := p.visitedNodes[n]; marked {
		return nil
	}
	if p.visitedNodes[n] {
		return nil
	}
	// mark this node as seen
	p.visitedNodes[n] = true
	if valid, _ := n.HasSection(); valid {
		// extract rules from the node
		if err := p.getAlgorithmRule(n); err != nil {
			return err
		}
		if err := p.getNowrapRule(n); err != nil {
			return err
		}
		if err := p.getKeywordRule(n); err != nil {
			return err
		}
	}

	for child := n.FirstChild; child != nil; child = child.NextSibling {
		if err := p.getRules((*util.Node)(child)); err != nil {
			return err
		}
	}
	return nil
}

// getUniqueId sets uniqueId to sha1(description + section's name)
// if the uniqueId is in the ingore map
// if uniqueId is in ingore list it returns do not proceed, and set the error to nil
func (p *Parser) getUniqueId(desc, sectionName string) (proceed bool, uid util.UniqueId, err error) {
	err = uid.UniqueId(desc, sectionName, p.usedUniqueIds)
	// if uniqueId is in ingore list do not proceed, by returning nil and moving on to the next node
	if p.ignoreMap[uid] {
		//do not proceed, by returning nil and moving on to the next node
		return false, uid, nil
	}
	// if an error occurred while creating the uniqueId
	if err != nil {
		// do not proceed and return the error
		return false, uid, err
	}
	return true, uid, nil
}

// gatherKeyworkRules scans the HTML node data, adds a new rules if it contains one
// of the keywords
func (p *Parser) getKeywordRule(node *util.Node) error {
	if node.Type != html.TextNode {
		return nil
	}
	hasKeyword, keyword := containsKeyword(node.Data, p.keywords)
	if !hasKeyword {
		return nil
	}
	var section util.Section
	if err := section.Get(node); err != nil {
		return err
	}

	desc, visited := p.getDesc(node, true)
	proceed, uniqueId, err := p.getUniqueId(desc, section.NodeId)
	if !proceed {
		return err
	}
	p.mark(&visited)

	t, isBuiltin, err := testName(desc, section, p.testNamesSet)
	if err != nil {
		return err
	}

	var url util.URL
	if p.spec.Type == util.SpecTYPE(util.HTTP) {
		url = p.spec.URL.Clone(section.Name)
	}

	r := util.Rule{
		UniqueId:    uniqueId,
		Number:      len(p.Rules) + 1,
		Section:     section,
		SpecURL:     url,
		Description: desc,
		TestName:    t,
		Keyword:     keyword,
		IsBuiltin:   isBuiltin,
	}
	p.Rules = append(p.Rules, r)
	return nil
}

// getAlgorithmRules scans the HTML node for blocks that
// contain an 'algorithm' class, populating the rule slice.
// ie. <tr algorithm=...> and <p algorithm=...>
func (p *Parser) getAlgorithmRule(n *util.Node) error {
	if !n.HasClass("algorithm") {
		return nil
	}
	var section util.Section
	if err := section.Get(n); err != nil {
		return err
	}

	title := cleanUpStartEnd(n.GetAttr("data-algorithm"))
	d, visited := p.getDesc(n, false)
	desc := title + ":\n" + d

	proceed, uniqueId, err := p.getUniqueId(desc, section.NodeId)
	if !proceed {
		return err
	}
	p.mark(&visited)

	var url util.URL
	if p.spec.Type == util.SpecTYPE(util.HTTP) {
		url = p.spec.URL.Clone(section.Name)
	}

	testName, isBuiltin, err := testName(desc, section, p.testNamesSet)
	if err != nil {
		return err
	}

	r := util.Rule{
		UniqueId:    uniqueId,
		Number:      len(p.Rules) + 1,
		Section:     section,
		SpecURL:     url,
		Description: desc,
		TestName:    testName,
		Keyword:     "ALGORITHM",
		IsBuiltin:   isBuiltin,
	}
	p.Rules = append(p.Rules, r)
	return nil
}

// mark adds the nodes in list to the visited nodes map
func (p *Parser) mark(list *[]*util.Node) {
	for _, v := range *list {
		p.visitedNodes[v] = true
	}
}

// getNowrapRules scans the HTML node for blocks that contain a
// 'nowrap' class , populating the rule slice.
// ie. <td class="nowrap">
func (p *Parser) getNowrapRule(n *util.Node) error {
	if !n.HasClass("nowrap") {
		return nil
	}

	desc, visited := p.getDesc(n, true)

	var section util.Section
	if err := section.Get(n); err != nil {
		return err
	}

	proceed, uniqueId, err := p.getUniqueId(desc, section.NodeId)
	if !proceed {
		return err
	}
	p.mark(&visited)
	t, isBuiltin, err := testName(desc, section, p.testNamesSet)
	if err != nil {
		return err
	}
	var url util.URL
	if p.spec.Type == util.SpecTYPE(util.HTTP) {
		url = p.spec.URL.Clone(section.Name)
	}

	r := util.Rule{
		UniqueId:    uniqueId,
		Number:      len(p.Rules) + 1,
		Section:     section,
		SpecURL:     url,
		Description: desc,
		TestName:    t,
		Keyword:     "Nowrap",
		IsBuiltin:   isBuiltin,
	}
	p.Rules = append(p.Rules, r)

	return nil
}

var (
	reCleanUpString       = regexp.MustCompile(`\n(\n|\s|\t)+|(\s|\t)+\n`)
	reSpacePlusTwo        = regexp.MustCompile(`\t|\s{2,}`)
	reBeginOrEndWithSpace = regexp.MustCompile(`^\s|\s$`)
	reIrregularWhiteSpace = regexp.MustCompile(`§.`)
)

// cleanUpString creates a string by removing  all extra spaces, newlines and tabs
// form input string 'in' and returns it
// This is done so that the uniqueID does not change because of a change in white spaces
//
// example in:
// ` float abs:
// T is f32 or vecN<f32>
// 		abs(e: T ) -> 	T
// 	  Returns the absolute value of e (e.g. e  with a positive sign bit). Component-wise when T is a vector.
//   (GLSLstd450Fabs)`
//
// example out:
// `float abs:
// T is f32 or vecN<f32> abs(e: T ) -> T Returns the absolute value of e (e.g. e with a positive sign bit). Component-wise when T is a vector. (GLSLstd450Fabs)`
func cleanUpString(in string) string {
	out := reCleanUpString.ReplaceAllString(in, " ")
	out = reSpacePlusTwo.ReplaceAllString(out, " ")
	//`§.` is not a valid character for a cts description
	// ie. this is invalid: g.test().desc(`§.`)
	out = reIrregularWhiteSpace.ReplaceAllString(out, "section ")
	out = reBeginOrEndWithSpace.ReplaceAllString(out, "")
	return out
}

var (
	reCleanUpStartEnd = regexp.MustCompile(`^\s+|\s+$|^\t+|\t+$|^\n+|\n+$`)
)

// cleanUpStartEnd creates a string by removing all extra spaces,
// newlines and tabs form the start and end of the input string.
// Example:
//	input: "\s\t\nHello\s\n\t\Bye\s\s\s\t\n\n\n"
//  output: "Hello\s\n\tBye"
//  input2: "\nbye\n\n"
//  output2: "\nbye"
func cleanUpStartEnd(in string) string {
	out := reCleanUpStartEnd.ReplaceAllString(in, "")
	return out
}

var (
	name          = "^[a-zA-Z0-9_]+$"
	reName        = regexp.MustCompile(`[^a-zA-Z0-9_]`)
	reUnderScore  = regexp.MustCompile(`[_]+`)
	reNotBeginEnd = regexp.MustCompile(`^[0-9_]+|[_]$`)
	counter       = 0
	prevSection   = 0
)

// testName creates a test name given a rule id (ie. section name), description and section
// returns for a builtin rule:
// 		testName:${section name} + "," + ${builtin name}
// 		builtinName: ${builtin name}
//		err: nil
// returns for a other rules:
//		testName: ${section name} + "_rule_ + " + ${string(counter)}
//		builtinName: ""
//		err: nil
// if it cannot create a unique name it returns "", "", err.
func testName(desc string, section util.Section, testNamesSet map[string]bool) (testName string, isBuiltin bool, err error) {
	if desc == "" || len(section.IntList) == 0 || section.Name == "" {
		return "", false, fmt.Errorf("cannot generate test name for: section: '%v', description: %v", section.Name, desc)
	}

	if err != nil {
		return "", false, err
	}

	builtinName := ""
	index := strings.Index(desc, ":")
	if strings.Contains(section.Name, "builtin_functions") && index > -1 {
		builtinName = reName.ReplaceAllString(desc[:index], "_")
		builtinName = reNotBeginEnd.ReplaceAllString(builtinName, "")
		builtinName = reUnderScore.ReplaceAllString(builtinName, "_")
		match, _ := regexp.MatchString(name, builtinName)
		if match {
			testName = section.Name + "," + builtinName
			// in case there is more than one builtin functions
			// with the same name in one section:
			// "section.Name,builtin", "section.Name,builtin2", "section.Name,builtin3", ...
			for i := 2; testNamesSet[testName]; i++ {
				testName = section.Name + "," + builtinName + strconv.Itoa(i)
			}
			testNamesSet[testName] = true
			return testName, true, nil
		}
	}

	// reset counter at the begining of each section
	curSection := section.Root
	if curSection == prevSection {
		counter++
	} else {
		counter = 0
		prevSection = curSection
	}
	testName = section.Name + ",rule" + strconv.Itoa(counter)
	if testNamesSet[testName] {
		testName = "error-unable-to-generate-unique-file-name"
		return testName, false, fmt.Errorf("unable to generate unique test name\n" + desc)
	}
	testNamesSet[testName] = true
	return testName, false, nil
}

// containsKeyword returns (true, 'kw'), if input string 'data' contains an
// element of the string list, otherwise it returns (false, "")
// search is not case sensitive
func containsKeyword(data string, list []string) (bool, string) {
	for _, kw := range list {
		if strings.Contains(
			strings.ToLower(data),
			strings.ToLower(kw),
		) {
			return true, kw
		}
	}
	return false, ""
}

// getDesc returns the description the list of nodes it visited while reading the description
func (p *Parser) getDesc(n *util.Node, recursive bool) (desc string, visitedNodes []*util.Node) {
	visitedNodes = []*util.Node{}
	if recursive {
		desc = cleanUpString(n.GetData(&visitedNodes))

	} else {
		sb := strings.Builder{}
		n.GetText(&sb, &visitedNodes)
		desc = cleanUpString(sb.String())
	}
	return desc, visitedNodes
}
