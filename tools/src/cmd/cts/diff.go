package main

import (
	"flag"
	"fmt"
	"sort"
	"strconv"
)

const (
	latestPublishedVersion = "https://www.w3.org/TR/WGSL/"
	previousVersion        = "https://www.w3.org/TR/2021/WD-WGSL-20211018/"
	v2021092               = "https://www.w3.org/TR/2021/WD-WGSL-20210929"
	// ctsPath                = "https://github.com/gpuweb/cts/tree/main/src/webgpu/shader"
	localCtsDirectory = "/Users/sarahmashay/Desktop/git-clone/cts/src/webgpu/shader"
)

type DiffRule struct {
	isImplemented bool
	ctsFile       string
	nearestRule   *Rule
	r             Rule
}

func DiffRun() error {
	// output := flag.String("output", "", "output file")
	// oldPath := flag.String("old-path", localCtsDirectory+"/execution/builtin", "old path")
	// oldPath := flag.String("old-path", previousVersion, "old path")
	// newPath := flag.String("new-path", latestPublishedVersion, "new path")
	oldPath := flag.String("old-path", v2021092, "old path")
	newPath := flag.String("new-path", previousVersion, "new path")
	flag.Parse()

	diff, err := getDiff(*oldPath, *newPath)
	if err != nil {
		return err
	}

	fmt.Println("removed: " + strconv.Itoa(len(diff.removedRules)))
	fmt.Println("added: " + strconv.Itoa(len(diff.addedRules)))
	fmt.Println("unchanged: " + strconv.Itoa(len(diff.unchangedRules)))
	printRules(diff.removedRules, "removed rules")
	printRules(diff.addedRules, "added rules")
	printRules(diff.unchangedRules, "unchanged rules")

	return nil
}

type cache struct {
	// maps a spec version to a map of the rules in that version
	versions map[string]RuleMap
}

func (m *cache) cache() {
	m.versions = make(map[string]RuleMap)
}

func (m *cache) addVersion(s specURL, rules *[]Rule) (version string, err error) {
	debx("addVersion")
	if err := GetSpecRules(s.head, rules); err != nil {
		return "", err
	}

	rulesMap := makeRulesMap(rules)
	// make(RuleMap, len(*rules))
	// for _, x := range *rules {
	// 	rulesMap[UniqueId(x.Sha)] = &x
	// }

	m.versions[s.version] = rulesMap
	return s.version, nil
}

// type info struct {
// 	Path   string
// 	rules  []Rule
// 	x      []cmp
// 	status []bool
// }

type status int

const (
	notFound status = 0
	found           = 1
	invalid         = -2
)

type cmpRule struct {
	isCTS   bool
	rules   []Rule
	ctsInfo []ctsRuleInfo
	status  []status
}

func (c cmpRule) Len() int {
	return len(c.rules)
}
func (c cmpRule) Less(i, j int) bool {
	str := []string{c.rules[i].Sha, c.rules[j].Sha}
	sort.Strings(str)
	return str[0] == c.rules[i].Sha
}
func (c cmpRule) Swap(i, j int) {
	c.rules[i], c.rules[j] = c.rules[j], c.rules[i]
	if len(c.status) != 0 {
		c.status[i], c.status[i] = c.status[j], c.status[j]
	}
	if c.isCTS {
		c.ctsInfo[i], c.ctsInfo[j] = c.ctsInfo[j], c.ctsInfo[i]
	}
}

// // type cmp is a strcut for storing info gathered on each rule in <src> and <dst>
// // <src> and <dst> are interchangable in comments
// type cmp struct {
// 	r           *Rule   // a rule read form <src>
// 	closest     closest // info of the rule in <dst> that its description has the least edit distance from r.Description
// 	ctsInfo     cts     // CTS related info. Populated only if r is read from a cts repo
// 	needsUpdate bool    // true if there is no rule in <dst> with the same uniqueId as r.uniqueId
// 	// update      *Rule   // the rule that should replace src in the updated version
// }
type Compare struct {
	srcPath        string
	dstPath        string
	src            cmpRule
	dst            cmpRule
	addedRules     []Rule
	removedRules   []Rule
	unchangedRules []Rule
	mem            cache
}

func getDiff(oldPath, newPath string) (*Compare, error) {
	debx("getDiff")
	var c *Compare = new(Compare)
	c.srcPath = oldPath
	c.dstPath = newPath
	c.removedRules = []Rule{}
	c.addedRules = []Rule{}
	c.unchangedRules = []Rule{}

	if err := c.getRules(c.srcPath, &c.src); err != nil {
		return nil, err
	}

	debx("dst")

	if err := c.getRules(c.dstPath, &c.dst); err != nil {
		return nil, err
	}

	debug(c.src.rules)
	debug(c.dst.rules)
	sort.Sort(c.src)
	sort.Sort(c.dst)

	c.unchangedRules, c.removedRules = c.diff(c.src, c.dst)
	_, c.addedRules = c.diff(c.dst, c.src)

	// debug this
	// test this
	// if cts, find the cts rule
	// set nearest rules
	// if cts -> create the CL to update
	// 		if unchanged: update version
	// 		if removed: comment out the old, write the nearest
	// 		if added is not in the nearst, add it
	return c, nil
}

func (c *Compare) diff(from, to cmpRule) (matched, unMatched []Rule) {
	toMap := makeRulesMap(&to.rules)
	for _, f := range from.rules {
		if toMap[UniqueId(f.Sha)] != nil {
			from.status = append(from.status, found)
			matched = append(matched, f)
		} else {
			from.status = append(from.status, notFound)
			unMatched = append(unMatched, f)
		}
	}
	return matched, unMatched
}

func (c *Compare) getRules(path string, cmp *cmpRule) error {
	debx("getRules")
	isCTS, err := isCTS(path)
	if err != nil {
		return err
	}

	if isCTS {
		if _, err := readCTSRules(path, &cmp.rules, &cmp.ctsInfo); err != nil {
			return err
		}
		cmp.isCTS = true
	} else {
		// path is a spec url or a spec file
		// var u specURL
		// u.init(c.srcPath)
		// _, err = c.mem.addVersion(u, &cmp.rules)
		GetSpecRules(path, &cmp.rules)

		if err != nil {
			return err
		}
		cmp.isCTS = false
	}
	return nil
}

func debx(s string) {
	// fmt.Println(s)
}
