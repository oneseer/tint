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

// This tool parses WGSL specification and outputs WGSL rules.
//
// To run from root of tint repo:
//   go get golang.org/x/net/html # Only required once
// Then run
//   ./tools/get-test-plan --spec=<path-to-spec-file-or-url> --output=<path-to-output-file>
// Or run
//   cd tools/src &&  go run cmd/get-spec-rules/main.go --output=<path-to-output-file>
//
// To see help
//   ./tools/get-test-plan --help

package main

import (
	"crypto/sha1"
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
	toolName = "get-test-plan"
	specPath = "https://www.w3.org/TR/2021/WD-WGSL-20210826/"
)

var (
	errInvalidArg      = errors.New("invalid arguments")
	finalSpecURL       = ""
	markedNodesSet     = make(map[*html.Node]bool)
	testNamesSet       = make(map[string]bool)
	visitedBuiltinsSet = make(map[string]int)
	sha1sSet           = make(map[string]bool)
	keywords           = []string{
		"MUST ", "MUST NOT ", "REQUIRED ", "SHALL ",
		"SHALL NOT ", "SHOULD ", "SHOULD NOT ",
		"RECOMMENDED ", "MAY ", "OPTIONAL ",
	}
	globalSection     = ""
	globalPrevSection = ""
	globalCounter     = 0
)

// Holds all the information about a wgsl rule
type rule struct {
	Number      int    // The index of this obj in an array of 'rules'
	Section     int    // The section this rule belongs to
	SubSection  string // The section this rule belongs to
	URL         string // The section's URL of this rule
	Description string // The rule's description
	TestName    string // The suggested test name to use when writing CTS
	Keyword     string // The keyword eg. MUST, ALGORITHM, ..., ie. Indicating why the rule is added
	Desc        []string
	Sha         string
}

func main() {
	flag.Usage = func() {
		out := flag.CommandLine.Output()
		fmt.Fprintf(out, "%v parses WGSL spec and outputs a test plan\n", toolName)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "Usage:\n")
		fmt.Fprintf(out, "  %s [spec] [flags]\n", toolName)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "spec is an optional local file path or URL to the WGSL specification.\n")
		fmt.Fprintf(out, "If spec is omitted then the specification is fetched from %v\n", specPath)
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
			"\nthe file must exist and the existing content will be lost,"+
			"\nif file extension is .txt the output format will be a human readable text"+
			"\nif file extension is .tsv the output format will be a tab separated file"+
			"\nif file extension is .json the output format will be json"+
			"\nif file extension is .ts.spec the output format will be Google Test")

	flag.Parse()

	args := flag.Args()

	// Parse spec
	spec, err := parseSpec(args)
	if err != nil {
		return err
	}

	// Set keywords
	if *keyword != "" {
		keywords = keywords[:0]
		keywords = []string{*keyword}
	}

	rules := []rule{}
	number := 0
	if err := getRules(spec, &rules, &number); err != nil {
		return err
	}

	// Output
	txt, tsv := concatRules(rules)
	if *output == "" {
		fmt.Println(txt)
	} else {
		if strings.HasSuffix(*output, ".json") {
			j, _ := json.Marshal(rules)
			return writeFile(*output, string(j))
		} else if strings.HasSuffix(*output, ".txt") {
			return writeFile(*output, txt)
		} else if strings.HasSuffix(*output, ".tsv") {
			return writeFile(*output, tsv)
		} else if strings.Contains(*output, "cts") {
			// TODO(sarahM: read start and end from a flag)
			// skip introductory sections
			start := 3
			// skip section 17
			end := 16
			return getUnimplementedTestPlan(rules, *output, start, end)
		} else {
			return fmt.Errorf("unsupported output file extension: %v", *output)
		}
	}
	return nil
}

// getIntSection if sections matches "x(.y)*" it returns (int(x), nil)
// otherwise it returns (-1, error)
func getIntSection(section string) (int, error) {
	if section == "" {
		return -1, fmt.Errorf("cannot determine section")
	}

	index := strings.Index(section, ".")
	if index == -1 {
		return strconv.Atoi(section)
	} else if index == 0 {
		return -1, fmt.Errorf("cannot determine section")
	}
	return strconv.Atoi(section[0:index])
}

// getIntSection
// if in matches "x" it returns (0, nil)
// if in matches "x.y(.z)*" it returns (int(y), nil)
// otherwise it returns (-1, error)
func getIntSubSection(in string) (int, error) {
	x, err := getIntSection(in)
	if err != nil {
		return -1, fmt.Errorf("connot determine subsection")
	}

	lenX := len(strconv.Itoa(x))
	if len(in) == lenX {
		return 0, nil
	} else if len(in) > lenX+1 {
		y, err := getIntSection(in[lenX+1:])
		if err != nil {
			return -1, err
		}
		return y, err
	}

	return -1, fmt.Errorf("connot determine subsection")
}

// concatRules concatnate rule slice to and makes two string output
// txt is a human readable string
// tsv is a tab saparated string
func concatRules(rules []rule) (string, string) {
	txtLines := []string{}
	tsvLines := []string{"ID\tSpec SubSection\tSpec URL\tDescription\tProposed Test Name\tkey word"}
	for _, r := range rules {
		txtLines = append(txtLines, strings.Join([]string{
			"sha1: " + r.Sha,
			"ID: " + strconv.Itoa(r.Number),
			"Section: " + strconv.Itoa(r.Section),
			"SubSection: " + r.SubSection,
			"URL: " + r.URL,
			"Description: " + r.Description,
			"Keyword: " + r.Keyword,
			"testName: " + r.TestName,
			"---------------------------------------------------"}, "\n"))

		tsvLines = append(tsvLines, strings.Join([]string{
			strconv.Itoa(r.Number),
			r.SubSection,
			r.URL,
			strings.Trim(r.Description, "\n\t "),
			r.Keyword,
			r.TestName}, "\t"))
	}
	txt := strings.Join(txtLines, "\n")
	tsv := strings.Join(tsvLines, "\n")
	return txt, tsv
}

// writeFile writes content to path
// the existing content will be overwritten
func writeFile(path, content string) error {
	if err := os.MkdirAll(filepath.Dir(path), 0777); err != nil {
		return fmt.Errorf("failed to create directory for '%v': %w", path, err)
	}
	if err := ioutil.WriteFile(path, []byte(content), 0666); err != nil {
		return fmt.Errorf("failed to write file '%v': %w", path, err)
	}
	return nil
}

// getBetween returns all the substrings of 'in' that are between 'begins[i]' and 'end'
// in other words for input of ".*[begin][middle][end].*"
// output will be []"cleanUpString([begin][middle][end])"
// example:
// in: `T is f32 or vecN<f32>
//    clamp(e1: T ,e2: T ,e3: T) -> T
//    Returns min(max(e1,e2),e3). Component-wise when T is a vector.
//    (GLSLstd450NClamp)`
// begins: []string{"\n", ""}
// end: "("
// middles: "clamp(", "Returns min(max(", "(", "clamp(", "Returns min(max(", "("
func getBetween(in string, begins []string, end string) []string {
	middles := []string{}
	for _, right := range begins {
		re := regexp.MustCompile(regexp.QuoteMeta(right) +
			`.*` +
			regexp.QuoteMeta(end) + `|$^`)

		for _, m := range re.FindAllString(in, -1) {
			middles = append(middles, cleanUpString(m))
		}
	}
	return middles
}

// parseSpec reads the spec from a local file, or the URL to WGSL spec
func parseSpec(args []string) (*html.Node, error) {
	// Check for explicit WGSL spec path
	specURL, _ := url.Parse(specPath)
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
			return nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = response.Body
	case "file":
		path, err := filepath.Abs(specURL.Path)
		if err != nil {
			return nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}

		file, err := os.Open(path)
		if err != nil {
			return nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = file
	default:
		return nil, fmt.Errorf("unsupported URL scheme: %v", specURL.Scheme)
	}
	defer specContent.Close()

	// Open the spec from HTTP(S) or from a local file
	switch specURL.Scheme {
	case "http", "https":
		response, err := http.Get(specURL.String())
		if err != nil {
			return nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = response.Body

	case "file":
		path, err := filepath.Abs(specURL.Path)
		if err != nil {
			return nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		file, err := os.Open(path)
		if err != nil {
			return nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = file

	default:
		return nil, fmt.Errorf("unsupported URL scheme: %v", specURL.Scheme)
	}
	defer specContent.Close()
	finalSpecURL = specURL.String()

	// Parse spec
	spec, err := html.Parse(specContent)
	if err != nil {
		return spec, err
	}
	return spec, nil
}

// containsKeyword returns (true, 'kw'), if input string 'data' contains an
// element of the string list, otherwise it returns (false, "")
// search is not case sensitive
func containsKeyword(data string, list []string) (bool, string, int) {
	for _, kw := range list {
		if strings.Contains(
			strings.ToLower(data),
			strings.ToLower(kw),
		) {
			return true, kw, strings.Index(data, kw)
		}
	}
	return false, "", -1
}

// getRules populates the rule slice by scanning HTML node and its children
func getRules(node *html.Node, rules *[]rule, num *int) error {
	section, subSection, err := getSectionInfo(node)
	// skip rule and move on to it children
	if err == nil {
		// Do not generate rules for introdoctory sections
		if section > 2 {
			if err := getAlgorithmRule(node, rules, num, section, subSection); err != nil {
				return err
			}
			if err := getNowrapRule(node, rules, num, section, subSection); err != nil {
				return err
			}
			if err := getKeywordRule(node, rules, num, section, subSection); err != nil {
				return err
			}
		}
	}

	for child := node.FirstChild; child != nil; child = child.NextSibling {
		if err := getRules(child, rules, num); err != nil {
			return err
		}
	}
	return nil
}

// gatherKeyworkRules scans the HTML node data, adds a new rules if it contains one
// of the keywords
func getKeywordRule(node *html.Node, rules *[]rule, num *int, section int, subSection string) error {
	if node.Type != html.TextNode {
		return nil
	}
	if marked := markedNodesSet[node]; marked {
		return nil
	}

	hasKeyword, keyword, _ := containsKeyword(node.Data, keywords)
	if !hasKeyword {
		return nil
	}

	// TODO(sarah): this is a hack come up with a better solution
	if strings.HasPrefix(node.Data, "/*") ||
		strings.Contains(node.Data, "reference must load and store from the same") ||
		strings.Contains(node.Data, " to an invalid reference may either: ") ||
		// Do not add Issues
		strings.Contains(node.Data, "Issue: ") ||
		strings.Contains(node.Data, "WebGPU issue") ||
		strings.Contains(node.Data, "/issues/") {
		return nil
	}

	id := getID(node)
	url := finalSpecURL + "#" + id
	desc := cleanUpString(getNodeData(node))
	*num++

	title := ""
	if index := strings.Index(desc, "."); index > -1 {
		title = desc[0:index]
	}
	t, _, err := testName(id, desc, title, subSection)
	if err != nil {
		return err
	}

	sha, err := getSha1(desc, subSection)
	if err != nil {
		return err
	}

	r := rule{
		Sha:         sha,
		Number:      *num,
		Section:     section,
		SubSection:  subSection,
		URL:         url,
		Description: desc,
		TestName:    t,
		Keyword:     keyword,
	}
	*rules = append(*rules, r)

	return nil
}

// getNodeData
// Since the node data is a usually a partial sentence, build the
// description from the node's data and all it's siblings to
// get a full context of the rule
func getNodeData(node *html.Node) string {
	sb := strings.Builder{}
	if node.Parent != nil {
		for n := node.Parent.FirstChild; n != nil; n = n.NextSibling {
			printNodeText(n, &sb)
		}
	} else {
		printNodeText(node, &sb)
	}
	return sb.String()
}

// gatherAlgorithmRules scans the HTML node for blocks that
// contain an 'algorithm' class, populating the rule slice.
// ie. <tr algorithm=...> and <p algorithm=...>
func getAlgorithmRule(node *html.Node, rules *[]rule, num *int, section int, subSection string) error {
	if !hasClass(node, "algorithm") {
		return nil
	}
	if marked := markedNodesSet[node]; marked {
		return nil
	}
	markedNodesSet[node] = true

	*num++
	sb := strings.Builder{}
	printNodeText(node, &sb)
	title := cleanUpStartEnd(dataAlgorithmAttrValue(node))
	desc := title + ":\n" + cleanUpStartEnd(sb.String())
	id := getID(node)
	testName, builtinName, err := testName(id, desc, title, subSection)
	if err != nil {
		return err
	}

	sha, err := getSha1(desc, "")
	if err != nil {
		return err
	}

	r := rule{
		Sha:         sha,
		Number:      *num,
		Section:     section,
		SubSection:  subSection,
		URL:         finalSpecURL + "#" + id,
		Description: desc,
		TestName:    testName,
		Keyword:     "ALGORITHM",
	}
	if strings.Contains(id, "builtin-functions") {
		prevRuleIndex, builtinExist := visitedBuiltinsSet[builtinName]
		if builtinExist {
			(*rules)[prevRuleIndex].Description += ("\nNext overload:" +
				"\nURL:" + r.URL + "\nDescription: " + r.Description)
			r.Desc = append(r.Desc, desc)
			return nil
		} else {
			visitedBuiltinsSet[builtinName] = len(*rules)

		}
	}

	*rules = append(*rules, r)
	return nil
}

// gatherNowrapRules scans the HTML node for blocks that contain a
// 'nowrap' class , populating the rule slice.
// ie. <td class="nowrap">
// TODO(sarahm) fix spec to avoid the need for this
func getNowrapRule(node *html.Node, rules *[]rule, num *int, section int, subSection string) error {
	if !hasClass(node, "nowrap") {
		return nil
	}
	if seen := markedNodesSet[node]; seen {
		return nil
	}
	*num++
	desc := cleanUpStartEnd(getNodeData(node))
	id := getID(node)

	url := finalSpecURL + "#" + id
	t, _, err := testName(id, desc, "", subSection)
	if err != nil {
		return err
	}

	sha, err := getSha1(desc, subSection)
	if err != nil {
		return err
	}

	r := rule{
		Sha:         sha,
		Number:      *num,
		SubSection:  subSection,
		Section:     section,
		URL:         url,
		Description: desc,
		TestName:    t,
		Keyword:     "Nowrap",
	}
	*rules = append(*rules, r)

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

// getSection return the section this node belongs to
func getSectionInfo(node *html.Node) (int, string, error) {
	sub := nodeDataLevelAttr(node)
	for p := node; sub == "" && p != nil; p = p.Parent {
		sub = getSiblingSectionInfo(p)
	}
	// when there is and ISSUE in HTML section cannot be set
	// use the previously set section
	if sub == "" && globalSection == "" {
		// for the section Abstract no section can be found
		// return -1 to skip this node
		return -1, "", fmt.Errorf("cannot get section info")
	}
	if sub == "" {
		sub = globalSection
	}
	globalSection = sub
	section, err := getIntSection(sub)
	return section, sub, err
}

// getSection return the section of this node's sibling
// iterates over all siblings and return the first one it can determine
func getSiblingSectionInfo(node *html.Node) string {
	for sp := node.PrevSibling; sp != nil; sp = sp.PrevSibling {
		section := nodeDataLevelAttr(sp)
		if section != "" {
			return section
		}
	}
	return ""
}

// GetSiblingSectionInfo determines if the node's id refers to an example
func isExampleNode(node *html.Node) string {
	for sp := node.PrevSibling; sp != nil; sp = sp.PrevSibling {
		id := nodeID(sp)
		if id != "" && !strings.Contains(id, "example-") {
			return id
		}
	}
	return ""
}

// getID returns the id and data-level of the section this node belongs to
func getID(node *html.Node) string {
	id := nodeID(node)
	for p := node; id == "" && p != nil; p = p.Parent {
		id = isExampleNode(p)
	}
	return id
}

var (
	reCleanUpString = regexp.MustCompile(`\s+|\t|\n`)
)

// cleanUpString creates a string by removing  all extra spaces, newlines and tabs
// form input string 'in' and returns it
func cleanUpString(in string) string {
	// regex for more than one space, newlines or a tabs
	out := reCleanUpString.ReplaceAllString(in, " ")
	// regex for starts with spaces
	reBeginOrEndWithSpace := regexp.MustCompile(`^\s|\s$`)
	return reBeginOrEndWithSpace.ReplaceAllString(out, "")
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
	name         = "^[a-zA-Z0-9_]+$"
	reName       = regexp.MustCompile(`^[a-zA-Z0-9_]+$`)
	reUnderScore = regexp.MustCompile(`[-]+|\s+`)
	reDoNotBegin = regexp.MustCompile(`^[0-9_]+|[_]+$`)
)

func debug(s string) {
	fmt.Println(s)
}

// testName proposes a test name for the CTS implementation of this rule
func testName(id string, desc string, title string, section string) (string, string, error) {
	debug(id)
	debug(desc)
	debug(title)
	debug(section)

	// regex for every thing other than letters and numbers
	if len(desc) == 0 {
		return "", "", fmt.Errorf("unable to generate a test name for empty descritpion")
	}
	fileName := ""

	title = reName.ReplaceAllString(title, "_")
	id = reName.ReplaceAllString(id, "_")

	// avoid underscore repeats
	title = reUnderScore.ReplaceAllString(title, "_")
	id = reUnderScore.ReplaceAllString(id, "_")

	// test name must not start with underscore or a number
	// nor end with and underscore
	title = reDoNotBegin.ReplaceAllString(title, "")
	id = reDoNotBegin.ReplaceAllString(id, "")

	builtinName := ""
	if strings.Contains(id, "builtin_functions") {
		n := getBetween(desc, []string{"\n", "\t", " ", ""}, "(")
		if len(n) > 0 {
			builtinName = n[0][:len(n[0])-1]
			debug("builtinName")
			debug(builtinName)
			match, _ := regexp.MatchString(name, builtinName)
			if match {
				fileName = builtinName
				// no need to check, it's an overload
				testNamesSet[fileName] = true
				debug("here0")
				return fileName, builtinName, nil
			}
		}
	}

	if title != "" {
		fileName = id + "," + title
		if !testNamesSet[fileName] && len(fileName) < 32 {
			testNamesSet[fileName] = true
			debug("here1")
			return fileName, "", nil
		}
	}

	if section != "" {
		section = reName.ReplaceAllString(section, "_")
		if section == globalPrevSection {
			globalCounter++
		} else {
			globalCounter = 0
			globalPrevSection = section
		}
		fileName = id + "," + "section_" + section + "_rule_" + strconv.Itoa(globalCounter)
		debug("here3")
		debug(fileName)
		return fileName, "", nil

	}
	fileName = "error-unable-to-generate-unique-file-name"
	debug("here4")
	return fileName, "", fmt.Errorf("unable to generate unique test name\n" + desc)
}

// dataAlgorithmAttrValue returns the value "data-algorithm" of node attributes,
// or an empty string if there is no "data-algorithm" attribute.
func dataAlgorithmAttrValue(node *html.Node) string {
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
	markedNodesSet[node] = true
	if node.Type == html.TextNode {
		sb.WriteString(node.Data)
		// add the node to the set of rules to avoid repeats
	}

	for child := node.FirstChild; child != nil; child = child.NextSibling {
		printNodeText(child, sb)
	}
}

// nodeDataLevelAttr returns the given "id" attribute of node, or an empty string if there
// is no "id" attribute.
func nodeDataLevelAttr(node *html.Node) string {
	for _, attr := range node.Attr {
		if attr.Key == "data-level" {
			return attr.Val
		}
	}
	return ""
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

// getSha1 returns the first 8 byte of sha1(a+b)
func getSha1(a string, b string) (string, error) {
	fmt.Println(a)
	fmt.Println(b)
	sum := sha1.Sum([]byte(a + b))
	sha := fmt.Sprintf("%x", sum[0:8])
	if sha1sSet[sha] {
		return "", fmt.Errorf("sha1 is not unique")
	}
	sha1sSet[sha] = true
	return sha, nil
}

// getUnimplementedPlan generate the typescript code of a test plan for rules in sections[start, end]
// then it writes the generated test plans in the given 'path'
func getUnimplementedTestPlan(rules []rule, path string, start int, end int) error {
	validationPath := filepath.Join(path, "validation")
	if err := validationTestPlan(rules, validationPath, start, end); err != nil {
		return err
	}

	executionPath := filepath.Join(path, "execution", "builtin")
	if err := executionTestPlan(rules, executionPath, 16); err != nil {
		return err
	}

	return nil
}

// validationTestPlan generate the typescript code of a test plan for rules in sections[start, end]
func validationTestPlan(rules []rule, path string, start int, end int) error {
	content := [][]string{}
	filePath := []string{}
	for section := 0; section <= end; section++ {
		sectionStr := strconv.Itoa(section)
		if len(sectionStr) == 1 {
			sectionStr = "0" + sectionStr
		}
		filePath = append(filePath, filepath.Join(path, "section"+sectionStr+".spec.ts"))
		sb := strings.Builder{}
		testDescription := "`WGSL Section " + sectionStr + " Test Plan`"
		sb.WriteString(fmt.Sprintf(validationTestHeader, testDescription))
		content = append(content, []string{sb.String()})
	}

	for _, r := range rules {
		section, err := getIntSection(r.SubSection)
		if err != nil {
			return err
		}
		if section < start || section >= end {
			continue
		}
		content[section] = append(content[section], testPlan(r))
	}

	for i := start; i <= end; i++ {
		if len(content[i]) > 1 {
			if err := writeFile(filePath[i], strings.Join(content[i], "\n")); err != nil {
				return err
			}
		}
	}
	return nil

}

// executionTestPlan generate the typescript code of a test plan for rules in the given section
// the rules in section X.Y.* will be written to path/sectionX_Y.spec.ts
// TODO(SarahM) This generatest execution test for builtin function  tests. Add other executions tests.
func executionTestPlan(rules []rule, path string, section int) error {
	content := [][]string{}
	filePath := []string{}
	start := -1
	end := -1
	for _, r := range rules {
		if r.Section != section {
			continue
		}

		y, err := getIntSubSection(r.SubSection)
		if err != nil {
			return err
		}

		// update once
		if start == -1 {
			start = y
		}
		// update always
		end = y
	}
	if start == -1 || end == -1 {
		return fmt.Errorf("cannot determine start/end subsections")
	}

	for y := start; y <= end; y++ {
		xStr := strconv.Itoa(section)
		y0Str := strconv.Itoa(y)
		yStr := strconv.Itoa(y)
		for len(yStr) < len(strconv.Itoa(end)) {
			yStr = "0" + yStr
		}

		fileName := "section" + xStr + "_" + yStr + ".spec.ts"
		filePath = append(filePath, filepath.Join(path, fileName))

		sb := strings.Builder{}
		testDescription := "`WGSL section " + xStr + "." + y0Str + " execution test`"
		sb.WriteString(fmt.Sprintf(executionTestHeader, testDescription))
		content = append(content, []string{sb.String()})
	}

	for _, r := range rules {
		if r.Section != section || !isBuiltinFunctionRule(r) {
			continue
		}

		index, err := getIntSubSection(r.SubSection)
		if err != nil {
			return err
		}
		if index > -1 && index < len(content) {
			content[index] = append(content[index], testPlan(r))
		} else {
			return fmt.Errorf("cannot append to content, index out of range")
		}
	}

	for i := start; i <= end; i++ {
		// Write the file if there is a test in there
		if len(content[i]) > 1 {
			if err := writeFile(filePath[i], strings.Join(content[i], "\n")); err != nil {
				return err
			}
		}
	}
	return nil
}

func isBuiltinFunctionRule(r rule) bool {
	//_, builtinName, _ := testName(r.URL, r.Description, "", r.SubSection)
	if strings.Contains(r.URL, "builtin-functions") { //&& builtinName != "" {
		return true
	}
	return false
}

var (
	reLink     = regexp.MustCompile(`§.`)
	reExtraCut = regexp.MustCompile(`[\n\s\t]{2,}`)
)

func testPlan(r rule) string {
	sb := strings.Builder{}
	desc := r.Description
	desc = reLink.ReplaceAllString(desc, "section ")
	desc = reExtraCut.ReplaceAllString(desc, " ")
	desc = strings.ReplaceAll(desc, ". ", ".\n")
	if sha, err := getSha1(desc, ""); err != nil {
		debug("nnnn")
		return ""
	} else {
		r.Sha = sha
	}

	sb.WriteString(fmt.Sprintf(unImplementedTestTemplate, r.TestName, r.Sha, "`\n"+desc+"\n`"))
	return sb.String()
}

func testPlan0(r rule) string {
	sb := strings.Builder{}
	desc := "Link: " + r.URL + "\nDescription: " + r.Description
	desc = reLink.ReplaceAllString(desc, "section ")
	desc = reExtraCut.ReplaceAllString(desc, " ")
	desc = strings.ReplaceAll(desc, ". ", ".\n")

	subSection := "Subsection: " + r.SubSection + "\n"
	sb.WriteString(fmt.Sprintf(unImplementedTestTemplate, r.TestName, r.Sha, "`\n"+subSection+desc+"\n`"))
	return sb.String()
}

const (
	validationTestHeader = `export const description = %v;

import { makeTestGroup } from '../../../common/framework/test_group.js';

import { ShaderValidationTest } from './shader_validation_test.js';

export const g = makeTestGroup(ShaderValidationTest);
`
	executionTestHeader = `export const description = %v;

import { makeTestGroup } from '../../../../common/framework/test_group.js';

import { GPUTest } from '../../../gpu_test.js'

export const g = makeTestGroup(GPUTest);
`
	unImplementedTestTemplate = `g.test('%v')
  .uniqueId(0x%v)
  .desc(
    %v
  )
  .params(u => u.combine('placeHolder1', ['placeHolder2', 'placeHolder3']))
  .unimplemented();
`
)
