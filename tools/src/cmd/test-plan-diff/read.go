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
	"io"
	"net/http"
	"net/url"
	"os"
	"path/filepath"

	"golang.org/x/net/html"
)

// ParseSpec reads path and returns:
// @scheme: type of path ie. one of ["http", "https", "directory", "file", "none"]
// @inter:
// 	if the @path is a URL or a local file, @inter is '*html.Node', ie. html nodes created from parsing @path
// 	if @path is a local directory, @inter is '[]string' ie. list of all the files in @path
// @err: an error if any, nil otherwise
func readPath(path string) (scheme string, inter interface{}, err error) {
	// Check for explicit WGSL spec path
	specURL, _ := url.Parse(path)

	if specURL.Scheme == "" {
		isDir, err := isDirectory(path)
		if err != nil {
			return "none", nil, err
		}
		if isDir {
			// The specURL is a path to a local directory
			var files []string
			err := filepath.Walk(path, func(p string, info os.FileInfo, err error) error {
				files = append(files, p)
				return nil
			})
			if err != nil {
				return "directory", nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
			}
			return "directory", files, nil
		}
		// The specURL might must be a local file path
		specURL.Scheme = "file"
	}
	var specContent io.ReadCloser
	switch specURL.Scheme {
	case "http", "https":
		response, err := http.Get(specURL.String())
		if err != nil {
			return specURL.Scheme, nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = response.Body
	case "file":
		path, err := filepath.Abs(specURL.Path)
		if err != nil {
			return "file", nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}

		file, err := os.Open(path)
		if err != nil {
			return "file", nil, fmt.Errorf("failed to load the WGSL spec from '%v': %w", specURL, err)
		}
		specContent = file

	default:
		return "none", nil, fmt.Errorf("unsupported URL scheme: %v", specURL.Scheme)
	}

	defer specContent.Close()
	inter, err = html.Parse(specContent)
	return specURL.Scheme, inter, err
}

func isDirectory(path string) (isCTS bool, err error) {
	fileInfo, err := os.Stat(path)
	if err != nil {
		return true, err
	}

	if fileInfo.IsDir() {
		return true, nil
	}
	return false, nil
}
