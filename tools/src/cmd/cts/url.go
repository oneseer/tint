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
	"regexp"
)

type Version string
type specURL struct {
	// <path> = <head>/<year>/<version>/#<section>
	// example:
	// path =  https://www.w3.org/TR/2021/WD-WGSL-20211018/#struct-types
	// head = https://www.w3.org/TR
	// year = 2021
	// version = WD-WGSL-20211018
	// section = struct-types

	path    string
	head    string
	year    string
	version Version
	section string
}

var (
	// reSpecURL = regexp.MustCompile(`(?P<hear>https:\/\/www.w3.org\/TR)\/(?P<year>\d{4})\/(?P<version>.*)\/(#(?P<section>.*))?`)
	reSpecURL = regexp.MustCompile(`(?P<head>https:\/\/www.w3.org\/TR)\/(WGSL|(?P<year>\d{4})\/(?P<version>.*)\/(#(?P<section>.*))?)`)
)

func (url *specURL) init(path string) error {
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
	url.path = path
	url.head = string(head)
	url.year = string(year)
	url.version = Version(version)
	url.section = string(section)

	if url.head == "" {
		return fmt.Errorf("init0: invalid spec URL: %v", path)
	}
	if url.head == "https://www.w3.org/TR" && url.year == "" && url.version == "" {
		url.head = "https://www.w3.org/TR/WGSL/"
	} else if url.year != "" && url.version != "" {
		url.head = url.head + "/" + url.year + "/" + string(url.version)
	} else {
		return fmt.Errorf("init: invalid spec URL: %v", path)
	}

	// fmt.Println("path: " + url.path)
	// fmt.Println("head: " + string(url.head))
	// fmt.Println("year: " + string(url.year))
	// fmt.Println("version: " + string(url.version))
	// fmt.Println("section: " + url.section)
	return nil
}
