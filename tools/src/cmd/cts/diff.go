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

func DiffRun() error {
	// output := flag.String("output", "", "output file")
	oldPath := flag.String("old-path", localCtsDirectory+"/execution/builtin", "old path")
	newPath := flag.String("new-path", previousVersion, "new path")
	flag.Parse()

	diff, err := getDiff(*oldPath, *newPath)
	if err != nil {
		return err
	}

	if diff.src.isCTS && !diff.dst.isCTS {
		if len(diff.src.rules) != len(diff.src.ctsInfo) {
			return fmt.Errorf("expected equal length")
		}
		if err := diff.setCtsFrom(&diff.src); err != nil {
			return err
		}
		diff.setCtsTo()
	}

	result(diff)
	return err
}

func result(diff *Compare) {
	fmt.Println("removed: " + strconv.Itoa(len(diff.removedRules)))
	fmt.Println("added: " + strconv.Itoa(len(diff.addedRules)))
	fmt.Println("unchanged: " + strconv.Itoa(len(diff.unchangedRules)))

	debx(printCtsInfoWithStatus(&diff.src.ctsInfo, &diff.src.status))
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
	FOUND    Status = 1
	INVALID  Status = -2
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

func (c *Compare) setCtsTo() error {
	for i := range c.src.ctsInfo {
		info := &c.src.ctsInfo[i]
		if (info.from == Rule{}) {
			// mark as error
			debx("FROM is empty")
			debx(c.src.rules[i].TestName)
			debx(debugR(c.src.rules[i]))
		} else {
			info.nearest.editDistance, _ = getNearestRule(info.from, &c.dst.rules, &info.nearest.rule)
			switch c.src.status[i] {
			case FOUND:
				if info.nearest.editDistance != 0 {
					return fmt.Errorf("setCtsTo: FOUND but nearest edit distance is nonzero")
				} else {
					info.to.URL = info.nearest.rule.URL
				}
			case NOTFOUND:
				info.to = info.nearest.rule

			default:
				// mark as error
				debx("status is invalid")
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

	return nil
}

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
	if err := c.getRules(c.dstPath, &c.dst); err != nil {
		return nil, err
	}

	sort.Sort(c.src)
	sort.Sort(c.dst)

	c.unchangedRules, c.removedRules = c.diff(c.src, c.dst, &c.src.status)
	_, c.addedRules = c.diff(c.dst, c.src, &c.dst.status)

	return c, nil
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
	isCTS, err := isCTS(path)
	if err != nil {
		return err
	}

	if isCTS {
		if err := readCTSRules(path, &cmp.rules, &cmp.ctsInfo); err != nil {
			return err
		}
		cmp.isCTS = true
	} else {
		// path is a spec url or a spec file
		_, err = c.mem.addVersion(path, &cmp.rules)

		if err != nil {
			return err
		}
		cmp.isCTS = false
	}
	return nil
}

func debi(s int) {
	fmt.Println(strconv.Itoa(s))
}

func debx(s string) {
	fmt.Println(s)
}
