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
	"fmt"
	"os"
	"path/filepath"
	"regexp"
	"strings"
)

func debug(str string) {
	fmt.Println(str)
}

func getBuiltin(rules []rule, path string) error {
	// path = filepath.Join(path, "builtin")

	for _, r := range rules {
		if strings.Contains(r.TestName, "builtin_function") {
			builtin_name, builtin_conclusion, builtin_precondition, valid :=
				getBuiltinInfo(r.Desc, r.Description)
			condition := strings.Join(builtin_precondition, ", ") + "\n"
			if builtin_name == "ldexp" || builtin_name == "refract" || builtin_name == "mix" ||
				builtin_name == "countOneBits" || builtin_name == "faceForward" || builtin_name == "fma" ||
				builtin_name == "reverseBits" || builtin_name == "quantizeToF16" {
				// do not generate, these are hand written
				continue
			}
			if builtin_name != "" && len(valid) > 0 && len(builtin_conclusion) > 0 && len(builtin_precondition) > 0 {
				debug(builtin_name)
				gtestDescription := getGtestDescription(r.URL, r.Description)
				gtestCode, kOpTypes, _ := createGTest(
					builtin_name,
					gtestDescription,
					builtin_conclusion[0],
					condition,
					valid[0])
				if builtin_name == "pow" {
					kOpTypes = "kSmallOpTypes"
				}
				if gtestCode != "" {
					fileName := builtin_name + ".spec.ts"
					path := filepath.Join(path, fileName)
					gtestFileDescription := "`\nPositive and negative validation tests for " +
						builtin_name +
						" builtin function.\n`"

					gtestHeader := fmt.Sprintf(header, gtestFileDescription, kOpTypes)
					if err := writeFile(path, gtestHeader+gtestCode); err != nil {
						return err
					}
				}
			} else {
				debug("error: cannot generate gtest")
			}
		}
	}
	return nil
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

func createGTest(name, desc, conclusion, condition, valid string) (string, string, error) {
	// if the functionCall
	if !strings.Contains(conclusion, " -> T") {
		return "", "", fmt.Errorf("error: doesn't return -> T")
	}

	funcDefenition := strings.ReplaceAll(conclusion, " -> T", "")
	tys := []string{"vec", "mat", "bool", "i32", "u32", "f32"}
	if x, _, _ := containsKeyword(funcDefenition, tys); x {
		return "", "", fmt.Errorf("error: builtin definition contains a type")
	}

	// create params
	//.params(u => u.combine('result', kOpTypes).combine('T', kOpTypes))
	combineStr := ""
	typesName := "kOpTypes"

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
	initExpectTempl := "const $type = $arg$type;\n"
	// const expect_e1 = e1T === T
	bindExpectTempl := "const expect_$arg = $arg$type === $type;\n"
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

	combineStr = "u => u.combine('result', kOpTypes)" + string(combines)

	paramsStr := string(params)
	if paramsStr == "" {
		return "", "", fmt.Errorf("error: no params were detected")
	}
	// replace the last ', ' with ' '
	paramsStr = paramsStr[:len(paramsStr)-2]
	paramsStr = paramsStr + " "

	argsStr := string(args)
	if argsStr == "" {
		return "", "", fmt.Errorf("error: builtin function gets no arguments")

	}
	// remove the last ', '
	argsStr = argsStr[:len(argsStr)-2]
	call := "var v:${result} = " + name + "(" + argsStr + ");"

	expectations := string(expect) +
		"result === T && " +
		"validT.indexOf(T) > -1"

	// remove extra conditions
	initExpectStr := string(initExpect)
	bindExpectStr := string(bindExpect)
	extraExpect := "const T = eT;\n"
	if initExpectStr == extraExpect {
		if strings.Index(bindExpectStr, "const expect_e = eT === T;\n") == 0 {
			bindExpectStr = bindExpectStr[len("const expect_e = eT === T;\n"):]
			expectations = expectations[len("expect_e && "):]
		}
	}

	// if the number of umber of operands < 4
	// then use the smaller set of types to avoid time out error
	// explanation: x = clamp(a, b, c) meaning 2comma == 4 operands
	kOpTypes := "kLargeOpTypes"
	if strings.Count(call, ",") > 1 {
		kOpTypes = "kSmallOpTypes"
	}
	// write to stdout
	fmt.Fprintf(os.Stdout, gtest,
		name, "\n    `\n"+desc+"\n`",
		combineStr, paramsStr, "`"+call+"\n`", valid,
		initExpectStr, bindExpectStr, expectations)

	// write to file
	sb := strings.Builder{}
	sb.WriteString(fmt.Sprintf(gtest, name, "\n    `\n"+desc+"\n`",
		combineStr, paramsStr, "`"+call+"`", valid,
		initExpectStr, bindExpectStr, expectations))

	return sb.String(), kOpTypes, nil
}

const gtest = `
g.test('%v')
  .desc(%v
  )
  .params(%v)
  .fn(t => {
    const { result, %v} = t.params;

    const code = getCode(%v);
    %v;
    %v%v
    const expectation = %v;
    t.expectCompileResult(expectation, code);
  });
`
const (
	header = `export const description = %v;

import { makeTestGroup } from '../../../../common/framework/test_group.js';
import { %v as kOpTypes } from './builtin_types.js';
import { getCode } from '../../util/util.js';
import { ShaderValidationTest } from '../shader_validation_test.js';

export const g = makeTestGroup(ShaderValidationTest);
`
)
