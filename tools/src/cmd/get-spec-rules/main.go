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

// This tool parses the WGSL HTML specification and outputs WGSL rules.
//
// To run from root of tint repo:
//   go get golang.org/x/net/html # Only required once
// Then run
//   ./tools/get-spec-rules --output=<path-to-output-file>
// Or run
//   cd tools/src &&  go run cmd/get-spec-rules/main.go --output=<path-to-output-file>
package main

import (
	"encoding/json"
	"flag"
	"fmt"
	"io/ioutil"
	"math"
	"net/http"
	"net/url"
	"os"
	"regexp"
	"strconv"
	"strings"

	"golang.org/x/net/html"
)

const (
	toolName    = "get-spec-rules"
	specPath    = "https://gpuweb.github.io/gpuweb/wgsl/"
	rfc2119Path = "https://www.rfc-editor.org/rfc/rfc2119.html"
)

var (
	set         = make(map[*html.Node]bool)
	setFileName = make(map[string]bool)
	setBuiltin  = make(map[string]int)
)

// Holds all the information about a wgsl rule
type rule struct {
	Number      int    // The index of this obj in an array of 'rules'
	Url         string // The section's URL of this rule
	Description string // The rule's description
	TestName    string // The suggested test name to use when writing cts
	Keyword     string // The keyword eg. MUST, ALGORITHM, ...
	// indicating why the rule is added
}

func main() {
	flag.Usage = func() {
		out := flag.CommandLine.Output()
		fmt.Fprintf(out, "%v parses %v and outputs WGSL rules\n", toolName, specPath)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "Usage:\n")
		fmt.Fprintf(out, "  %s [flags]\n", toolName)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "Optional flags:\n")
		flag.PrintDefaults()
	}

	err := run()
	switch err {
	case nil:
		return
	default:
		fmt.Fprintf(os.Stderr, "%v\n", err)
	}

	os.Exit(1)
}

func run() error {
	// Parse flags
	keyword := flag.String("keyword", "",
		"if present it will be used as the keyword to search WGSL spec for rules\n"+
			"if omitted then keywords indicated in RFC 2119 requirement are used,\n"+
			"in addition to nodes contiaing an a nowrap or algorithm eg. <tr algorithm=...>\n")
	output := flag.String("output", "",
		"if omitted then the rules are written to stdout"+
			"\nif peresent rules will be written to the file path provided,"+
			"\nif peresent and file name ends with .json the output format will be json")
	flag.Parse()

	// Parse spec
	spec_node, err := parseHtml(specPath)
	if err != nil {
		return err
	}

	keywords := []string{}
	if *keyword != "" {
		keywords = append(keywords, *keyword)
	} else {
		// get keywords from rfc2119Path
		if err := readRFC(&keywords); err != nil {
			return err
		}
		if ff, err := json.Marshal(keywords); err != nil {
			return err
		} else {
			fmt.Println(string(ff))
		}
	}

	// rules slice
	rules := []rule{}
	number := 0
	// gather rules
	if err := gatherRules(spec_node, &rules, &number, keywords); err != nil {
		return err
	}

	// Output rules
	if *output != "" && strings.HasSuffix(*output, ".json") {
		j, _ := json.Marshal(rules)
		if err = ioutil.WriteFile(*output, []byte(j), 0644); err != nil {
			return err
		}
	} else {
		s := ""
		for _, r := range rules {
			if strings.Contains(r.Url, "builtin-functions") {
				s += "Rule number: " + strconv.Itoa(r.Number) + "\n"
				s += "URL: " + r.Url + "\n"
				s += "Description: " + r.Description + "\n"
				s += "Keyword: " + r.Keyword + "\n"
				s += "testName: " + r.TestName + "\n\n"
			}
		}
		if *output != "" {
			if err = ioutil.WriteFile(*output, []byte(s), 0644); err != nil {
				return err
			}
		} else {
			fmt.Println(s)
		}
	}

	return nil
}

// parseHtml reads a parses the html body of input html path  'htmlPath'
// and returns its root node
func parseHtml(htmlPath string) (*html.Node, error) {
	urlPath, err := url.Parse(htmlPath)
	if err != nil {
		return nil, err
	}

	content, err := http.Get(urlPath.String())
	if err != nil {
		return nil, err
	}

	node, err := html.Parse(content.Body)
	if err != nil {
		return nil, err
	}

	return node, nil
}

// readRFC read the conformance requirements descriptive assertions of RFC 2119
// terminology and returns the keywords.
func readRFC(keyWords *[]string) error {
	rfc, err := parseHtml(rfc2119Path)
	if err != nil {
		return err
	}

	gatherKeywords(rfc, keyWords)
	return nil
}

// gatherKeywords scans the HTML node and it's children for "The key words"
// then it adds all the substrings between double quotes to keyword slice.
func gatherKeywords(node *html.Node, keyWords *[]string) error {
	if strings.Contains(node.Data, "The key words ") {
		sb := strings.Builder{}
		printNodeText(node, &sb)
		sb_clean := cleanUpString(sb.String())
		*keyWords = getQuotedStrings(sb_clean)
		return nil
	}
	for child := node.FirstChild; child != nil; child = child.NextSibling {
		err := gatherKeywords(child, keyWords)
		if err != nil {
			return err
		}
	}
	return nil
}

// getQuotedStrings return a list of substrings of input s that were between quotes
func getQuotedStrings(s string) []string {
	// regex for double quotes with scapeable chars
	reDoubleQuotes := regexp.MustCompile(`"(?:[^"\\]|\\.)*"`)
	ms := reDoubleQuotes.FindAllStringSubmatch(s, -1)
	ss := make([]string, len(ms))
	for i, m := range ms {
		str := m[0]
		str = strings.ReplaceAll(str, "\"", "")
		str = strings.ReplaceAll(str, "\\", "")
		ss[i] = str + " "
	}
	return ss
}

// containsKeyword returns true and 'kw', if input string 'data' contains 'kw'
// 'kw' is in 'keyWords' string list
// otherwise it return false and empty string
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

// gatherRules populates the rule slice by scaning HTML node and its children
func gatherRules(node *html.Node, rules *[]rule, num *int, keywords []string) error {
	if len(keywords) == 1 {
		if err := gatherKeywordRules(node, rules, num, keywords); err != nil {
			return err
		}
	} else {
		if err := gatherKeywordRules(node, rules, num, keywords); err != nil {
			return err
		}
		if err := gatherAlgorithmRules(node, rules, num); err != nil {
			return err
		}
		if err := gatherNowrapRules(node, rules, num); err != nil {
			return err
		}
	}

	for child := node.FirstChild; child != nil; child = child.NextSibling {
		if err := gatherRules(child, rules, num, keywords); err != nil {
			return err
		}
	}
	return nil
}

// gatherKeyworkRules scans the HTML node data, adds a new rules if it contains one
// of the keywords
func gatherKeywordRules(node *html.Node, rules *[]rule, num *int, keywords []string) error {
	exist := set[node]
	if !exist {
		if node.Type == html.TextNode {
			isRule, keyword := containsKeyword(node.Data, keywords)
			if isRule {
				if !strings.HasPrefix(node.Data, "/*") &&
					// Do not add Issues
					!strings.Contains(node.Data, "Issue: ") &&
					// Do not add this one, add the whole spec as rule description
					// TODO(sarah): this is a hack come up with a better solution
					!strings.Contains(node.Data, " to an invalid reference may either: ") {

					// Since the node data is a usually a partial sentence, build the
					// description from the node's data and all it's siblings to
					// get a full context of the rule
					sb := strings.Builder{}
					if node.Parent != nil {
						for n := node.Parent.FirstChild; n != nil; n = n.NextSibling {
							printNodeText(n, &sb)
						}
						set[node.Parent] = true
					} else {
						printNodeText(node, &sb)
					}

					id := sectionID(node)
					url := specPath + "#" + id
					desc := cleanUpString(sb.String())
					*num += 1
					t, err := testName(id, desc, "")
					if err != nil {
						return err
					}

					r := rule{
						Number:      *num,
						Url:         url,
						Description: desc,
						TestName:    t,
						Keyword:     keyword,
					}
					*rules = append(*rules, r)
				}
			}
		}
	}

	return nil
}

// gatherAlgorithmRules scans the HTML node for blocks that
// contain an algorithm, populating the rule slice.
// ie. <tr algorithm=...> and <p algorithm=...>
func gatherAlgorithmRules(node *html.Node, rules *[]rule, num *int) error {
	exist := set[node]
	if !exist {
		if hasClass(node, "algorithm") {
			*num += 1
			sb := strings.Builder{}
			printNodeText(node, &sb)
			id := sectionID(node)
			title := cleanUpStartEnd(getRule(node))
			desc := title + ":\n" + cleanUpStartEnd(sb.String())

			testName, builtinFuncName, err := builtinTestName(id, title, desc)
			if err != nil {
				return err
			}

			r := rule{
				Number:      *num,
				Url:         specPath + "#" + id,
				Description: desc,
				TestName:    testName,
				Keyword:     "ALGORITHM",
			}

			if strings.Contains(id, "builtin-functions") {
				prevRuleIndex, builtinExist := setBuiltin[builtinFuncName]
				// pack.* and unpack.* are not overloaded functions although their tiltles match
				// eg. unpacking 2x16float matches packing 2x16float
				isPackOrUnpack := strings.Contains(title, "pack")
				// avoid merging length() and arrayLength()
				isLength := strings.Contains(title, "length")
				if builtinExist && !isPackOrUnpack && !isLength {
					overloadedFuncList := []string{"select", "frexp", "modf", "abs", "modf", "clamp", "min", "max"}
					matched, _ := containsKeyword(title, overloadedFuncList)
					if !matched {
						return fmt.Errorf("unexpected new overloaded function: %v", title)
					} else {
						// merge rule with pre-existing one
						(*rules)[prevRuleIndex].Description += ("\n\nOverload" +
							"\nURL:" + r.Url + "\nDescription: " + r.Description)
					}
				} else {
					// add a new rule
					*rules = append(*rules, r)
					// add this rule to the map
					setBuiltin[builtinFuncName] = len(*rules) - 1
				}
			} else {
				// add a new rule
				*rules = append(*rules, r)
			}
		}
	}

	return nil
}

// builtinTestName
func builtinTestName(id string, title string, desc string) (string, string, error) {
	builtinFuncName := title
	tName := ""
	if strings.Contains(id, "builtin-functions") {
		overloadedFuncList := []string{"select", "frexp", "modf", "abs", "modf", "clamp", "min", "max", "length"}
		matched, _ := containsKeyword(title, overloadedFuncList)
		index := strings.LastIndex(title, " ")
		if matched && index > -1 {
			builtinFuncName = title[index+1:]
			t, err := testName(id, desc[index+1:], builtinFuncName)
			if err != nil {
				return "", "", err
			}
			tName = t
		} else {
			t, err := testName(id, desc, title)
			if err != nil {
				return "", "", err
			}
			tName = t
		}
	} else {
		t, err := testName(id, desc, "")
		if err != nil {
			return "", "", err
		}
		tName = t
	}

	return tName, builtinFuncName, nil
}

// gatherAlgorithmRules scans the HTML node for blocks that
// contain an algorithm, populating the rule slice.
// ie. <tr algorithm=...> and <p algorithm=...>
func gatherNowrapRules(node *html.Node, rules *[]rule, num *int) error {
	exist := set[node]
	if !exist {
		if hasClass(node, "nowrap") {
			*num += 1

			sb := strings.Builder{}
			printNodeText(node, &sb)
			desc := cleanUpStartEnd(sb.String())
			id := sectionID(node)
			url := specPath + "#" + id
			t, err := testName(id, desc, "")
			if err != nil {
				return err
			}

			r := rule{
				Number:      *num,
				Url:         url,
				Description: desc,
				TestName:    t,
				Keyword:     "Nowrap",
			}
			*rules = append(*rules, r)
		}
	}

	return nil
}

// hasClass returns true iff node is has the given "class" attribute.
func hasClass(node *html.Node, class string) bool {
	for _, attr := range node.Attr {
		if attr.Key == "class" {
			classes := strings.Split(attr.Val, " ")
			for _, c := range classes {
				if c == class {
					return true
				}
			}
		}
	}
	return false
}

// sectionID returns the id of the section this node belongs to
func sectionID(node *html.Node) string {
	id := ""
	n_id := node
	// Find an id starting from the node
	// if the node and it's siblings didn't have one check they're parent
	for p := node; id == "" && p != nil; p = p.Parent {
		id, n_id = ruleID(p)
	}
	// if the node containing and id is an example node keep seaching form it
	for n_id != nil && strings.Contains(id, "example-") {
		id = ""
		for p := n_id; (id == "") && (p != nil); p = p.Parent {
			id, n_id = ruleID(p)
		}
	}
	return id
}

// ruleID returns the "id" of the nearset previous sibling,
// or an empty string if none of the previous siblings had an id
func ruleID(node *html.Node) (string, *html.Node) {
	for sp := node.PrevSibling; sp != nil; sp = sp.PrevSibling {
		id := nodeID(sp)
		if id != "" {
			return id, sp
		}
	}
	return "", nil
}

// cleanUpString creates a string by removeing  all extra spaces, newlines and tabs
// form input string 'in' and returns it
func cleanUpString(in string) string {
	// regex for more than one space, newlines or a tabs
	re := regexp.MustCompile(`\s+|\t|\n`)
	out := re.ReplaceAllString(in, " ")
	// regex for starts with spaces
	reBeginWithSpace := regexp.MustCompile(`^\s`)
	return reBeginWithSpace.ReplaceAllString(out, "")
}

// cleanUpString creates a string by removeing  all extra spaces, newlines and tabs
// form input string 'in' and returns it
func cleanUpStartEnd(in string) string {
	// regex for more than one space, newlines or a tabs
	// re := regexp.MustCompile(`\n+`)
	// out := re.ReplaceAllString(in, "\n")

	// // regex for starts with spaces
	// re3 := regexp.MustCompile(`^[^a-zA-Z0-9]+`)
	// tmp := re3.ReplaceAllString(in, "")
	// re3 = regexp.MustCompile(`[^a-zA-Z0-9]+$`)
	// tmp = re3.ReplaceAllString(tmp, "")
	re := regexp.MustCompile(`^\s+|\s+$|^\t+|\t+$|^\n+|\n+$`)
	tmp := re.ReplaceAllString(in, "")
	return tmp
}

func testName(id string, desc string, title string) (string, error) {
	// regex for every thing other than letters and numbers
	index := 0
	tmp := ""
	re3 := regexp.MustCompile(`[^a-zA-Z0-9]`)
	tmp = re3.ReplaceAllString(desc, "-")
	re4 := regexp.MustCompile(`\-+`)
	tmp = re4.ReplaceAllString(tmp, "-")
	// regex for starting with - or a number
	re5 := regexp.MustCompile(`^\-+|^[0-9]+`)
	tmp = re5.ReplaceAllString(tmp, "")

	if title == "" {
		index = int(math.Min(float64(len(tmp)-1), 15))
	} else {
		index = len(title)
		if index > len(desc)-1 {
			return "", fmt.Errorf("unexpected error, description length is less than it's title")
		}
	}

	fileName := ""
	for fileName = tmp[0:index]; index < len(tmp) && setFileName[fileName]; index++ {
		if index >= len(tmp) {
			fileName = "error!-unable-to-generate-unique-file-name"
			return fileName, fmt.Errorf("unable to generate unique test name")
		}
		fileName = tmp[0:index]
	}

	setFileName[fileName] = true
	fmt.Println(index)
	fmt.Println(tmp)
	fmt.Println("id is: " + id)
	fmt.Println("desc is: " + desc)
	fmt.Println("title is: " + title)
	fmt.Println("filename is: " + "autoGenName-" + id + "-" + fileName)

	return "autoGenName-" + id + "-" + fileName, nil
}

// getRule returns the value "data-algorithm" of node attributs,
// or an empty string if there is no "data-algorithm" attribute.
func getRule(node *html.Node) string {
	for _, attr := range node.Attr {
		if attr.Key == "data-algorithm" {
			return attr.Val
		}
	}
	return ""
}

// printNodeText traverses node and its children, writing the Data of all
// TextNodes to sb.
func printNodeText(node *html.Node, sb *strings.Builder) {
	// Add the node to the set of rules to avoid repetition in rules
	set[node] = true
	if node.Type == html.TextNode {
		sb.WriteString(node.Data)
		// add the node to the set of rules to avoid repeats
	}

	for child := node.FirstChild; child != nil; child = child.NextSibling {
		printNodeText(child, sb)
	}
}

// nodeID returns the given "id" attribute of node, or an empty string if there
// is no "id" attribute.
func nodeID(node *html.Node) string {
	for _, attr := range node.Attr {
		if attr.Key == "id" {
			return attr.Val
		}
	}
	return ""
}
