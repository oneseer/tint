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
	"io"
	"net/http"
	"net/url"
	"os"
	"path/filepath"

	"golang.org/x/net/html"
)

type SpecTYPE string

const (
	INVALIDSpec SpecTYPE = "INVALID"
	HTTP        SpecTYPE = "HTTP"
	HTML        SpecTYPE = "HTML"
)

type Spec struct {
	Path string
	Type SpecTYPE
	URL  URL
}

// Read reads the spec and returns the root HTML node of the parsed content
func (spec *Spec) Read() (*html.Node, error) {
	if spec.Type != HTML && spec.Type != HTTP {
		return nil, fmt.Errorf("unexpected spec type '%v', expected 'HTML' or 'HTTP', spec path: %v", spec.Type, spec.Path)
	}
	inter, err := spec.GetInterface()
	if err != nil {
		return nil, err
	}
	node, ok := inter.(*html.Node)
	if !ok {
		return nil, fmt.Errorf("failed to load the WGSL spec from '%v'", spec.Path)
	}
	return node, nil
}

// GetInterface reads the spec path
// if spec is CTS, return the list of files in that CTS directory
// if spec is HTTP or HTML, returns the root HTML node of the parsed content
func (spec *Spec) GetInterface() (inter interface{}, err error) {
	if spec.Path == "" {
		return nil, fmt.Errorf("spec path is empty")
	}
	if spec.Type == INVALIDSpec {
		return nil, fmt.Errorf("spec type is INVALID, spec path: '%v'", spec.Path)
	}

	errMsg := "failed to load the WGSL spec from '%v': %w"
	if spec.Type == INVALIDSpec {
		return nil, fmt.Errorf(errMsg, spec.Path, err)
	}

	var specContent io.ReadCloser
	switch spec.Type {
	case HTTP:
		response, err := http.Get(spec.Path)
		if err != nil {
			return nil, fmt.Errorf(errMsg, spec.Path, err)
		}
		specContent = response.Body
	case HTML:
		specURL, _ := url.Parse(spec.Path)
		path, err := filepath.Abs(specURL.Path)
		if err != nil {
			return nil, fmt.Errorf(errMsg, spec.Path, err)
		}

		file, err := os.Open(path)
		if err != nil {
			return nil, fmt.Errorf(errMsg, spec.Path, err)
		}
		specContent = file
	default:
		return nil, fmt.Errorf(errMsg, spec.Path, err)
	}

	defer specContent.Close()
	inter, err = html.Parse(specContent)
	return inter, err
}

// Spec inits the spec struct for a given path
func (spec *Spec) Spec(path string) error {
	spec.Path = path
	spec.Type = INVALIDSpec

	// spec is a HTTP
	sURL, isSU, err := spec.isHTTP()
	if err != nil {
		return err
	}
	if isSU {
		spec.Type = HTTP
		spec.URL = sURL
		return nil
	}

	// spec is a HTML
	isFile, err := spec.isHTML()
	if err != nil {
		return err
	}
	if isFile {
		spec.Type = HTML
		return nil
	}

	return nil
}

func (spec *Spec) isHTTP() (u URL, isSpecURL bool, err error) {
	valid, err := u.URL(spec.Path)
	if err != nil || !valid {
		return u, false, err
	}
	return u, true, nil
}

func (spec *Spec) isHTML() (bool, error) {
	if _, err := os.Stat(spec.Path); err != nil {
		return false, err
	}
	if filepath.Ext(spec.Path) != ".html" {
		return false, nil
	}

	return true, nil
}
