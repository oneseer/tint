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

package plan

import (
	"fmt"
	"path/filepath"
	"strings"

	"dawn.googlesource.com/tint/tools/src/cmd/cts/util"
)

const (
	validationTestHeader = `export const description = %v;

import { makeTestGroup } from '../../../common/framework/test_group.js';

import { ShaderValidationTest } from './shader_validation_test.js';

export const g = makeTestGroup(ShaderValidationTest);
`
	executionTestHeader = `export const description = %v;

import { makeTestGroup } from '../../../../common/framework/test_group.js';
import { GPUTest } from '../../../gpu_test.js';

export const g = makeTestGroup(GPUTest);
`
	unImplementedTestTemplate = `g.test('%v')
  .uniqueId('%v')
  .specURL('%v')
  .desc(
    %v
  )
  .params(u => u.combine('placeHolder1', ['placeHolder2', 'placeHolder3']))
  .unimplemented();
`
	howToContribute = `
Please read the following guidelines before contributing:
https://github.com/gpuweb/cts/blob/main/docs/plan_autogen.md`
)

// getTestPlanFilePath returns a sort friendly path
// example: if we have 10 sections, and generate filenames naively, this will be the sorted result:
// 		section1.spec.ts -> section10.spec.ts -> section2.spec.ts -> ...
//	    if we make all the section numbers have the same number of digits, we will get:
// 		section01.spec.ts -> section02.spec.ts -> ... -> section10.spec.ts
func getTestPlanFilePath(path string, x, y, digits int) (string, error) {
	fileName := ""
	if y != -1 {
		// section16.01.spec.ts, ...
		sectionFmt := fmt.Sprintf("section%%d_%%.%dd.spec.ts", digits)
		fileName = fmt.Sprintf(sectionFmt, x, y)
	} else {
		// section01.spec.ts, ...
		sectionFmt := fmt.Sprintf("section%%.%dd.spec.ts", digits)
		fileName = fmt.Sprintf(sectionFmt, x)
	}
	return filepath.Join(path, fileName), nil

}

// validationTestPlan generates and writes the validation test plan
func Validation(rules *[]util.Rule, path string) (contents map[string][]string, err error) {
	contents = make(map[string][]string)
	prev := -1
	fileName := ""
	for _, r := range *rules {
		if r.IsBuiltin {
			continue
		}
		section := r.Section.Root
		if section != prev {
			prev = section

			if fileName, err = getTestPlanFilePath(path, r.Section.Root, -1, 2); err != nil {
				return nil, err
			}
			sb := strings.Builder{}
			testDescription := fmt.Sprintf("`WGSL test plans for section '%v'`", r.Section.NodeId)
			sb.WriteString(fmt.Sprintf(validationTestHeader, testDescription))
			contents[fileName] = []string{sb.String()}
		}
		contents[fileName] = append(contents[fileName], getTest(r))
	}
	return contents, nil
}

// Execution generates and writes the builtin functions test plan
// the rules in section X.Y.* will be written to path/sectionX_Y.spec.ts
func Execution(rules *[]util.Rule, path string) (contents map[string][]string, err error) {
	contents = make(map[string][]string)
	prev := -1
	fileName := ""
	for _, r := range *rules {
		if r.IsBuiltin {
			subSection := 0
			if len(r.Section.IntList) > 0 {
				subSection = r.Section.IntList[1]
			}
			if prev != subSection {
				prev = subSection

				fileName, err = getTestPlanFilePath(path, r.Section.Root, subSection, 2)
				if err != nil {
					return nil, err
				}

				sb := strings.Builder{}
				testDescription := fmt.Sprintf("`WGSL section '%v' execution test`", r.Section.NodeId)
				sb.WriteString(fmt.Sprintf(executionTestHeader, testDescription))
				contents[fileName] = []string{sb.String()}

			}

			contents[fileName] = append(contents[fileName], getTest(r))
		}
	}

	return contents, nil
}

// getTest returns the test plan for a give rule
func getTest(r util.Rule) string {
	sb := strings.Builder{}
	sb.WriteString(fmt.Sprintf(unImplementedTestTemplate, r.TestName, r.UniqueId, r.SpecURL,
		"`\n"+r.Description+"\n"+howToContribute+"\n`"))

	return sb.String()
}
