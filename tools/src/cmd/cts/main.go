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
	if false {
		GetPlan()
	} else {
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

	}
}
