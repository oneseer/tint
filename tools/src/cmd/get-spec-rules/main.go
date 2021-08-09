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

// check-spec-examples tests that WGSL specification examples compile as
// expected.
//
// The tool parses the WGSL HTML specification from the web or from a local file
// and then runs the WGSL compiler for all examples annotated with the 'wgsl'
// and 'global-scope' or 'function-scope' HTML class types.
//
// To run:
//   go get golang.org/x/net/html # Only required once
//   ./tools/get-spec-rules --output=<path-to-output-file>
package main

import (
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"io"
	"io/ioutil"
	"net/http"
	"net/url"
	"os"
	"path/filepath"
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
	errInvalidArg = errors.New("Invalid arguments")
	set           = make(map[*html.Node]bool)
)

func main() {
	flag.Usage = func() {
		out := flag.CommandLine.Output()
		fmt.Fprintf(out, "%v outputs WGSL rules\n", toolName)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "Usage:\n")
		fmt.Fprintf(out, "  %s [spec] [output]\n", toolName)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "spec is an optional local file path or URL to the WGSL specification.\n")
		fmt.Fprintf(out, "If spec is omitted then the specification is fetched from %v\n\n", specPath)
		fmt.Fprintf(out, "optional flag:\n")
		flag.PrintDefaults()
	}

	err := run()
	switch err {
	case nil:
		return
	case errInvalidArg:
		fmt.Fprintf(os.Stderr, "Error: %v\n\n", err)
		flag.Usage()
	default:
		fmt.Fprintf(os.Stderr, "%v\n", err)
	}
	os.Exit(1)
}

func run() error {
	// Parse flags
	output := flag.String("output", "", "if omitted then the rules are written to stdout")
	args := flag.Args()

	// Check for explicit WGSL spec path
	flag.Parse()

	specURL, err := url.Parse(specPath)

	if err != nil {
		return err
	}

	switch len(args) {
	case 0:
	case 1:
		var err error
		specURL, err = url.Parse(args[0])
		if err != nil {
			return err
		}
	default:
		if len(args) > 1 {
			return errInvalidArg
		}
	}

	// The specURL might just be a local file path, in which case automatically
	// add the 'file' URL scheme
	if specURL.Scheme == "" {
		specURL.Scheme = "file"
	}

	// Open the spec from HTTP(S) or from a local file
	var specContent io.ReadCloser
	switch specURL.Scheme {
	case "http", "https":
		response, err := http.Get(specURL.String())
		if err != nil {
			return fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = response.Body
	case "file":
		specURL.Path, err = filepath.Abs(specURL.Path)
		if err != nil {
			return fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}

		file, err := os.Open(specURL.Path)
		if err != nil {
			return fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = file
	default:
		return fmt.Errorf("Unsupported URL scheme: %v", specURL.Scheme)
	}
	defer specContent.Close()

	// Get keywords
	keyWords := []string{}
	if err := readRFC(&keyWords); err != nil {
		return err
	}
	ff, _ := json.Marshal(keyWords)
	fmt.Println(string(ff))

	// Create the HTML parser
	doc, err := html.Parse(specContent)

	if err != nil {
		return err
	}

	// Parse all the WGSL rules
	rules := []rule{}
	var number = 0
	if err := gatherRules(doc, &rules, &number, keyWords); err != nil {
		return err
	}

	if len(rules) == 0 {
		return fmt.Errorf("no rules found")
	}

	s := ""
	jrules := []jrule{}
	for _, a := range rules {
		if a.number > 1 {
			a.url = specPath + "#" + a.name
			s += "Rule " + strconv.Itoa(a.number) + "\n"
			s += "URL: " + a.url + "\n"
			s += "Description:" + a.description + "\n"
			s += "Keyword: " + a.keyword + "\n"

			r := jrule{
				URL:         a.url,
				Number:      strconv.Itoa(a.number),
				Description: a.description,
			}

			jrules = append(jrules, r)

		}
	}

	// for _, r := range jrules {
	// 	rrr, _ := json.Marshal(r)
	// 	fmt.Println(string(rrr))
	// }

	if *output != "" {
		err = ioutil.WriteFile(*output, []byte(s), 0644)
		if err != nil {
			return err
		}
	}

	// res, _ := json.Marshal(s)
	// fmt.Println(res)

	fmt.Println(s)
	return nil
}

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

func readRFC(keyWords *[]string) error {
	rfc, err := parseHtml(rfc2119Path)
	if err != nil {
		return err
	}

	gatherKeyWords(rfc, keyWords)
	return nil
}

func gatherKeyWords(node *html.Node, keyWords *[]string) error {
	if strings.Contains(node.Data, "The key words ") {
		sb := strings.Builder{}
		printNodeText(node, &sb)
		// regex for newline and tab
		var reNewlineAndTab = regexp.MustCompile(`\t|\n`)

		// regex for double quotes with scapeable chars
		var reSpace = regexp.MustCompile(`\s+|\t|\n`)
		str := reNewlineAndTab.ReplaceAllString(sb.String(), " ")
		str = reSpace.ReplaceAllString(str, " ")

		*keyWords = getQuotedStrings1(str)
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

// var re1 = regexp.MustCompile(`"(.*)"`) // Note the matching group (submatch).
var re2 = regexp.MustCompile(`"(?:[^"\\]|\\.)*"`)

func getQuotedStrings1(s string) []string {
	ms := re2.FindAllStringSubmatch(s, -1)
	ss := make([]string, len(ms))
	for i, m := range ms {
		str := m[0]
		str = strings.ReplaceAll(str, "\"", "")
		str = strings.ReplaceAll(str, "\\", "")
		ss[i] = str + " "
	}
	return ss
}

// Holds all the string data containing a hot word ie. 'must', ...
type jrule struct {
	Number      string
	URL         string
	Description string // The sentence containing the hot word and its siblings
}

// Holds all the string data containing a hot word ie. 'must', ...
type rule struct {
	url         string
	name        string // The name (typically hash generated by bikeshed)
	number      int    // The WGSL rule number
	description string // The sentence containing the hot word and its siblings
	keyword     string // The hot word eg. must, may, should
}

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

func containsKeyword2(data string, keyWords []string) (bool, string) {
	keyWords2 := [...]string{"MUST ", "MUST NOT ", "REQUIRED ", "SHALL ", "SHALL NOT ", "SHOULD ", "SHOULD NOT "}

	for _, kw := range keyWords2 {
		if strings.Contains(
			strings.ToLower(data),
			strings.ToLower(kw),
		) && kw != "MAY" && kw != "RECOMMENDED" && kw != "OPTIONAL" {
			return true, kw
		}
	}
	return false, ""
}

// gatherRules scans the HTML node and its children for blocks that contain
// an algorithm, populating the rule slice.
func gatherRules(node *html.Node, rules *[]rule, num *int, keyWords []string) error {

	if node.Type == html.TextNode {
		isRule, keyword := containsKeyword(node.Data, keyWords)
		if isRule {
			// if strings.Contains(node.Data, "must") || strings.Contains(node.Data, "Must") ||
			// 	strings.Contains(node.Data, "should") || strings.Contains(node.Data, "Should") ||
			// 	strings.Contains(node.Data, "shall") || strings.Contains(node.Data, "Shall") ||
			// 	strings.Contains(node.Data, "may") || strings.Contains(node.Data, "May") ||
			// 	// strings.Contains(node.Data, "require ") || strings.Contains(node.Data, "requires ") ||
			// 	strings.Contains(node.Data, "require ") || strings.Contains(node.Data, "requires ") {
			// // fmt.Println(node)

			// regex for double quotes with scapeable chars
			var reSpace = regexp.MustCompile(`\s+|\t|\n`)
			str := reSpace.ReplaceAllString(node.Data, " ")

			if !strings.HasPrefix(str, "/*") &&
				!strings.HasPrefix(str, " Issue: ") &&
				!strings.HasPrefix(str, " to an invalid reference may either: ") {
				exist := set[node]
				if !exist {
					// strings.Contains(node.Data, "shall") ||
					// strings.Contains(node.Data, "should") {

					id := ""
					for p := node; (id == "") && (p != nil); p = p.Parent {
						id = ruleID(p)
					}

					sb := strings.Builder{}
					if node.Parent != nil {
						for n := node.Parent.FirstChild; n != nil; n = n.NextSibling {
							set[n] = true
							printNodeText(n, &sb)
						}
					} else {
						printNodeText(node, &sb)
					}
					// regex for newline and tab
					// var reNewlineAndTab = regexp.MustCompile(`\t|\n`)
					// str = reNewlineAndTab.ReplaceAllString(sb.String(), " ")
					// printNodeText(node, &sb)

					*num += 1
					r := rule{
						name:        id,
						number:      *num,
						description: sb.String(),
						keyword:     keyword,
					}
					*rules = append(*rules, r)
					set[node] = true
					if r.number == 78 {
						fmt.Println(node)
					}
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
// TODO(sarahmashay): this temporary, add <id> to algorithm nodes in spec
func ruleID(node *html.Node) string {
	for sp := node.PrevSibling; sp != nil; sp = sp.PrevSibling {
		id := nodeID(sp)
		if id != "" {
			return id
		}
	}
	return ""
}

// printNodeText traverses node and its children, writing the Data of all
// TextNodes to sb.
func printNodeText(node *html.Node, sb *strings.Builder) {
	if node.Type == html.TextNode {
		sb.WriteString(node.Data)
		set[node] = true
	}

	for child := node.FirstChild; child != nil; child = child.NextSibling {
		printNodeText(child, sb)
	}
}

// hasClass returns true iff node is has the given "class" attribute.
// func hasDefinition(node *html.Node) bool {
// 	// if strings.Contains(node.Data, "must ") ||
// 	// if strings.Contains(node.Data, "require") && !strings.Contains(node.Data, "requirement") {

// 	// if strings.Contains(node.Data, "may") {
// 	if strings.Contains(node.Data, "must") {
// 		// strings.Contains(node.Data, "shall") ||
// 		// strings.Contains(node.Data, "should") {

// 		// if (strings.Contains(node.Data, "must be")) ||
// 		// 	(strings.Contains(node.Data, "must never")) ||
// 		// 	(strings.Contains(node.Data, "must match")) || // interplate runtime
// 		// 	(strings.Contains(node.Data, "must only")) ||
// 		// 	(strings.Contains(node.Data, "must have")) ||
// 		// 	(strings.Contains(node.Data, "must agree")) ||
// 		// 	(strings.Contains(node.Data, "must return")) ||
// 		// 	(strings.Contains(node.Data, "must supply")) ||
// 		// 	(strings.Contains(node.Data, "must appear")) ||
// 		// 	(strings.Contains(node.Data, "must obey")) ||
// 		// 	(strings.Contains(node.Data, "must specify")) || //runtime API
// 		// 	(strings.Contains(node.Data, "must evaluate")) ||
// 		// 	(strings.Contains(node.Data, "must not")) {

// 		id := ""
// 		for p := node; (id == "") && (p != nil); p = p.Parent {
// 			id = ruleID(p)
// 			// for s := p.PrevSibling; (id == "") && (s != nil); s = s.PrevSibling {
// 			// 	id = ruleID(p)
// 			// }
// 		}

// 		sb := strings.Builder{}
// 		//ruleURL := specURL.String() + "#" + id
// 		if id != "" {
// 			//fmt.Println(ruleURL)
// 			for n := node.Parent.FirstChild; n != nil; n = n.NextSibling {
// 				printNodeText(n, &sb)
// 			}
// 			//fmt.Println(sb.String())
// 		}
// 	}

// 	return true
// }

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
