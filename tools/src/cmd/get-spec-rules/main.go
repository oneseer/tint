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
	set = make(map[*html.Node]bool)
)

func main() {
	flag.Usage = func() {
		out := flag.CommandLine.Output()
		fmt.Fprintf(out, "%v parses %v and outputs WGSL rules\n", toolName, specPath)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "Usage:\n")
		fmt.Fprintf(out, "  %s [output]\n", toolName)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "optional flag:\n")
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
	output := flag.String("output", "",
		"if omitted then the rules are written to stdout"+
			"\nif peresent rules will be written to the file path provided,"+
			"\nif peresent and file name ends with .json the output format will be json")
	flag.Parse()

	// Parse keywords
	keyWords := []string{}
	if err := readRFC(&keyWords); err != nil {
		return err
	}
	if ff, err := json.Marshal(keyWords); err != nil {
		return err
	} else {
		fmt.Println(string(ff))
	}

	// Parse spec
	spec_node, err := parseHtml(specPath)

	if err != nil {
		return err
	}

	// Get rules
	rules := []rule{}
	var number = 0
	if err := gatherRules(spec_node, &rules, &number, keyWords); err != nil {
		return err
	}
	if len(rules) == 0 {
		return fmt.Errorf("no rules found")
	}

	// Output rules
	if *output != "" && strings.HasSuffix(*output, ".json") {
		j, _ := json.Marshal(rules)
		if err = ioutil.WriteFile(*output, []byte(j), 0644); err != nil {
			return err
		}
	} else {
		s := ""
		for _, a := range rules {
			if a.Number > 1 {
				num := a.Number - 1
				s += "Rule " + strconv.Itoa(num) + "\n"
				s += "URL: " + a.Url + "\n"
				s += "Description:" + a.Description + "\n"
				s += "Keyword: " + a.Keyword + "\n\n"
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

	gatherKeyWords(rfc, keyWords)
	return nil
}

// ["MUST ","MUST NOT ","REQUIRED ","SHALL ","SHALL NOT "
//,"SHOULD ","SHOULD NOT ","RECOMMENDED ","MAY ","OPTIONAL "]
func gatherKeyWords(node *html.Node, keyWords *[]string) error {
	if strings.Contains(node.Data, "The key words ") {
		sb := strings.Builder{}
		printNodeText(node, &sb)
		sb_clean := cleanUpString(sb.String())
		*keyWords = getQuotedStrings(sb_clean)
		return nil
	}
	for child := node.FirstChild; child != nil; child = child.NextSibling {
		err := gatherKeyWords(child, keyWords)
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

// Holds all the information about a wgsl rule
type rule struct {
	Number      int    // The WGSL rule number
	Url         string // The closest URL before this rule
	Description string // The rule's description
	Keyword     string // The keyword eg. must, may, should
}

// containsKeyword returns true and 'kw', if input string 'data' contains 'kw'
// 'kw' is in 'keyWords' string list
// otherwise it return false and empty string
func containsKeyword(data string, keyWords []string) (bool, string) {
	for _, kw := range keyWords {
		if strings.Contains(
			strings.ToLower(data),
			strings.ToLower(kw),
		) {
			return true, kw
		}
	}
	return false, ""
}

// gatherKeyworkRules scans the HTML node and its children
// for text containing a keyword, populating the rule slice.
func gatherRules(node *html.Node, rules *[]rule, num *int, keyWords []string) error {
	if node.Type == html.TextNode {
		isRule, keyword := containsKeyword(node.Data, keyWords)
		if isRule {
			var reSpace = regexp.MustCompile(`\s+|\t|\n`)
			str := reSpace.ReplaceAllString(node.Data, " ")

			if !strings.HasPrefix(str, "/*") &&
				// Do not add Issues
				!strings.Contains(str, "Issue: ") &&
				// Do not add this one, is between tables and results in a huge description
				// TODO(sarah): this is a hack come up with a better solution
				!strings.Contains(str, " to an invalid reference may either: ") {
				exist := set[node]
				if !exist {
					id := ""
					// Find an id starting from the node
					// if the node and it's siblings didn't have one check they're parent
					for p := node; (id == "") && (p != nil); p = p.Parent {
						id = ruleID(p)
					}
					// Since the node data is a usually a partial sentence, build the
					// description from the node's data and all it's siblings to
					// get a full context of the rule
					sb := strings.Builder{}
					if node.Parent != nil {
						for n := node.Parent.FirstChild; n != nil; n = n.NextSibling {
							set[n] = true
							printNodeText(n, &sb)
						}
					} else {
						printNodeText(node, &sb)
					}

					*num += 1
					r := rule{
						Number:      *num,
						Url:         specPath + "#" + id,
						Description: cleanUpString(sb.String()),
						Keyword:     keyword,
					}
					*rules = append(*rules, r)
					// Add the node to the set of rules to avoid repetition in rules
					set[node] = true
				}
			}
		}
	}

	for child := node.FirstChild; child != nil; child = child.NextSibling {
		if err := gatherRules(child, rules, num, keyWords); err != nil {
			return err
		}
	}
	return nil
}

// ruleID returns the "id" of the nearset previous sibling,
// or an empty string if none of the previous siblings had an id
func ruleID(node *html.Node) string {
	for sp := node.PrevSibling; sp != nil; sp = sp.PrevSibling {
		id := nodeID(sp)
		if id != "" {
			return id
		}
	}
	return ""
}

// cleanUpString creates a string by removeing  all extra spaces, newlines and tabs
// form input string 'in' and returns it
func cleanUpString(in string) string {
	// regex for starts with spaces, more than one space, newlines or a tabs
	re := regexp.MustCompile(`^\s|\s+|\t|\n`)
	out := re.ReplaceAllString(in, " ")
	reBeginWithSpace := regexp.MustCompile(`^\s`)
	return reBeginWithSpace.ReplaceAllString(out, "")
}

// printNodeText traverses node and its children, writing the Data of all
// TextNodes to sb.
func printNodeText(node *html.Node, sb *strings.Builder) {
	if node.Type == html.TextNode {
		sb.WriteString(node.Data)
		// add the node to the set of rules to avoid repeats
		set[node] = true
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
