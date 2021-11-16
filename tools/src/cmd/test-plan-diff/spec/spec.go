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

package spec

import (
	"fmt"
	"io"
	"net/http"
	"net/url"
	"os"
	"path/filepath"
	"regexp"
	"strings"

	"golang.org/x/net/html"
)

// SpecURL holds information for a path to a WGSL specification
// <path> = <head>/<year>/<version>/#<section>
// example:
//  =  https://www.w3.org/TR/2021/WD-WGSL-20211018/#struct-types
// head = https://www.w3.org/TR
// year = 2021
// version = WD-WGSL-20211018
// section = struct-types
type URL struct {
	Path    string
	Head    string
	year    string
	Version Version
	section string
}
type Version string

var (
	reSpecURL = regexp.MustCompile(`(?P<head>https:\/\/www.w3.org\/TR)\/(WGSL|(?P<year>\d{4})\/(?P<version>.*)\/(#(?P<section>.*))?)`)
)

type Type int

const (
	INVALID  Type = -1
	HTTP     Type = 0
	CTSDIR   Type = 1
	HTMLFILE Type = 2
)

type Origin struct {
	Path    string
	Type    Type
	SpecURL URL
}

func (orig *Origin) SetSpecURL() (err error) {
	if orig.SpecURL, err = GetSpecURL(orig.Path); err != nil {
		return err
	}
	return nil
}

func GetURL(path string) (u URL, err error) {
	return GetSpecURL(path)
}
func GetSpecURL(path string) (u URL, err error) {
	url, err := url.Parse(path)
	if err != nil {
		return URL{}, err
	}
	if url.Scheme != "http" && url.Scheme != "https" {
		return URL{}, nil
	}
	u.Path = path
	head := []byte{}
	year := []byte{}
	version := []byte{}
	section := []byte{}
	th := "$head"
	ty := "$year"
	tv := "$version"
	ts := "$section"

	for _, submatch := range reSpecURL.FindAllStringSubmatchIndex(u.Path, -1) {
		head = reSpecURL.ExpandString(head, th, u.Path, submatch)
		year = reSpecURL.ExpandString(year, ty, u.Path, submatch)
		version = reSpecURL.ExpandString(version, tv, u.Path, submatch)
		section = reSpecURL.ExpandString(section, ts, u.Path, submatch)
	}
	u.Head = string(head)
	u.year = string(year)
	u.Version = Version(version)
	u.section = string(section)

	if u.Head == "" {
		return URL{}, fmt.Errorf("invalid spec URL: %v", u.Path)
	}
	if u.Head == "https://www.w3.org/TR" && u.year == "" && u.Version == "" {
		u.Head = "https://www.w3.org/TR/WGSL/"
	} else if u.year != "" && u.Version != "" {
		u.Head = u.Head + "/" + u.year + "/" + string(u.Version)
	} else {
		return URL{}, fmt.Errorf("invalid spec URL: %v", u.Path)
	}

	// fmt.Println("path: " + u.Path)
	// fmt.Println("head: " + string(u.Head))
	// // fmt.Println("year: " + string(u.Year))
	// fmt.Println("version: " + string(u.Version))
	// // fmt.Println("section: " + u.Section)

	return u, nil
}

func (orig *Origin) HtmlNode() (*html.Node, error) {
	if _, _, err := orig.isSpecURL(); err != nil {
		return nil, fmt.Errorf("expected a URL, got: '%v'", orig.Path)
	}
	inter, err := orig.GetInterface()
	if err != nil {
		return nil, err
	}
	node, ok := inter.(*html.Node)
	if !ok {
		return nil, fmt.Errorf("failed to load the WGSL spec from '%v'", orig.Path)
	}
	return node, nil
}

// ??? update comment
// get reads path and returns:
// @scheme: type of path ie. one of ["http", "https", "directory", "file", "none"]
// @inter:
// 	if the @path is a URL or a local file, @inter is '*html.Node', ie. html nodes created from parsing @path
// 	if @path is a local directory, @inter is '[]string' ie. list of all the files in @path
// @err: an error if any, nil otherwise
func (origin *Origin) GetInterface() (inter interface{}, err error) {
	if origin.Path == "" {
		return nil, fmt.Errorf("origin path is empty")
	}
	if origin.Type == INVALID {
		return nil, fmt.Errorf("origin type is INVALID, origin path: '%v'", origin.Path)
	}

	errMsg := "failed to load the WGSL spec from '%v': %w"
	if origin.Type == INVALID {
		return nil, fmt.Errorf(errMsg, origin.Path, err)
	}

	var specContent io.ReadCloser
	switch origin.Type {
	case CTSDIR:
		var files []string
		err := filepath.Walk(origin.Path, func(p string, info os.FileInfo, err error) error {
			files = append(files, p)
			return nil
		})
		if err != nil {
			return nil, fmt.Errorf(errMsg, origin.Path, err)
		}
		return files, nil
	case HTTP:
		response, err := http.Get(origin.Path)
		if err != nil {
			return nil, fmt.Errorf(errMsg, origin.Path, err)
		}
		specContent = response.Body
	case HTMLFILE:
		specURL, _ := url.Parse(origin.Path)
		path, err := filepath.Abs(specURL.Path)
		if err != nil {
			return nil, fmt.Errorf(errMsg, origin.Path, err)
		}

		file, err := os.Open(path)
		if err != nil {
			return nil, fmt.Errorf(errMsg, origin.Path, err)
		}
		specContent = file
	default:
		return nil, fmt.Errorf(errMsg, origin.Path, err)
	}

	defer specContent.Close()
	inter, err = html.Parse(specContent)
	return inter, err
}

func (orig *Origin) Set(p string) error {
	orig.Path = p
	orig.Type = INVALID

	// origin is a cts directory
	isCTS, err := orig.isCtsDirectory()
	if err != nil {
		orig.Type = INVALID
		return err
	}
	if isCTS {
		orig.Type = CTSDIR
		return nil
	}

	// origin is a specURL
	su, isSU, err := orig.isSpecURL()
	if err != nil {
		return err
	}
	if isSU {
		orig.Type = HTTP
		orig.SpecURL = su
		return nil
	}

	// origin is a file
	isFile, err := orig.isHTMLFile()
	if err != nil {
		return err
	}
	if isFile {
		orig.Type = HTMLFILE
		return nil
	}

	return nil
}

func (orig *Origin) isSpecURL() (u URL, isSpecURL bool, err error) {
	// x, err := url.Parse(u.Path)
	// if err != nil {
	// 	return u, false, nil
	// }
	// if x.Scheme != "http" && x.Scheme != "https" {
	// 	return URL{}, false, nil
	// }

	u, err = GetSpecURL(orig.Path)
	if err != nil {
		return u, false, err
	}
	return u, true, nil
}

func (orig *Origin) isCtsDirectory() (bool, error) {
	path := orig.Path
	fileInfo, err := os.Stat(path)
	if err != nil {
		return false, nil
	}

	if fileInfo.IsDir() {
		return true, nil
	}

	i := strings.Index(path, "src/webgpu/")
	if i < 0 {
		return false, fmt.Errorf("invalid cts directory:%s", path)
	}
	return false, nil
}

func (orig *Origin) isHTMLFile() (bool, error) {
	if _, err := os.Stat(orig.Path); err != nil {
		return false, err
	}
	if filepath.Ext(orig.Path) != ".html" {
		return false, nil
	}

	return true, nil
}

// func (url *URL) getVersion(scheme string) (Version, error) {
// 	s := url
// 	if scheme == "file" {
// 		s.Version = "path-is-file"
// 	} else {
// 		if err := s.Get(url); err != nil {
// 			return "", err
// 		}
// 	}
// 	return s.Version, nil
// }
