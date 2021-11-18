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
	"net/url"
	"path"
	"regexp"
)

type Version string

func (v Version) Str() string {
	return string(v)
}

// URL holds information for a path to a WGSL specification
// <path> = <head>/<year>/<version>/#<section>
// example:
//  =  https://www.w3.org/TR/2021/WD-WGSL-20211018/#struct-types
// head = https://www.w3.org/TR
// year = 2021
// version = WD-WGSL-20211018
// section = struct-types
type URL struct {
	Head    string
	year    string
	Version Version
	section string
}

// Clones u and replaces its sectionName with the given 'name' and returns a copy of it
func (u URL) Clone(name string) URL {
	clone := u
	clone.section = name
	return clone
}

func (u *URL) Str() string {
	return u.Head + "/" + path.Join(u.year, u.Version.Str(), "#"+u.section)
}

var (
	reSpecURL = regexp.MustCompile(`(?P<head>https:\/\/www.w3.org\/TR)\/(WGSL|(?P<year>\d{4})\/(?P<version>WD-WGSL-\d{8}))(\/#(?P<section>.*)|\/?)`)
)

func (u *URL) URL(path string) (isURL bool, err error) {
	url, err := url.Parse(path)
	if err != nil {
		return false, err
	}
	if url.Scheme != "http" && url.Scheme != "https" {
		return false, nil
	}
	head := []byte{}
	year := []byte{}
	version := []byte{}
	section := []byte{}
	th := "$head"
	ty := "$year"
	tv := "$version"
	ts := "$section"

	for _, submatch := range reSpecURL.FindAllStringSubmatchIndex(path, -1) {
		head = reSpecURL.ExpandString(head, th, path, submatch)
		year = reSpecURL.ExpandString(year, ty, path, submatch)
		version = reSpecURL.ExpandString(version, tv, path, submatch)
		section = reSpecURL.ExpandString(section, ts, path, submatch)
	}
	u.Head = string(head)
	u.year = string(year)
	u.Version = Version(version)
	u.section = string(section)

	if u.Head == "" {
		return false, fmt.Errorf("invalid spec URL: %v", path)
	}
	if u.Head == "https://www.w3.org/TR" && u.year == "" && u.Version == "" {
		u.Head = "https://www.w3.org/TR/WGSL"
	} else if u.year == "" || u.Version == "" {
		return false, fmt.Errorf("invalid year or version spec URL: %v", path)
	}

	return true, nil
}
