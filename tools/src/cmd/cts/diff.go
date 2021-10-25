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
	debx("DiffRun")
	// output := flag.String("output", "", "output file")
	oldPath := flag.String("old-path", localCtsDirectory+"/execution/builtin", "old path")
	// oldPath := flag.String("old-path", previousVersion, "old path")
	// newPath := flag.String("new-path", latestPublishedVersion, "new path")
	// oldPath := flag.String("old-path", v2021092, "old path")
	newPath := flag.String("new-path", previousVersion, "new path")
	flag.Parse()

	diff, err := getDiff(*oldPath, *newPath)
	if err != nil {
		return err
	}

	fmt.Println("removed: " + strconv.Itoa(len(diff.removedRules)))
	fmt.Println("added: " + strconv.Itoa(len(diff.addedRules)))
	fmt.Println("unchanged: " + strconv.Itoa(len(diff.unchangedRules)))
	// printRules(diff.removedRules, "removed rules")
	// printRules(diff.addedRules, "added rules")
	// printRules(diff.unchangedRules, "unchanged rules")

	if diff.src.isCTS && !diff.dst.isCTS {
		if len(diff.src.rules) != len(diff.src.ctsInfo) {
			return fmt.Errorf("expected equal length")
		}
		diff.setCtsFrom(&diff.src)
		diff.setCtsTo()
	}
	// diff.versionMapTostring(v2021092)

	debb(printCtsInfoWithStatus(&diff.src.ctsInfo, &diff.src.status))

	return nil
}

type cache struct {
	// maps a spec version to a map of the rules in that version
	versions map[Version]RuleMap
	rules    [][]Rule
}

func (m *cache) init() {
	m.versions = make(map[Version]RuleMap)
	m.rules = [][]Rule{}
}

func (m *cache) addVersion(path string, rules *[]Rule) (version Version, err error) {
	var s specURL
	s.init(path)

	if err := GetSpecRules(s.head, rules); err != nil {
		return "", err
	}

	rulesMap := makeRulesMap(rules)
	m.versions[s.version] = rulesMap
	// debz3("version is: " + string(s.version))
	return s.version, nil
}

func (m *cache) getVersion(path string) (RuleMap, error) {
	var s specURL
	s.init(path)
	if m.versions[s.version] == nil {
		t := []Rule{}
		if _, err := m.addVersion(path, &t); err != nil {
			return nil, err
		}
		m.rules = append(m.rules, t)
	}

	return m.versions[s.version], nil
}

type Status int

const (
	NOTFOUND Status = 0
	FOUND           = 1
	INVALID         = -2
)

type cmpRule struct {
	isCTS   bool
	rules   []Rule
	ctsInfo []ctsRuleInfo
	status  []Status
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

// func setNearest(a *[]Rule, nearest *[]nearestRule, list *[]Rule) error {
// 	if len(*a) != len(*nearest) {
// 		return fmt.Errorf("setNearest: unequal length of rules and nearest rules")
// 	}
// 	for i, r := range *a {
// 		n := (*nearest)[i]
// 		n.editDistance, n.rule = getNearestRule(r, list)
// 	}
// 	return nil
// }

func (c *Compare) setCtsTo() error {
	for i := range c.src.ctsInfo {
		info := &c.src.ctsInfo[i]
		if (info.from == Rule{}) {
			// mark as error
			debb("FROM is empty")
			debb(c.src.rules[i].TestName)
			debb(debugR(c.src.rules[i]))
		} else {
			info.nearest.editDistance, _ = getNearestRule(info.from, &c.dst.rules, &info.nearest.rule)
			// debb("here")
			switch c.src.status[i] {
			case FOUND:
				if info.nearest.editDistance != 0 {
					// debb("bad")
					return fmt.Errorf("setCtsTo: FOUND but nearest edit distance is nonzero")
				} else {
					// debb("good")
					info.to.URL = info.nearest.rule.URL
				}
			case NOTFOUND:
				info.to = info.nearest.rule

			default:
				// mark as error
				debb("status is invalid")
			}
		}
	}
	return nil
}

func (c *Compare) setCtsFrom(a *cmpRule) error {
	if len(c.src.rules) != len(c.src.ctsInfo) {
		return fmt.Errorf("getCTSInfo: len(*rules) != len(*info)")
	}
	for i, r := range a.rules {
		info := a.ctsInfo[i]
		if info.isValid {
			v, err := c.mem.getVersion(r.URL)
			if err != nil {
				return err
			}
			if f := v[UniqueId(r.Sha)]; f.isValid {
				a.ctsInfo[i].from = f.rule
			}
		}
	}

	// for k, v := range c.mem.versions[v2021092] {
	// 	fmt.Println(k, "value is", v)
	// }
	return nil
}

// func (c *Compare) versionMapTostring(url string) error {
// 	v, err := c.mem.getVersion(url)
// 	if err != nil {
// 		return err
// 	}

// 	for k, v := range v {
// 		fmt.Println(k, "value is", v)
// 	}
// 	return nil

// }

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
	c.mem.init()

	if err := c.getRules(c.srcPath, &c.src); err != nil {
		return nil, err
	}

	debx("dst")

	if err := c.getRules(c.dstPath, &c.dst); err != nil {
		return nil, err
	}

	sort.Sort(c.src)
	sort.Sort(c.dst)

	// printRules(c.src.rules, "src")
	// printRules(c.dst.rules, "dst")
	// debi(len(c.dst.rules))

	c.unchangedRules, c.removedRules = c.diff(c.src, c.dst, &c.src.status)
	_, c.addedRules = c.diff(c.dst, c.src, &c.dst.status)

	// debug this
	// test this
	// if cts, find the cts rule
	// set nearest rules
	// if cts -> create the CL to update
	// 		if unchanged: update version
	// 		if removed: comment out the old, write the nearest
	// 		if added is not in the nearst, add it
	// c.printMem()
	return c, nil
}

func (c *Compare) printMem() {
	for _, rules := range c.mem.rules {
		debb(debug(rules))
	}
	// fmt.Println(len(c.mem.versions))
	for _, vers := range c.mem.versions {
		for k, v := range vers {
			fmt.Println(k, "value is", v)
		}
	}
}

func (c *Compare) diff(from cmpRule, to cmpRule, status *[]Status) (matched, unMatched []Rule) {
	toMap := makeRulesMap(&to.rules)
	for _, f := range from.rules {
		var s Status = INVALID
		if value := toMap[UniqueId(f.Sha)]; value.isValid {
			s = FOUND
			matched = append(matched, f)
		} else {
			s = NOTFOUND
			unMatched = append(unMatched, f)
		}
		*status = append(*status, s)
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
		_, err := readCTSRules(path, &cmp.rules, &cmp.ctsInfo)
		if err != nil {
			return err
		}
		cmp.isCTS = true
		deby(printCtsInfo(&cmp.ctsInfo))
	} else {
		// path is a spec url or a spec file
		_, err = c.mem.addVersion(path, &cmp.rules)
		// GetSpecRules(path, &cmp.rules)

		if err != nil {
			return err
		}
		cmp.isCTS = false
	}
	debx("done")
	return nil
}

func debx(s string) {
	// fmt.Println(s)
}
func deby(s string) {
	// fmt.Println(s)
}
func debz(s string) {
	// fmt.Println(s)
}
func debz1(s string) {
	// fmt.Println(s)
}
func debz2(s string) {
	// fmt.Println(s)
}
func debz3(s string) {
	// fmt.Println(s)
}
func debz4(s string) {
	// fmt.Println(s)
}
func debb(s string) {
	fmt.Println(s)
}
func debi(i int) {
	fmt.Println(strconv.Itoa(i))
}
