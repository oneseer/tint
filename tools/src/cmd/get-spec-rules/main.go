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
	"errors"
	"flag"
	"fmt"
	"io"
	"io/ioutil"
	"math"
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
	toolName        = "get-spec-rules"
	defaultSpecPath = "https://gpuweb.github.io/gpuweb/wgsl/"
)

var (
	errInvalidArg = errors.New("Invalid arguments")
	finalSpecURL  = ""
	set           = make(map[*html.Node]bool)
	setFileName   = make(map[string]bool)
	setBuiltin    = make(map[string]int)
	keywords      = []string{
		"MUST ", "MUST NOT ", "REQUIRED ", "SHALL ",
		"SHALL NOT ", "SHOULD ", "SHOULD NOT ",
		"RECOMMENDED ", "MAY ", "OPTIONAL ",
	}
)

// Holds all the information about a wgsl rule
type rule struct {
	Number      int    // The index of this obj in an array of 'rules'
	URL         string // The section's URL of this rule
	Description string // The rule's description
	TestName    string // The suggested test name to use when writing CTS
	Keyword     string // The keyword eg. MUST, ALGORITHM, ...
	// indicating why the rule is added
}

func main() {
	flag.Usage = func() {
		out := flag.CommandLine.Output()
		fmt.Fprintf(out, "%v parses %v and outputs WGSL rules\n", toolName, defaultSpecPath)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "Usage:\n")
		fmt.Fprintf(out, "  %s [spec] [flags]\n", toolName)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "spec is an optional local file path or URL to the WGSL specification.\n")
		fmt.Fprintf(out, "If spec is omitted then the specification is fetched from %v\n", defaultSpecPath)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "flags may be any combination of:\n")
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
	keyword := flag.String("keyword", "",
		"if present it will be used as the keyword to search WGSL spec for rules\n"+
			"if omitted then the keywords indicated in RFC 2119 requirement are used,\n"+
			"in addition to nodes containing a nowrap or an algorithm eg. <tr algorithm=...>\n")
	output := flag.String("output", "",
		"if omitted then the rules are written to stdout"+
			"\nif present rules will be written to the file path provided,"+
			"\nif present and file name ends with .json the output format will be json")
	flag.Parse()

	args := flag.Args()

	// Parse spec
	spec, err := parseSpec(args)
	if err != nil {
		return err
	}

	// set keyword
	if *keyword != "" {
		keywords = keywords[:0]
		keywords = []string{*keyword}
	}

	rules := []rule{}
	number := 0
	if err := gatherRules(spec, &rules, &number); err != nil {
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
			s += "Rule number: " + strconv.Itoa(r.Number) + "\n"
			s += "URL: " + r.URL + "\n"
			s += "Description: " + r.Description + "\n"
			s += "Keyword: " + r.Keyword + "\n"
			s += "testName: " + r.TestName + "\n\n"
		}
		if *output != "" {
			if err = ioutil.WriteFile(*output, []byte(s), 0644); err != nil {
				return err
			}
		} else {
			fmt.Println(keywords)
			fmt.Println(s)
		}
	}

	return nil
}

// parseSpec reads the spec from a local file, or the URL to WGSL spec
func parseSpec(args []string) (*html.Node, error) {
	// Check for explicit WGSL spec path
	specURL, _ := url.Parse(defaultSpecPath)
	switch len(args) {
	case 0:
	case 1:
		var err error
		specURL, err = url.Parse(args[0])
		if err != nil {
			return nil, err
		}
	default:
		if len(args) > 1 {
			return nil, errInvalidArg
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
			return nil, fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = response.Body
	case "file":
		path, err := filepath.Abs(specURL.Path)
		if err != nil {
			return nil, fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}

		file, err := os.Open(path)
		if err != nil {
			return nil, fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = file
	default:
		return nil, fmt.Errorf("Unsupported URL scheme: %v", specURL.Scheme)
	}
	defer specContent.Close()

	// Create the HTML parser
	spec, err := html.Parse(specContent)
	if err != nil {
		return nil, err
	}

	// Open the spec from HTTP(S) or from a local file
	switch specURL.Scheme {
	case "http", "https":
		response, err := http.Get(specURL.String())
		if err != nil {
			return nil, fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = response.Body

	case "file":
		path, err := filepath.Abs(specURL.Path)
		if err != nil {
			return nil, fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		file, err := os.Open(path)
		if err != nil {
			return nil, fmt.Errorf("Failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = file

	default:
		return nil, fmt.Errorf("Unsupported URL scheme: %v", specURL.Scheme)
	}
	defer specContent.Close()
	finalSpecURL = specURL.String()

	// Parse spec
	spec, err = html.Parse(specContent)
	if err != nil {
		return spec, err
	}
	return spec, nil
}

// containsKeyword returns (true, 'kw'), if input string 'data' contains an
// element of the string list, otherwise it return (false, "")
// comparison is case-insensitive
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

// gatherRules populates the rule slice by scanning HTML node and its children
func gatherRules(node *html.Node, rules *[]rule, num *int) error {
	if len(keywords) == 1 {
		if err := gatherKeywordRules(node, rules, num); err != nil {
			return err
		}
	} else {
		if err := gatherKeywordRules(node, rules, num); err != nil {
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
		if err := gatherRules(child, rules, num); err != nil {
			return err
		}
	}
	return nil
}

// gatherKeyworkRules scans the HTML node data, adds a new rules if it contains one
// of the keywords
func gatherKeywordRules(node *html.Node, rules *[]rule, num *int) error {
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
					url := finalSpecURL + "#" + id
					desc := cleanUpString(sb.String())
					*num++
					t, err := testName(id, desc, "")
					if err != nil {
						return err
					}

					r := rule{
						Number:      *num,
						URL:         url,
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
// contain an 'algorithm' class, populating the rule slice.
// ie. <tr algorithm=...> and <p algorithm=...>
func gatherAlgorithmRules(node *html.Node, rules *[]rule, num *int) error {
	exist := set[node]
	if !exist {
		if hasClass(node, "algorithm") {
			*num++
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
				URL:         finalSpecURL + "#" + id,
				Description: desc,
				TestName:    testName,
				Keyword:     "ALGORITHM",
			}

			if strings.Contains(id, "builtin-functions") {
				prevRuleIndex, builtinExist := setBuiltin[builtinFuncName]
				// pack.* and unpack.* are not overloaded functions although their tites match
				// eg. unpacking 2x16float matches packing 2x16float
				isPackOrUnpack := strings.Contains(title, "pack")
				// avoid merging length() and arrayLength()
				isLength := strings.Contains(title, "length")
				if builtinExist && !isPackOrUnpack && !isLength {
					overloadedFuncList := []string{
						"select", "frexp", "modf", "abs",
						"modf", "clamp", "min", "max",
					}
					matched, _ := containsKeyword(title, overloadedFuncList)
					if !matched {
						return fmt.Errorf("unexpected new overloaded function: %v", title)
					}
					// merge rule with pre-existing one
					(*rules)[prevRuleIndex].Description += ("\n\nOverload" +
						"\nURL:" + r.URL + "\nDescription: " + r.Description)
					return nil
				}
				// add a new rule
				*rules = append(*rules, r)
				// add this rule to the map
				setBuiltin[builtinFuncName] = len(*rules) - 1
				return nil
			}
			// add a new rule
			*rules = append(*rules, r)
			return nil
		}
	}

	return nil
}

// builtinTestName
func builtinTestName(id string, title string, desc string) (string, string, error) {
	builtinFuncName := title
	tName := ""
	if strings.Contains(id, "builtin-functions") {
		overloadedFuncList := []string{
			"select", "frexp", "modf", "abs",
			"modf", "clamp", "min", "max", "length",
		}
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

// gatherNowrapRules scans the HTML node for blocks that contain a
// 'nowrap' class , populating the rule slice.
// ie. <td class="nowrap">
// TODO(sarahm) fix spec to avoid the need for this
func gatherNowrapRules(node *html.Node, rules *[]rule, num *int) error {
	exist := set[node]
	if !exist {
		if hasClass(node, "nowrap") {
			*num++

			sb := strings.Builder{}
			printNodeText(node, &sb)
			desc := cleanUpStartEnd(sb.String())
			id := sectionID(node)
			url := finalSpecURL + "#" + id
			t, err := testName(id, desc, "")
			if err != nil {
				return err
			}

			r := rule{
				Number:      *num,
				URL:         url,
				Description: desc,
				TestName:    t,
				Keyword:     "Nowrap",
			}
			*rules = append(*rules, r)
		}
	}

	return nil
}

// hasClass returns true if node is has the given "class" attribute.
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
	nodeID := node
	// Find an id starting from the node
	// if the node and it's siblings didn't have one check they're parent
	for p := node; id == "" && p != nil; p = p.Parent {
		id, nodeID = ruleID(p)
	}
	// if the node containing and id is an example node keep searching form it
	for nodeID != nil && strings.Contains(id, "example-") {
		id = ""
		for p := nodeID; (id == "") && (p != nil); p = p.Parent {
			id, nodeID = ruleID(p)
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

// cleanUpString creates a string by removing  all extra spaces, newlines and tabs
// form input string 'in' and returns it
func cleanUpString(in string) string {
	// regex for more than one space, newlines or a tabs
	re := regexp.MustCompile(`\s+|\t|\n`)
	out := re.ReplaceAllString(in, " ")
	// regex for starts with spaces
	reBeginWithSpace := regexp.MustCompile(`^\s`)
	return reBeginWithSpace.ReplaceAllString(out, "")
}

// cleanUpString creates a string by removing all extra spaces,
// newlines and tabs form the start and end of the input string.
// Example:
//	input: "\s\t\nHello\s\n\t\Bye\s\s\s\t\n\n\n"
//  output: "Hello\s\n\tBye"
func cleanUpStartEnd(in string) string {
	re := regexp.MustCompile(`^\s+|\s+$|^\t+|\t+$|^\n+|\n+$`)
	out := re.ReplaceAllString(in, "")
	return out
}

// testName proposes a test name for the CTS implementation of this rule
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
	return "autoGenName-" + id + "-" + fileName, nil
}

// getRule returns the value "data-algorithm" of node attributes,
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
