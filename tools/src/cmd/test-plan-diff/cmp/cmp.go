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

package cmp

import (
	"sort"

	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/cts"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/rule"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/unique"
	"dawn.googlesource.com/tint/tools/src/cmd/test-plan-diff/util"
)

// cmpRule holds the information gathered from a rule
// ??? remove Raw
type Info struct {
	Raw    rule.List
	Map    rule.Map
	Tests  cts.Tests
	Status []util.Status
}

func (c Info) HasTest() bool {
	return len(c.Tests) > 0
}

func (c Info) Len() int {
	return len(c.Raw)
}
func (c Info) Less(i, j int) bool {
	ids := unique.Ids{c.Raw[i].UniqueId, c.Raw[j].UniqueId}
	sort.Sort(ids)
	return ids[0] == c.Raw[i].UniqueId
}
func (c Info) Swap(i, j int) {
	c.Raw[i], c.Raw[j] = c.Raw[j], c.Raw[i]
	if len(c.Status) != 0 {
		c.Status[i], c.Status[i] = c.Status[j], c.Status[j]
	}
	if c.HasTest() {
		c.Tests[i], c.Tests[j] = c.Tests[j], c.Tests[i]
	}
}
