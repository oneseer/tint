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

package read

import (
	"fmt"
	"os"
	"path/filepath"

	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/cmp"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/cts"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/plan"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/rule"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/spec"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/unique"
	"golang.org/x/net/html"
)

// // getRules reads the 'path' and returns the extracted rules by populating the 'cmp.rules' slice
// // if the 'path' points to a URL or an html file it adds a new version to the 'mem' cache
// // it the path points to a cts directory it also populates the 'cmp.Info' slice
// // return an error if it could not extract any rules from the path
func Run(orig spec.Origin, mem *rule.Cache) (cmp cmp.Info, err error) {
	inter, err := orig.GetInterface()
	if err != nil {
		return cmp, err
	}
	errMsg := "failed to load the WGSL spec from '%v': %w"
	switch orig.Type {
	case spec.CTSDIR:
		var files []string
		err := filepath.Walk(orig.Path, func(p string, info os.FileInfo, err error) error {
			files = append(files, p)
			return nil
		})
		if err != nil {
			return cmp, fmt.Errorf(errMsg, orig.Path, err)
		}
		if cmp.Raw, err = cts.Read(files, &cmp.Tests); err != nil {
			return cmp, err
		}
	case spec.HTTP, spec.HTMLFILE:
		node, ok := inter.(*html.Node)
		if !ok {
			return cmp, fmt.Errorf(errMsg, orig.Path, err)
		}
		rules, err := Parse(orig.Path, node)
		if err != nil {
			return cmp, fmt.Errorf(errMsg, orig.Path, err)
		}
		var x rule.Map
		x.Map = make(map[unique.Id]rule.Value)
		for _, r := range rules {
			x.Map[r.UniqueId] = rule.Value{Valid: true, Rule: r}
			x.Rules = append(x.Rules, r)
		}
		(*mem) = make(map[spec.Version]rule.Map)
		(*mem)[orig.SpecURL.Version] = x
		cmp.Map = x
		cmp.Raw = rules
	default:
		return cmp, fmt.Errorf(errMsg, orig.Path, err)
	}
	return cmp, nil
}

func Parse(path string, node *html.Node) ([]rule.Rule, error) {
	parser, err := plan.Parse(node, path)
	if err != nil {
		return nil, err
	}
	return parser.Rules, nil
}
