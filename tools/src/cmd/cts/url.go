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
	reSpecURL = regexp.MustCompile(`(?P<hear>[https:\/\/www.w3.org\/TR\/])\/(?P<year>\d{4})\/(?P<version>.*)\/#(?P<section>)`)
)

func (url *specURL) init(path string) error {
	url.path = path
	match := reSpecURL.FindStringSubmatch(path)
	if len(match) != 4 {
		return fmt.Errorf("invalid specURL: %v", path)
	}
	url.head = match[0]
	url.year = match[1]
	url.version = Version(match[2])
	url.section = match[3]
	return nil
}
