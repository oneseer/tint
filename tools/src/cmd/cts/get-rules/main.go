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

package main

import (
	"encoding/hex"
	"encoding/json"
	"errors"
	"flag"
	"fmt"
	"io/ioutil"
	"os"
	"path/filepath"
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/cts/parser"
	"dawn.googlesource.com/tint/tools/src/cmd/cts/plan"
	"dawn.googlesource.com/tint/tools/src/cmd/cts/util"
)

const (
	toolName               = "get-test-plan"
	latestPublishedVersion = "https://www.w3.org/TR/WGSL/"
	specVersionUsed        = "https://www.w3.org/TR/2021/WD-WGSL-20211018"
	ignoreFile             = "/Users/sarahmashay/Desktop/git-clone/tint/tools/src/cmd/cts/get-rules/IgnoreUniqueIds"
)

var (
	errInvalidArg = errors.New("invalid arguments")
)

func main() {
	flag.Usage = func() {
		out := flag.CommandLine.Output()
		fmt.Fprintf(out, "%v parses WGSL spec and outputs a test plan\n", toolName)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "Usage:\n")
		fmt.Fprintf(out, "  %s [flags]\n", toolName)
		fmt.Fprintf(out, "this tools is developed based on: %v\n", specVersionUsed)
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
	path := flag.String("path", specVersionUsed,
		`an optional local file or a URL to the WGSL specification.
If spec is omitted then the specification is fetched from `+specVersionUsed)

	experimentalKeyword := flag.String("keyword", "",
		`if provided, it will be used as the keyword to search WGSL spec for rules
if omitted, the keywords indicated in RFC 2119 requirement are used, ie. "MUST ", "MUST NOT ", "REQUIRED ", "SHALL ",
"SHALL NOT ", "SHOULD ", "SHOULD NOT ", "RECOMMENDED ", "MAY ", "OPTIONAL ",
in addition to nodes containing a nowrap or an algorithm tag eg. <tr algorithm=...>`)

	ctsDir := flag.String("cts-dir", "",
		`if provided:
	validation cts test plan will be written to: '<cts-directory>/validation/'
	builtin functions cts test plan will be written to: '<cts-directory>/execution/builtin'`)

	output := flag.String("output", "",
		`if file extension is 'txt' the output format will be a human readable text
if file extension is 'tsv' the output format will be a tab separated file
if file extension is 'json' the output format will be json
if omitted, a human readable version of the rules is written to stdout`)
	verbose := flag.Bool("verbose", true, "print verbose")

	flag.Parse()

	// ??? path
	// *path = latestPublishedVersion

	// set spec
	var spec util.Spec
	if err := spec.Spec(*path); err != nil {
		return err
	}
	// get html.Node
	node, err := spec.Read()
	if err != nil {
		return err
	}

	// read ignore file
	ignoreMap, err := getIgnoreMap(ignoreFile)
	if err != nil {
		return err
	}

	// Parse spec
	p, err := parser.Parse(node, spec, ignoreMap, *experimentalKeyword)
	if err != nil {
		return err
	}
	rules := p.Rules
	// get test plan
	if *ctsDir != "" {
		getUnimplementedTestPlan(&p.Rules, *ctsDir)
	}

	txt, tsv := util.RulesToString(&p.Rules, *verbose)
	// if no output then write rules to stdout
	if *output == "" {
		fmt.Println(txt)
		// write concatenated rules to file
	} else if strings.HasSuffix(*output, ".json") {
		j, err := json.Marshal(rules)
		if err != nil {
			return err
		}
		return util.WriteFile(*output, string(j))
	} else if strings.HasSuffix(*output, ".txt") {
		return util.WriteFile(*output, txt)
	} else if strings.HasSuffix(*output, ".tsv") {
		return util.WriteFile(*output, tsv)
	} else {
		return fmt.Errorf("unsupported output file extension: %v", *output)
	}
	return nil

}

// getIgnoreList reads the ignore file and returns a map of ids to ignore
func getIgnoreMap(file string) (result map[util.UniqueId]bool, err error) {
	buff, err := ioutil.ReadFile(file)
	if err != nil {
		return nil, err
	}
	list := strings.Split(string(buff), "\n")
	result = make(map[util.UniqueId]bool, len(list))
	for _, id := range list {
		src := []byte(id)
		if string(src) == "" || strings.HasPrefix(string(src), "#") {
			// skip comments and empty lines
			continue
		}
		dst := make([]byte, hex.DecodedLen(len(src)))
		_, err := hex.Decode(dst, src)
		if err != nil {
			return nil, err
		}
		result[util.UniqueId(id)] = true
	}
	return result, nil
}

// getUnimplementedPlan generate the test plan
func getUnimplementedTestPlan(rules *[]util.Rule, path string) error {
	validationPath := filepath.Join(path, "validation")

	vp, err := plan.Validation(rules, validationPath)
	if err != nil {
		return err
	}
	if err := printPlan(vp); err != nil {
		return err
	}

	executionPath := filepath.Join(path, "execution", "builtin")
	ep, err := plan.Execution(rules, executionPath)
	if err != nil {
		return err
	}
	if err := printPlan(ep); err != nil {
		return err
	}
	return nil
}

func printPlan(contents map[string][]string) error {
	cnt := 0
	for fileName, plans := range contents {
		cnt += len(plans) - 1
		if len(plans) > 1 {
			if err := util.WriteFile(fileName, strings.Join(plans, "\n")); err != nil {
				return err
			}
		}
	}
	fmt.Println(cnt)
	return nil
}
