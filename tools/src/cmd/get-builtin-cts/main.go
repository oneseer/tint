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
	toolName = "get-spec-rules"
	specPath = "https://gpuweb.github.io/gpuweb/wgsl/"
)

var (
	errInvalidArg      = errors.New("invalid arguments")
	finalSpecURL       = ""
	markedNodesSet     = make(map[*html.Node]bool)
	testNamesSet       = make(map[string]bool)
	visitedBuiltinsSet = make(map[string]int)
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
type Rule struct {
	Number      int    // The index of this obj in an array of 'rules'
	Section     string // The section this rule belongs to
	URL         string // The section's URL of this rule
	Description string // The rule's description
	TestName    string // The suggested test name to use when writing CTS
	Keyword     string // The keyword eg. MUST, ALGORITHM, ...
	// indicating why the rule is added
	// if rule is a builtin function
	Builtin_name         string
	Builtin_conclusion   []string
	Builtin_precondition []string
	Desc                 []string
	Info                 string
}

func main() {
	flag.Usage = func() {
		out := flag.CommandLine.Output()
		fmt.Fprintf(out, "%v parses %v and outputs WGSL rules\n", toolName, specPath)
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

	rules := []Rule{}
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
			s += "Section: " + r.Section + "\n"
			s += "URL: " + r.URL + "\n"
			s += "Description: " + r.Description + "\n"
			s += "Keyword: " + r.Keyword + "\n"
			s += "testName: " + r.TestName + "\n\n"
			s += "-------------------------------------------------------\n"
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

	getBuiltin(rules)
	return nil
}

func debug(s string) {
	if true {
		fmt.Println(s)
	}
}

// appends to the path if it exists
func appendFile(path, text string) error {
	f, err := os.OpenFile(path, os.O_APPEND|os.O_WRONLY|os.O_CREATE, 0600)
	if err != nil {
		return fmt.Errorf("failed to write file '%v': %w", path, err)
	}

	defer f.Close()

	if _, err = f.WriteString(text); err != nil {
		return fmt.Errorf("failed to write file '%v': %w", path, err)
	}
	return nil
}

// writes content to path if the file has changed
func writeFile(path, content string) error {
	fout, err := os.OpenFile(path, os.O_RDWR, 0666)
	if err != nil {
		return fmt.Errorf("failed to open file '%v': %w", path, err)
	}
	defer fout.Close()

	fout.Truncate(0)
	fout.Seek(0, 0)
	if _, err := fout.Write([]byte(content)); err != nil {
		return fmt.Errorf("failed to write file '%v': %w", path, err)
	}
	return nil
}

func getBetween(in string, rights []string, left string) []string {
	matches := []string{}
	for _, right := range rights {
		re := regexp.MustCompile(regexp.QuoteMeta(right) +
			`.*` +
			regexp.QuoteMeta(left) + `|$^`)

		for _, m := range re.FindAllString(in, -1) {
			matches = append(matches, cleanUpString(m))
		}
	}
	return matches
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
// element of the string list, otherwise it return (false, "")
// comparison is case-insensitive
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

// gatherRules populates the rule slice by scanning HTML node and its children
func gatherRules(node *html.Node, rules *[]Rule, num *int) error {
	//	debug("NODE")
	//	fmt.Println(node)
	//	fmt.Println(node.Type)
	//	debug(" NodeTyp")
	//	fmt.Println(node.DataAtom)
	//	debug(" atom")
	//	fmt.Println(node.Data)
	//	debug(" Data")
	//	fmt.Println(node.Namespace)
	//	debug(" NameSpace")
	//	fmt.Println(node.Attr)

	if err := gatherAlgorithmRules(node, rules, num); err != nil {
		return err
	}
	if err := gatherNowrapRules(node, rules, num); err != nil {
		return err
	}
	if err := gatherKeywordRules(node, rules, num); err != nil {
		return err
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
func gatherKeywordRules(node *html.Node, rules *[]Rule, num *int) error {
	if node.Type != html.TextNode {
		return nil
	}

	if marked := markedNodesSet[node]; marked {
		return nil
	}
	// markedNodesSet[node] = true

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

	id := getSectionInfo(node)
	section := getSection2(node)
	url := finalSpecURL + "#" + id
	desc := cleanUpString(getNodeData(node))
	*num++

	//	sb_title := strings.Builder{}
	//	printNodeText(node, &sb_title)
	//	title := sb_title.String()
	title := ""
	if index := strings.Index(desc, "."); index > -1 {
		title = desc[0:index]
	}
	t, _, err := testName(id, desc, title, section)
	if err != nil {
		return err
	}

	r := Rule{
		Number:      *num,
		Section:     section,
		URL:         url,
		Description: desc,
		TestName:    t,
		Keyword:     keyword,
	}
	*rules = append(*rules, r)

	return nil
}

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
func gatherAlgorithmRules(node *html.Node, rules *[]Rule, num *int) error {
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
	id := getSectionInfo(node)
	section := getSection2(node)

	testName, builtinName, err := testName(id, desc, title, section)
	if err != nil {
		return err
	}

	r := Rule{
		Number:      *num,
		Section:     section,
		URL:         finalSpecURL + "#" + id,
		Description: desc,
		TestName:    testName,
		Keyword:     "ALGORITHM",
	}
	if strings.Contains(id, "builtin-functions") {
		prevRuleIndex, builtinExist := visitedBuiltinsSet[builtinName]
		if builtinExist {
			(*rules)[prevRuleIndex].Description += ("\n\nOverload" +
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
func gatherNowrapRules(node *html.Node, rules *[]Rule, num *int) error {
	if !hasClass(node, "nowrap") {
		return nil
	}
	if seen := markedNodesSet[node]; seen {
		return nil
	}
	//	markedNodesSet[node] = true
	*num++

	// sb := strings.Builder{}
	// printNodeText(node, &sb)
	desc := cleanUpStartEnd(getNodeData(node))
	id := getSectionInfo(node)
	section := getSection2(node)
	url := finalSpecURL + "#" + id
	t, _, err := testName(id, desc, "", section)
	if err != nil {
		return err
	}

	r := Rule{
		Number:      *num,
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

func getSection2(node *html.Node) string {
	section := nodeSection(node)
	for p := node; section == "" && p != nil; p = p.Parent {
		section = GetSiblingSection2(p)
	}

	// when there is and ISSUE  in HTML section cannot be set
	// use the previously set section
	if section != "" {
		globalSection = section
	} else {
		section = globalSection
	}
	return section
}

func GetSiblingSection2(node *html.Node) string {
	for sp := node.PrevSibling; sp != nil; sp = sp.PrevSibling {
		section := nodeSection(sp)
		if section != "" {
			return section
		}
	}
	return ""
}

// getSectionInfo returns the id and data-level of the section this node belongs to
func getSectionInfo(node *html.Node) string {
	id := nodeID(node)
	for p := node; id == "" && p != nil; p = p.Parent {
		id = GetSiblingSectionInfo(p)
	}
	return id
}

func GetSiblingSectionInfo(node *html.Node) string {
	for sp := node.PrevSibling; sp != nil; sp = sp.PrevSibling {
		id := nodeID(sp)
		if id != "" && !strings.Contains(id, "example-") {
			return id
		}
	}
	return ""
}

// cleanUpString creates a string by removing  all extra spaces, newlines and tabs
// form input string 'in' and returns it
func cleanUpString(in string) string {
	// regex for more than one space, newlines or a tabs
	re := regexp.MustCompile(`\s+|\t|\n`)
	out := re.ReplaceAllString(in, " ")
	// regex for starts with spaces
	reBeginOrEndWithSpace := regexp.MustCompile(`^\s|\s$`)
	return reBeginOrEndWithSpace.ReplaceAllString(out, "")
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
func testName(id string, desc string, title string, section string) (string, string, error) {
	// regex for every thing other than letters and numbers
	if len(desc) == 0 {
		return "", "", fmt.Errorf("unabale to generate a test name for empty descritpion")
	}
	fileName := ""

	re := regexp.MustCompile(`[^a-zA-Z0-9_]+`)
	title = re.ReplaceAllString(title, "_")
	id = re.ReplaceAllString(id, "_")

	// avoid underscore repeats
	re = regexp.MustCompile(`[-]+|\s+`)
	title = re.ReplaceAllString(title, "_")
	id = re.ReplaceAllString(id, "_")

	// test name must not start with underscore or a number
	// nor end with and underscore
	re = regexp.MustCompile(`^[0-9_]+|[_]+$`)
	title = re.ReplaceAllString(title, "")
	id = re.ReplaceAllString(id, "")

	builtinName := ""
	if strings.Contains(id, "builtin_functions") {
		n := getBetween(desc, []string{"\n", "\t", " ", ""}, "(")
		if len(n) > 0 {
			builtinName = n[0][:len(n[0])-1]
			fileName = "builtin_function," + builtinName
			// no need to check, it's an overload
			//			if !testNamesSet[fileName] && len(fileName) < 50 {
			testNamesSet[fileName] = true
			return fileName, builtinName, nil
			//			}
		}
	}

	if title != "" {
		fileName = id + "," + title
		if !testNamesSet[fileName] && len(fileName) < 32 {
			testNamesSet[fileName] = true
			return fileName, "", nil
		}
	}

	if section != "" {
		re := regexp.MustCompile(`[^a-zA-Z0-9_]+`)
		section = re.ReplaceAllString(section, "_")
		if section == globalPrevSection {
			globalCounter++
		} else {
			globalCounter = 0
			globalPrevSection = section
		}
		fileName = id + "," + "section_" + section + "_rule_" + strconv.Itoa(globalCounter)
		return fileName, "", nil

	}

	//  index := 0
	//	if index = strings.Index(name, "_"); index > -1 {
	//		if index > 0 {
	//		}
	//	} else {
	//		index = int(math.Min(float64(len(name)-1), 15))
	//	}
	//
	//	for index < len(name) {
	//		fileName = id + "," + name[0:index]
	//		if !testNamesSet[fileName] {
	//			testNamesSet[fileName] = true
	//			return fileName, "", nil
	//		}
	//
	//		if i := strings.Index(name[index:], "_"); i > -1 && index+i > index {
	//			index += i
	//		} else {
	//			index += 5
	//		}
	//	}

	fileName = "error-unable-to-generate-unique-file-name"
	return fileName, "", fmt.Errorf("unable to generate unique test name")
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

// nodeID returns the given "id" attribute of node, or an empty string if there
// is no "id" attribute.
func nodeSection(node *html.Node) string {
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

func getBuiltin(rules []Rule) {
	path := ""
	filePath := ""

	//	if *ctsOutput != "" {
	//		path = *ctsOutput
	//	} else {
	path = "/Users/sarahmashay/Desktop/git-clone/cts/src/webgpu/shader/validation/"
	filePath = path + "builtin_function.spec.ts"

	// TODO
	// set  path to current path
	//	}

	// write the header to file
	sb := strings.Builder{}
	sb.WriteString(fmt.Sprintf(header))
	content := sb.String()
	_ = writeFile(filePath, content)

	for _, r := range rules {
		if strings.Contains(r.TestName, "builtin_function") {
			valid := []string{}
			r.Builtin_name, r.Builtin_conclusion, r.Builtin_precondition, valid =
				getBuiltinInfo(r.Desc, r.Description)

			debug("builtin name: " + r.Builtin_name)
			debug("conclusion:\n\t" + strings.Join(r.Builtin_conclusion, ",\n\t"))
			condition := strings.Join(r.Builtin_precondition, ", ") + "\n"
			debug("condition:\n\t" + condition)

			if r.Builtin_name == "ldexp" || r.Builtin_name == "refract" || r.Builtin_name == "mix" {
				// do not generate, these are hand written
				continue
			}
			if r.Builtin_name != "" && len(valid) > 0 && len(r.Builtin_conclusion) > 0 && len(r.Builtin_precondition) > 0 {
				debug(r.Builtin_name)
				gtestCode := createGTest(
					r.Builtin_name,
					r.Builtin_conclusion[0],
					condition,
					valid[0])
				if gtestCode != "" {
					_ = appendFile(filePath, gtestCode)
				}
			} else {
				debug("error: cannot generate gtest")
			}
		}
	}

}

func testPlan(r Rule) string {
	sb := strings.Builder{}
	// write to file
	desc := r.URL + "\nDescription: " + r.Description
	re := regexp.MustCompile(`§.`)
	desc = re.ReplaceAllString(desc, "section ")
	re = regexp.MustCompile(`[\n\s\t]{2,}`)
	desc = re.ReplaceAllString(desc, " ")
	//	re = regexp.MustCompile(`[^a-zA-Z0-9_:/.#\n\s\t]+`)
	//	desc = re.ReplaceAllString(desc, "_")

	sb.WriteString(fmt.Sprintf(testPlanTemplate, r.TestName, "`\n"+desc+"\n`"))
	debug(sb.String())
	return sb.String()
}

const testPlanTemplate = `
g.test('%v')
  .desc(
    %v
  )
  .params(u => u.combine('palceHolder1', ['palceHolder2', 'placeHolder3']))
  .unimplemented();
`

func getBuiltinInfo(d []string, desc string) (string, []string, []string, []string) {
	// get name
	name := ""
	n := getBetween(desc, []string{"\n"}, "(")
	if len(n) > 0 {
		name = n[0][:len(n[0])-1]
	}
	// get conclusion
	conclusion := getBetween(desc, []string{name + "("}, "\n")
	// get condition
	x := []string{"\nT is ", "\nTR is", "\ne:\n", "\ne: "}
	condition := getBetween(desc, x, "\n")

	valid := []string{}
	// TODO
	// select(f: vecN<T>,t: vecN<T,cond: vecN<bool>>)
	// select(f:T,t:T,cond: bool): T
	c := strings.Join(conclusion, ",\n\t")
	tys := []string{"vec", "mat", "bool", "i32", "u32", "f32"}
	if x, t, _ := containsKeyword(c, tys); x {
		debug("error: call contains a type")
		debug(t)
		return name, conclusion, condition, valid
	}

	valid = append(valid, getValid(desc, name))
	return name, conclusion, condition, valid
}

func getValid(desc string, name string) string {
	if name == "" || desc == "" {
		debug("error: name is empty")
		// isNan, is... (4)
		// parts of previous rules
		return ""
	}
	//	// T is a scalar
	//	validScalar := []string{}
	//	if strings.Contains("T is a scalar") {
	//		validScalar = append(validScalar, "i32")
	//		validScalar = append(validScalar, "u32")
	//		validScalar = append(validScalar, "f32")
	//		fmt.Printf("sss: %q\n", validScalar)
	//	}

	// T is <value>
	// eg. T is i32
	// eg. T is vec<u32>
	patternT := regexp.MustCompile(`(?m)(?P<type>^T) is (?P<value>[^a]\w+)`)
	// [A-Z] is <value>
	// eg. U is i32
	// eg. I is vec<u32>
	pattern := regexp.MustCompile(`(?m)(?P<type>^[A-Z]) is (?P<value>[^a]\w+[^\s]*)`)
	p := pattern.FindAllStringSubmatch(desc, -1)
	pt := patternT.FindAllStringSubmatch(desc, -1)
	if len(p) != len(pt) {
		debug("error: type other than T")
		return ""
	}

	validTempl := `'$value', `
	validIs := []byte{}
	for _, submatches := range pattern.FindAllStringSubmatchIndex(desc, -1) {
		validIs = pattern.ExpandString(validIs, validTempl, desc, submatches)
	}

	// T is i32 , <value>, ...
	validComma1 := []byte{}
	patternComma1 := regexp.MustCompile(`(?m)(?P<type>^[A-Z]) is ([^a]\w+), (?P<value>[^a]\w+[^\s]*),`)
	for _, submatches := range patternComma1.FindAllStringSubmatchIndex(desc, -1) {
		validComma1 = patternComma1.ExpandString(validComma1, validTempl, desc, submatches)
	}
	// T is i32 [, <value>,]{2}, ...
	validComma2 := []byte{}
	patternComma2 := regexp.MustCompile(`(?m)(?P<type>^[A-Z]) is ([^a]\w+,\s){2}(?P<value>[^a]\w+[^\s]*),`)
	for _, submatches := range patternComma2.FindAllStringSubmatchIndex(desc, -1) {
		validComma2 = patternComma2.ExpandString(validComma2, validTempl, desc, submatches)
	}
	// T is i32 [, <value>,]{3}, ...
	validComma3 := []byte{}
	patternComma3 := regexp.MustCompile(`(?m)(?P<type>^[A-Z]) is ([^a]\w+,\s){3}(?P<value>[^a]\w+[^\s]*),`)
	//patternComma3 := regexp.MustCompile(`(?m)(?P<type>^[A-Z]) is ([^a]\w+), ([^a]\w+), ([^a]\w+), (?P<value>[^a]\w+[^\s]*), or`)
	for _, submatches := range patternComma3.FindAllStringSubmatchIndex(desc, -1) {
		validComma3 = patternComma3.ExpandString(validComma3, validTempl, desc, submatches)
	}

	// or vecN<f32>
	validOr := []byte{}
	patternOr := regexp.MustCompile(`(?m)(?P<type>^[A-Z]) is ([^a]\w+).* or (?P<value>[^a]\w+[^\s]*)`)
	for _, submatches := range patternOr.FindAllStringSubmatchIndex(desc, -1) {
		validOr = patternOr.ExpandString(validOr, validTempl, desc, submatches)
	}

	validIsOr := string(validIs) + string(validOr) + string(validComma1) + string(validComma2) + string(validComma3)
	if validIsOr != "" {
		validIsOr = validIsOr[:len(validIsOr)-2]
	} else {
		debug("error: no valid")
	}

	validBegin := `const validT = [`
	validEnd := "]"
	valid := validBegin + validIsOr + validEnd
	// replace vecN with vec2, vec3, vec4
	reVecN := regexp.MustCompile(`vecN<\w32>`)
	valid = reVecN.ReplaceAllStringFunc(valid, vecN)
	debug("valid: " + valid)
	return valid
}

func matMN(in string) string {
	// TODO
	result := []byte{}
	return string(result)
}

func vecN(in string) string {
	result := []byte{}
	reVecN := regexp.MustCompile(`(?m)vecN<(?P<fiu>\w32)>`)
	vecNtempl := `vec2<$fiu>', 'vec3<$fiu>', 'vec4<$fiu>`
	for _, submatches := range reVecN.FindAllStringSubmatchIndex(in, -1) {
		result = reVecN.ExpandString(result, vecNtempl, in, submatches)
	}
	return string(result)
}

func createGTest(name, conclusion, condition, valid string) string {
	// if the functionCall
	if !strings.Contains(conclusion, " -> T") {
		debug("error: doesn't return -> T")
		debug(conclusion)
		return ""
	}

	funcDefenition := strings.ReplaceAll(conclusion, " -> T", "")
	tys := []string{"vec", "mat", "bool", "i32", "u32", "f32"}
	if x, t, _ := containsKeyword(funcDefenition, tys); x {
		debug("error: builtin definition contains a type")
		debug(t)
		return ""
	}

	// create params
	//.params(u => u.combine('result', kTestTypes).combine('T', kTestTypes))
	combineStr := ""
	typesName := "kTestTypes"

	// eg. e3: T
	re := regexp.MustCompile(`(?m)(?P<arg>\w\d?):\s+(?P<type>\w)`)

	// eg. T
	typeTemplate := "$type\n"
	// ${e1T}()
	argTemplate := "$${$arg$type}(), "
	// .combine
	combineTemplate := ".combine('$arg$type', " + typesName + ")"
	// e1T
	paramsTemplate := "$arg$type, "
	// eg. const T = e1T
	initExpectTempl := "const $type = $arg$type\n"
	// const expect_e1 = e1T === T
	bindExpectTempl := "const expect_$arg = $arg$type === $type\n"
	// eg. expect_e &&
	expectTempl := "expect_$arg && "

	args := []byte{}
	types := []byte{}
	newTypes := []byte{}
	combines := []byte{}
	params := []byte{}
	initExpect := []byte{}
	bindExpect := []byte{}
	expect := []byte{}

	// For each match of the regex in the conclusion.
	for _, submatches := range re.FindAllSubmatchIndex([]byte(conclusion), -1) {
		args = re.ExpandString(args, argTemplate, conclusion, submatches)
		combines = re.ExpandString(combines, combineTemplate, conclusion, submatches)
		params = re.ExpandString(params, paramsTemplate, conclusion, submatches)
		bindExpect = re.ExpandString(bindExpect, bindExpectTempl, conclusion, submatches)
		expect = re.ExpandString(expect, expectTempl, conclusion, submatches)

		newTypes = re.ExpandString(types, typeTemplate, conclusion, submatches)
		if !strings.Contains(string(types), string(newTypes[len(types):])) {
			initExpect = re.ExpandString(initExpect, initExpectTempl, conclusion, submatches)
			types = newTypes
		}
	}

	combineStr = "u => u.combine('result', kTestTypes)" + string(combines)

	paramsStr := string(params)
	if paramsStr == "" {
		debug("error: no params were detected")
		return ""
	}
	// remove the last ', '
	paramsStr = paramsStr[:len(paramsStr)-2]

	argsStr := string(args)
	if argsStr == "" {
		debug("error: builtin function gets no arguments")
		return ""
	}
	// remove the last ', '
	argsStr = argsStr[:len(argsStr)-2]
	call := "var v:${result} = " + name + "(" + argsStr + ");"

	//	functionCall := "  var v:${result} = " + call + ";\n" +
	//	code := "\n" +
	//		"fn intrinsicCall() {\n" +
	//		"  var v:${result} = " + call + ";\n" +
	//		"  return;\n" +
	//		"}\n" +
	//		"[[stage(vertex)]]\n" +
	//		"fn vertex_main() -> [[builtin(position)]] vec4<f32> {\n" +
	//		"  intrinsicCall();\n" +
	//		"  return vec4<f32>();\n" +
	//		"}"

	expectations := string(expect) +
		"result === T && " +
		"validT.indexOf(T) > -1"

	// write to stdout
	fmt.Fprintf(os.Stdout, gtest,
		name, "\n    `\n"+conclusion+"\n`",
		combineStr, paramsStr, "`"+call+"\n`", valid,
		string(initExpect), string(bindExpect), expectations)

	// write to file
	sb := strings.Builder{}
	sb.WriteString(fmt.Sprintf(gtest, name, "\n    `\n"+conclusion+"\n`",
		combineStr, paramsStr, "`"+call+"`", valid,
		string(initExpect), string(bindExpect), expectations))

	return sb.String()
}

const intrinsicCall = `
fn intrinsicCall() {
  %v
  return;
}
`
const gtest = `

g.test('%v')
  .desc(%v
  )
  .params(%v)
  .fn(t => {
    const { result, %v} = t.params;

    const code = getCode(%v);
    %v

    %v
    %v
    const expectation = %v;
    t.expectCompileResult(expectation, code);
  });
`
const (
	description = "'builtin functions'"
	header      = `export const description = ` + description + `;

import { makeTestGroup } from '../../../common/framework/test_group.js';

import { ShaderValidationTest } from './shader_validation_test.js';

export const g = makeTestGroup(ShaderValidationTest);

const kTestTypes = [
  'f32',
  'i32',
  'u32',
  'bool',
  'vec2<f32>',
  'vec2<i32>',
  'vec2<u32>',
  'vec2<bool>',
  'vec3<f32>',
  'vec3<i32>',
  'vec3<u32>',
  'vec3<bool>',
  'mat2x2<f32>',
  'mat2x3<f32>',
  'mat2x4<f32>',
  'mat3x2<f32>',
  'mat3x3<f32>',
  'mat3x4<f32>',
  'mat4x2<f32>',
  'mat4x3<f32>',
] as const;

` + code

	code = `
function getCode(intrinsicCall: string) {
	const code =
	  'fn intrinsicCall() {\n' +
	  '  ' +
	  intrinsicCall +
	  '\n' +
	  'return;\n' +
	  '}\n' +
	  '[[stage(vertex)]]\n' +
	  'fn vertex_main() -> [[builtin(position)]] vec4<f32> {\n' +
	  '  intrinsicCall();\n' +
	  '  return vec4<f32>();\n' +
	  '}\n';
	return code;
  }
`
)
