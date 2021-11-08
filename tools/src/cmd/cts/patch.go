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
	"fmt"
	"strconv"
	"strings"
)

const (
	//update URL
	// diff --git a/src/webgpu/shader/execution/builtin/abs.spec.ts b/src/webgpu/shader/execution/builtin/abs.spec.ts
	// --- a/src/webgpu/shader/execution/builtin/abs.spec.ts
	// +++ b/src/webgpu/shader/execution/builtin/abs.spec.ts
	// @@ -16 +16 @@
	// -  .uniqueId('59ff84968a839124')
	// +  .uniqueId('x')
	patchSpecURL = `
diff --git a/%v b/%v
--- a/%v
+++ b/%v
@@ -%v +%v @@
-  .specURL('%v')
+  .specURL('%v')
`
	patchUniqueIdAndSpecURL = `
diff --git a/%v b/%v
--- a/%v
+++ b/%v
@@ -%v,2 +%v,2 @@
-  .uniqueId('%v')
-  .specURL('%v')
+  .uniqueId('%v')
+  .specURL('%v')
`
)

	patchUniqueId = `
diff --git a/%v b/%v
--- a/%v
+++ b/%v
@@ -%v,%v +%v,%v @@
-  .uniqueId('%v')
-  .specURL('%v')
+  .uniqueId('%v')
+  .specURL('%v')
`
)

// TODO
// nearest sort the ones your mapping to. map the one with least distance.

type FilePath string

type patch struct {
	filePath           string
	plus               string
	minus              string
	startLine          int
	numberOfPlusLines  int
	numberOfMinusLines int
}

func PatchCTS(ctsPath string, specPath string, cts *[]ctsRuleInfo) (string, error) {
	var patches []patch
	for _, c := range *cts {
		if !c.isValid {
			return "", fmt.Errorf("invalid cts rule info")
		}
		if c.nearest.editDistance < 0 {
			return "", fmt.Errorf("unexpected edit distance: %d", c.nearest.editDistance)
		}
		if c.nearest.editDistance == 0 && c.rule.URL != c.nearest.rule.URL {
			p, err := getPatchSpecURL(c.rule.TestName, c.position.path, c.position.specUrlLine, c.rule.URL, c.nearest.rule.URL)
			if err != nil {
				return "", err
			}
			patches = append(patches, p)
		}
		if c.nearest.editDistance > 0 {
			if !c.isImplemented {
				//update the test plan
				p, err := getPatchUnimplemented(c.rule.TestName, c.rule, c.nearest.rule, c.position.path)
				if err != nil {
					return "", err
				}
				patch += p
			} else {
				// update UniqueId and specURL. Add a comment for manual check.
				p, err := getPatchUniqueIdAndSpecURL(c.rule.TestName, c.position.path,
					c.position.uniqueIdLine, c.rule.URL, c.nearest.rule.URL,
					c.position.specUrlLine, c.rule.URL, c.nearest.rule.URL)
				if err != nil {
					return "", err
				}
				patch += p
			}

		}
	}

	// add the new rules. status not found in new

	return patch, nil
}

func getPatchUniqueIdAndSpecURL(testName string, filePath string,
	uniqueIdLine int, prevUniqueId string, newUniqueId string,
	specUrlline int, prevURL string, newURL string) (string, error) {
	sb := strings.Builder{}
	if uniqueIdLine < 1 {
		return "", fmt.Errorf("getPatchSpecURL: UniqueId line number is less than 1: %d. test name: %s", uniqueIdLine, testName)
	}
	if specUrlline != uniqueIdLine+1 {
		return "", fmt.Errorf("getPatchSpecURL: specUrlline != uniqueIdLine+1: %d != %d + 1. test name: %s", specUrlline, uniqueIdLine, testName)
	}

	i := strings.Index(filePath, "src/webgpu/")
	if i < 0 {
		return "", fmt.Errorf("getPatchUniqueIdAndSpecURL: invalid file path:%s, test name: %s", filePath, testName)
	}
	filePath = filePath[i:]

	sb.WriteString(fmt.Sprintf(patchUniqueIdAndSpecURL,
		filePath, filePath, filePath, filePath,
		uniqueIdLine, uniqueIdLine,
		prevUniqueId, newUniqueId, prevURL, newURL))
	return sb.String(), nil
}

func getPatchSpecURL(testName string, filePath string, line int, prevURL string, newURL string) (string, error) {
	var p patch
	p.filePath = filePath
	sb := strings.Builder{}
	if line < 1 {
		return "", fmt.Errorf("getPatchSpecURL: line number less than 1: %d. Test name: %s", line, testName)
	}
	p.numberOfPlusLines = line
	p.numberOfMinusLines = line

	i := strings.Index(filePath, "src/webgpu/")
	if i < 0 {
		return "", fmt.Errorf("getPatchSpecURL: invalid filePath:%s Test name: %s", filePath, testName)
	}
	filePath = filePath[i:]

	sb.WriteString(fmt.Sprintf(patchSpecURL, filePath, filePath, filePath, filePath, line, line, prevURL, newURL))
	return sb.String(), nil
}

func getPatchUnimplemented(testName string, oldRule Rule, newRule Rule, filePath string) (string, error) {
	const patch = `diff --git a/%v b/%v
--- a/%v
+++ b/%v
@@ -9,%v +9,%v @@
-%v
+%v
`
	i := strings.Index(filePath, "src/webgpu/")
	if i < 0 {
		return "", fmt.Errorf("getPatchUniqueIdAndSpecURL: invalid file path:%s, test name: %s", filePath, testName)
	}
	filePath = filePath[i:]
	oldTest := testPlan(oldRule)
	newTest := testPlan(newRule)
	if oldTest == "" || newTest == "" {
		return "", fmt.Errorf("getPatchUnimplemented: empty gtest. Test name: %s", testName)
	}
	oldTest = strings.ReplaceAll(oldTest, "\n", "\n-")
	newTest = strings.ReplaceAll(newTest, "\n", "\n+")

	oldLines := strings.Count(oldTest, "\n") + 1
	newLines := strings.Count(newTest, "\n") + 1
	sb := strings.Builder{}
	sb.WriteString(fmt.Sprintf(patch,
		filePath, filePath, filePath, filePath,
		strconv.Itoa(oldLines), strconv.Itoa(newLines),
		oldTest, newTest))
	return sb.String(), nil
}
