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

package util

import (
	"crypto/sha1"
	"fmt"
)

type UniqueId string

func (u UniqueId) ToString() string {
	return string(u)
}

// UniqueId inits the UniqueId for a description and section name
// if this uid already exists, returns error
// otherwise it adds uid to the list of existing ones and returns nil
func (uid *UniqueId) UniqueId(desc, sec string, existingIds map[UniqueId]bool) error {
	sum := sha1.Sum([]byte(desc + sec))
	sha1 := fmt.Sprintf("%x", sum[0:8])
	*uid = UniqueId(sha1)
	if existingIds[*uid] {
		return fmt.Errorf("UniqueId '%v' already exists, %v", sha1, sec)
	}
	existingIds[*uid] = true
	return nil
}
