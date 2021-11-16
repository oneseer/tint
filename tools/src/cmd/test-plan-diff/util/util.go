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
	"fmt"
	"io/ioutil"
	"os"
	"path/filepath"
	"strconv"
)

// writeFile writes content to path
// the existing content will be overwritten
func WriteFile(path, content string) error {
	if err := os.MkdirAll(filepath.Dir(path), 0777); err != nil {
		return fmt.Errorf("failed to create directory for '%v': %w", path, err)
	}
	if err := ioutil.WriteFile(path, []byte(content), 0666); err != nil {
		return fmt.Errorf("failed to write file '%v': %w", path, err)
	}
	return nil
}

type Status int

const (
	NOTMATCHED Status = 0
	MATCHED    Status = 1
	INVALID    Status = -2
)

func Debx(s string) {
	fmt.Println(s)
}
func Debi(i int) {
	fmt.Println(strconv.Itoa(i))
}
func Deb(s string, i int) {
	fmt.Println(s + ": " + strconv.Itoa(i))
}
func Debs(s, s2 string) {
	fmt.Println(s + ": " + s2)
}
