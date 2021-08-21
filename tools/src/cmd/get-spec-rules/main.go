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
	// if rule is a builtin function
	builtin_name         string
	builtin_conclusion   []string
	builtin_precondition []string
	desc                 []string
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
	debug("hi")
	// Parse flags
	keyword := flag.String("keyword", "",
		"if present it will be used as the keyword to search WGSL spec for rules\n"+
			"if omitted then the keywords indicated in RFC 2119 requirement are used,\n"+
			"in addition to nodes containing a nowrap or an algorithm eg. <tr algorithm=...>\n")
	output := flag.String("output", "",
		"if omitted then the rules are written to stdout"+
			"\nif present rules will be written to the file path provided,"+
			"\nif present and file name ends with .json the output format will be json")

	ctsOutput := flag.String("cts", "<pwd>/builtin_function.spec.ts",
		"if omitted then the rules are written to <pwd>/builtin_function.spec.ts"+
			"\nif present rules will be written to the file path provided")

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

	// TODO
	// this is just to use ctsOutput
	// remove it when ctsOutput is fixed
	if *ctsOutput != "" {
		_ = writeFile(filePath, content)
	}

	for _, r := range rules {
		if strings.Contains(r.TestName, "builtin-functions") {
			valid := []string{}
			r.builtin_name, r.builtin_conclusion, r.builtin_precondition, valid =
				getBuiltinInfo(r.desc, r.Description)

			debug("builtin name: " + r.builtin_name)
			debug("conclusion:\n\t" + strings.Join(r.builtin_conclusion, ",\n\t"))
			condition := strings.Join(r.builtin_precondition, ", ") + "\n"
			debug("condition:\n\t" + condition)

			if r.builtin_name != "" && len(valid) > 0 && len(r.builtin_conclusion) > 0 && len(r.builtin_precondition) > 0 {
				debug(r.builtin_name)
				gtestCode := createGTest(
					r.builtin_name,
					r.builtin_conclusion[0],
					condition,
					valid[0])
				if gtestCode != "" {
					_ = appendFile(filePath, gtestCode)
					//	if r.builtin_name == "fma" {
					//		// write the header to file
					//		filePath2 := path + r.builtin_name + ".spec.ts"
					//		_ = writeFile(filePath2, content)
					//		_ = appendFile(filePath2, gtestCode)
					//	} else {
					//		_ = appendFile(filePath, gtestCode)
					//	}
				}
			} else {
				debug("error: cannot generate gtest")
			}
		}
	}

	return nil
}

func debug(s string) {
	if true {
		fmt.Println(s)
	}
}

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

	// TODO: after adding T as types
	// remove redundancy and add imp
	// this is a partial implementation
	// all multiple overloads have t: bool, ...
	//	if len(conclusion) == 1 ||
	//		(len(conclusion) > 1 && conclusion[0] == conclusion[1]) {
	//		valid = append(valid, getValid(desc, name))
	//		return name, conclusion, cond, valid
	//	} else {
	//		for i, _ := range conclusion {
	//			debug("multiple overloads")
	//			if len(d) > i {
	//				valid = append(valid, getValid(d[i], name))
	//			}
	//		}
	//	}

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

	// or vecN<f32>
	validOr := []byte{}
	patternOr := regexp.MustCompile(`(?m)(?P<type>^[A-Z]) is ([^a]\w+) or (?P<value>[^a]\w+[^\s]*)`)
	for _, submatches := range patternOr.FindAllStringSubmatchIndex(desc, -1) {
		validOr = patternOr.ExpandString(validOr, validTempl, desc, submatches)
	}

	validIsOr := string(validIs) + string(validOr)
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
	// const expecte1 = e1T === T
	bindExpectTempl := "const expect$arg = $arg$type === $type\n"
	// eg. expecte &&
	expectTempl := "expect$arg && "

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
	call := name + "(" + argsStr + ")"

	code := "\n" +
		"[[stage(vertex)]]\n" +
		"fn vertex_main() -> [[builtin(position)]] vec4<f32> {\n" +
		"  var v:${result} = " + call + ";\n" +
		"  return vec4<f32>();\n" +
		"}"

	expectations := string(expect) +
		"result === T && " +
		"validT.indexOf(result) > -1"

	// write to stdout
	fmt.Fprintf(os.Stdout, gtest,
		name, "\n    `\n"+conclusion+"\n`",
		combineStr, paramsStr, "`"+code+"\n`", valid,
		string(initExpect), string(bindExpect), expectations)

	// write to file
	sb := strings.Builder{}
	sb.WriteString(fmt.Sprintf(gtest, name, "\n    `\n"+conclusion+"\n`",
		combineStr, paramsStr, "`"+code+"\n`", valid,
		string(initExpect), string(bindExpect), expectations))

	return sb.String()
}

const gtest = `
g.test('%v')
  .desc(%v
  )
  .params(%v)
  .fn(t => {
    const { result, %v} = t.params;

    const code = %v;
    // validT
    %v

		// init T
		%v
		// bind expectations to T
		%v
		// final expectation
		const expectation = %v;
    t.expectCompileResult(expectation, code);
  });
`

// appends to file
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
	existing, err := ioutil.ReadFile(path)
	if err == nil && string(existing) == content {
		return nil // Not changed
	}
	if err := os.MkdirAll(filepath.Dir(path), 0777); err != nil {
		debug("failed1")
		return fmt.Errorf("failed to create directory for '%v': %w", path, err)
	}
	// content = string(existing) + content
	if err := ioutil.WriteFile(path, []byte(content), 0666); err != nil {
		debug("failed2")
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
			isRule, keyword, _ := containsKeyword(node.Data, keywords)
			if isRule {
				if !strings.HasPrefix(node.Data, "/*") &&
					// hack
					!strings.Contains(node.Data, "reference must load and store from the same") &&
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

					if *num == 96 {

						fmt.Println(node.Data)

						fmt.Println(node)
					}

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
			r.desc = append(r.desc, desc)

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
					matched, _, _ := containsKeyword(title, overloadedFuncList)
					if !matched {
						return fmt.Errorf("unexpected new overloaded function: %v", title)
					}
					// merge rule with pre-existing one
					(*rules)[prevRuleIndex].Description += ("\n\nOverload" +
						"\nURL:" + r.URL + "\nDescription: " + r.Description)
					r.desc = append(r.desc, desc)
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
	//	name := ""
	//	if strings.Contains(id, "builtin-functions") {
	//		n := getBetween(desc, []string{"\n"}, "(")
	//		if len(n) > 0 {
	//			name = n[0][:len(n[0])-1]
	//		}
	//		return id + "-" + name, name, nil
	//	} else {
	//		debug("NO")
	//	}
	return builtinTestName2(id, title, desc)
}

func builtinTestName2(id string, title string, desc string) (string, string, error) {
	builtinFuncName := title
	tName := ""
	if strings.Contains(id, "builtin-functions") {
		overloadedFuncList := []string{
			"select", "frexp", "modf", "abs",
			"modf", "clamp", "min", "max", "length",
		}
		matched, _, _ := containsKeyword(title, overloadedFuncList)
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
  'vec4<f32>',
  'vec4<i32>',
  'vec4<u32>',
  'vec4<bool>',
  'mat4x4<f32>',
  // TODO(sarahM0): 12 is a random number here. find a solution to replace it.
  'array<f32, 12>',
  'array<i32, 12>',
  'array<u32, 12>',
  'array<bool, 12>',
] as const;
`
)

//  'vec2<f32>',
//  'vec2<i32>',
//  'vec2<u32>',
//  'vec2<bool>',
//  'vec3<f32>',
//  'vec3<i32>',
//  'vec3<u32>',
//  'vec3<bool>',
//
//  'mat2x2<f32>',
//  'mat2x3<f32>',
//  'mat2x4<f32>',
//  'mat3x2<f32>',
//  'mat3x3<f32>',
//  'mat3x4<f32>',
//  'mat4x2<f32>',
//  'mat4x3<f32>',
