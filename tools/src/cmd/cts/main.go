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
	"flag"
	"fmt"
	"os"
)

const (
	toolName = "test-plan-diff"
)

func main() {
	flag.Usage = func() {
		out := flag.CommandLine.Output()
		fmt.Fprintf(out, "%v reads two test plans and compares them.\n", toolName88)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "Usage:\n")
		fmt.Fprintf(out, "  %s [a] [b] [output]\n", toolName88)
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, "flags may be any combination of:\n")
		flag.PrintDefaults()
		fmt.Fprintf(out, "\n")
		fmt.Fprintf(out, `<test-plan> must be one of:
- WGSL HTML specification from the web (latest published version or any of pervious versions)
- path to a local HTML file containing a WGSL specification
- path to a local clone of https://github.com/gpuweb/cts/tree/main/src/webgpu/shader
`)

	}
	err := DiffRun()
	switch err {
	case nil:
		return
	case errInvalidArg:
		fmt.Fprintf(os.Stderr, "Error: %v\n\n", err)
		flag.Usage()
	default:
		fmt.Fprintf(os.Stderr, "%v\n", err)
	}
	os.Exit(1)
	// if false {
	// 	GetPlan()
	// } else {
	// 	err := DiffRun()
	// 	switch err {
	// 	case nil:
	// 		return
	// 	case errInvalidArg:
	// 		fmt.Fprintf(os.Stderr, "Error: %v\n\n", err)
	// 		flag.Usage()
	// 	default:
	// 		fmt.Fprintf(os.Stderr, "%v\n", err)
	// 	}
	// 	os.Exit(1)

	// }
}
