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

package unique

import (
	"crypto/sha1"
	"fmt"
	"regexp"
	"sort"
)

type Id string

func (u Id) ToStr() string {
	return string(u)
}

type Ids []Id

func (ids Ids) Len() int {
	return len(ids)
}
func (ids Ids) Less(i, j int) bool {
	str := []string{ids[i].ToStr(), ids[j].ToStr()}
	sort.Strings(str)
	return str[0] == ids[i].ToStr()
}
func (ids Ids) Swap(i, j int) {
	ids[i], ids[j] = ids[j], ids[i]
}

func (u *Id) Make(desc, sec string, set map[string]bool) error {
	sum := sha1.Sum([]byte(desc + sec))
	sha := fmt.Sprintf("%x", sum[0:8])
	if set[sha] {
		return fmt.Errorf("UniqueId '%v' already exists. section: '%v', description: '%v' ", sha, sec, desc)
	}

	set[sha] = true
	*u = Id(sha)
	return nil
}

var re = regexp.MustCompile(`[0-9a-f]{16}`)

func ToId(sha string) (Id, error) {
	if !re.MatchString(sha) {
		return "", fmt.Errorf("[0-9a-f]{16}: %v", sha)
	}
	return Id(sha), nil
}
