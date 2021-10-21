package main

import (
	"flag"
	"fmt"
	"io/ioutil"
	"os"
	"path/filepath"
	"regexp"
	"sort"
	"strconv"
	"strings"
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
	output := flag.String("output", "", "output file")
	// oldPath := flag.String("old-path", localCtsDirectory+"/execution/builtin", "old path")
	// oldPath := flag.String("old-path", previousVersion, "old path")
	// newPath := flag.String("new-path", latestPublishedVersion, "new path")
	oldPath := flag.String("old-path", v2021092, "old path")
	newPath := flag.String("new-path", previousVersion, "new path")
	flag.Parse()

	added, removed, unchanged, drules, err := CheckDiff(*oldPath, *newPath)

	if err != nil {
		return err
	}

	result_added := strings.Join(added, "\n")
	result_removed := strings.Join(removed, "\n")
	result_unchanged := strings.Join(unchanged, "\n")
	if *output != "" {
		fmt.Println("ADDED: ")
		fmt.Println(result_added)
		fmt.Println("REMOVED: ")
		fmt.Println(result_removed)
		fmt.Println("UNCHANGED: ")
		fmt.Println(result_unchanged)
	}

	return nil
}

func getDiffRuleSlices(a, b *[]Rule) (diff, same []Rule) {
	mb := make(map[string]struct{}, len(*b))
	for _, x := range *b {
		mb[x.Sha] = struct{}{}
	}
	for _, x := range *a {
		if _, found := mb[x.Sha]; !found {
			diff = append(diff, x)
		} else {
			same = append(same, x)
		}
	}
	return diff, same
}

func getDiffStringSlices(a, b []string) (diff, same []string) {
	mb := make(map[string]struct{}, len(b))
	for _, x := range b {
		mb[x] = struct{}{}
	}
	for _, x := range a {
		if _, found := mb[x]; !found {
			diff = append(diff, x)
		} else {
			same = append(same, x)
		}
	}
	return diff, same
}

var (
	reTestName = regexp.MustCompile(`g\.test\(\'(?P<testName>.*)\'\)\n  .uniqueId`)
	reUniqueId = regexp.MustCompile(`uniqueId\(\'(?P<uniqueId>[0-9a-f]+)\'\)`)
	reSpecURL  = regexp.MustCompile(`specURL\(\'(?P<specUrl>[https:\/\/www.w3.org\/TR\/].*)\'\)`)
)

func ReadCTSDir(root string, rules *[]Rule) ([]string, error) {
	var files []string
	err := filepath.Walk(root, func(path string, info os.FileInfo, err error) error {
		files = append(files, path)
		return nil
	})
	if err != nil {
		panic(err)
	}

	allIds := []string{}
	for _, file := range files {
		foundIds := []string{}
		foundURLs := []string{}
		foundTestNames := []string{}
		isImpl := []bool{}
		if filepath.Ext(file) == ".ts" {
			buff, err := ioutil.ReadFile(file)
			if err != nil {
				return []string{}, err
			}
			content := string(buff)
			idTemplate := "$uniqueId"
			specURLTemplate := "$specUrl"
			testNameTemplate := "$testName"
			for _, submatches := range reUniqueId.FindAllStringSubmatchIndex(content, -1) {
				id := []byte{}
				id = reUniqueId.ExpandString(id, idTemplate, content, submatches)
				foundIds = append(foundIds, string(id))
				allIds = append(allIds, string(id))

				m := true

				idIndex := strings.Index(content, string(id))
				nextUnimplementedIndex := strings.Index(content[idIndex:], "\n  .unimplemented();")
				nextTestIndex := strings.Index(content[idIndex:], "\ng.test(")
				if nextUnimplementedIndex != -1 && (nextUnimplementedIndex < nextTestIndex || nextTestIndex == -1) {
					m = false
				}
				isImpl = append(isImpl, m)
			}
			for _, submatches := range reSpecURL.FindAllStringSubmatchIndex(content, -1) {
				specUrl := []byte{}
				specUrl = reSpecURL.ExpandString(specUrl, specURLTemplate, content, submatches)
				foundURLs = append(foundURLs, string(specUrl))
			}
			for _, submatches := range reTestName.FindAllStringSubmatchIndex(content, -1) {
				testName := []byte{}
				testName = reTestName.ExpandString(testName, testNameTemplate, content, submatches)
				foundTestNames = append(foundTestNames, string(testName))
			}
		}
		if len(foundIds) != len(foundURLs) || len(foundURLs) != len(foundTestNames) {
			return []string{}, fmt.Errorf("unexpected difference in length of submatches")
		}

		for i, id := range foundIds {
			rule := Rule{Sha: string(id), URL: foundURLs[i], TestName: foundTestNames[i], Keyword: file, IsImpl: isImpl[i]}
			*rules = append(*rules, rule)
		}
	}

	sortRules(*rules)
	return allIds, nil
}

func readPath(path string, rules *[]Rule) (ids []string, isCTSRepo bool, err error) {
	// path is a cts directory
	if !strings.Contains(path, "http") {
		fileInfo, err := os.Stat(path)
		if err != nil {
			return []string{}, true, err
		}

		if fileInfo.IsDir() {
			ids, err = ReadCTSDir(path, rules)
			if err != nil {
				return []string{}, true, err
			}
			return ids, true, nil
		}
	}

	// path is a spec url or a spec file
	specRules, err := GetRules(path)
	if err != nil {
		return []string{}, false, err
	}
	for _, r := range specRules {
		ids = append(ids, r.Sha)
		*rules = append(*rules, r)
	}
	return ids, false, nil
}

func GetRules(path string) ([]Rule, error) {
	// if len(args) == 0 {
	// 	return []Rule{}, fmt.Errorf("cannot get rules from empty arg")
	// }
	// if filepath.Ext(args[0]) == ".ts" {
	// 	return getCtsIds(args)
	// } else {
	// empty maps
	for t := range testNamesSet {
		delete(testNamesSet, t)
	}
	for s := range sha1sSet {
		delete(sha1sSet, s)
	}
	// Parse spec
	spec, err := ParseSpec([]string{path})
	if err != nil {
		return nil, err
	}

	parser, err := Parse(spec)
	if err != nil {
		return nil, err
	}
	sortRules(*&parser.rules)
	return parser.rules, nil
	// }
}

func sortRules(rules []Rule) {
	sort.SliceStable(rules, func(i, j int) bool {
		str := []string{rules[i].Sha, rules[j].Sha}
		sort.Strings(str)
		return str[0] == rules[i].Sha
	})
}

// debug concatnate rule slice to and makes two string output
// txt is a human readable string
// tsv is a tab saparated string
func debug(rules []Rule) (txt, tsv string) {
	txtLines := []string{}
	tsvLines := []string{"Number\tUniqueId\tSection\tURL\tDescription\tProposed Test Name\tkeyword"}
	for _, r := range rules {
		m := "NO"
		if r.IsImpl {
			m = "YES"
		}
		txtLines = append(txtLines, strings.Join([]string{
			"testName: 		" + r.TestName,
			"UniqueId: 		" + r.Sha,
			"specURL:		" + r.URL,
			"IsImplemented:	" + m,
			"ctsFile:		" + r.Keyword,
			r.Description,
			"*NEARST:",
			"*nearstRule.testName: " + r.nearest.name,
			"*nearstRule.uniqueId: " + r.nearest.uniqueId,
			"*nearstRule.Index:    " + strconv.Itoa(r.nearest.index),
			"*nearstRule.desc:     " + r.nearest.desc + "\n",
		}, "\n"))
	}
	txt = strings.Join(txtLines, "\n")
	tsv = strings.Join(tsvLines, "\n")
	return txt, tsv
}

func printRules(rules []Rule, title string) {
	txt, _ := debug(rules)
	dash := strings.Repeat("-", 20)
	fmt.Println(dash + title + dash + "\n" + txt)
}

type closest struct {
	editDistance int
	rule         *Rule
}
type cts struct {
	isValid       bool   // true if this rule is read from the cts repo
	isImplemented bool   // true if this rule is implemented
	specRul       *Rule  // a rule read from src.specURL that has the same r.uniqueId
	ctsFile       string // full path to the .*.spec.ts file this rule is read from
}

// type cmp is a strcut for storing info gathered on each rule in <src> and <dst>
// <src> and <dst> are interchangable in comments
type cmp struct {
	r           *Rule   // a rule read form <src>
	closest     closest // info of the rule in <dst> that its description has the least edit distance from r.Description
	ctsInfo     cts     // CTS related info. Populated only if r is read from a cts repo
	needsUpdate bool    // true if there is no rule in <dst> with the same uniqueId as r.uniqueId
	// update      *Rule   // the rule that should replace src in the updated version
}

var (
	// maps a spec version to a map of the rules in that version
	parsedVersions = make(map[string]rulesMap)
	rulesMap       = make(map[Rule]bool)
)

func getSpecURLVersion(url string) (path, version, section string, err error) {
	return path, version, section, nil
}

func makeDiffRules(src []Rule, dst []Rule, drules *[]dRule) error {
	for _, r := range src {

		ddd := dRule{}
		path, version, _, err := getSpecURLVersion(r.URL)
		if err != nil {
			return fmt.Errorf("rule " + r.Sha + "has an invalid specURL " + r.URL)
		}
		if parsedVersions[version] != nil {
			parsedVersions[version], err = GetRules(path)
			if err != nil {
				return err
			}

			if parsedVersion := parsedVersions[version]; parsedVersion != nil {
				if origSpecRule := parsedVersion[r.Sha]; origSpecRule != nil {
					ddd.specRule = origSpecRule
				}
			}
			return fmt.Errorf("spec version not found")
		}

		ddd.editDistance, ddd.nearestRule = nearstRule(ddd.specRule, dst)
		*result = append(*result, s)

		drules = append(drules, dRule{isImpl: r.IsImpl, isCTS: true, t: &r, specRule: origSpecRule})
	}
	return nil
}

func CheckDiff(old, new string) (added, removed, unchanged []string, drules []dRule, err error) {
	oldRules := []Rule{}
	oldIDs, isCTSRepoOld, err := readPath(old, &oldRules)
	if err != nil {
		return []string{}, []string{}, []string{}, nil, err
	}

	newRules := []Rule{}
	newIDs, isCTSRepoN, err := readPath(new, &newRules)
	if err != nil {
		return []string{}, []string{}, []string{}, nil, err
	}

	//Rules
	sortRules(oldRules)
	// printRules(oldRules, "OLD RULES")
	sortRules(newRules)
	// printRules(newRules, "NEW RULES")
	addedRules, _ := getDiffRuleSlices(&newRules, &oldRules)
	removedRules, unchangedRules := getDiffRuleSlices(&oldRules, &newRules)
	// drule := []dRule{}
	if isCTSRepoOld {

	}
	withNearestRemovedRules := []Rule{}
	setNearestRule(&removedRules, addedRules, &withNearestRemovedRules)
	printRules(withNearestRemovedRules, "NEAREST REMOVED RULES")
	printRules(removedRules, "REMOVED RULES")
	printRules(addedRules, "ADDED RULES")
	printRules(unchangedRules, "UNCHANGED RULES")

	//IDs
	sort.Strings(oldIDs)
	sort.Strings(newIDs)
	// added, _ = getDiffStringSlices(newIDs, oldIDs)
	// removed, unchanged = getDiffStringSlices(oldIDs, newIDs)
	// fmt.Println("ID:")
	// fmt.Println(oldIDs)
	// fmt.Println(newIDs)
	// fmt.Println(added)
	// fmt.Println(removed)
	// fmt.Println(unchanged)
	return added, removed, unchanged, drules, nil
}

// g.test('testName')
//   .uniqueId('uniqueId')
//   .specURL('specURL')
//   .desc(`desc`)
//   .params(u => <...>)
//   .fn(<...>);

// g.test(<name>)
//   .uniqueId(<unique-id>)
//   .specURL(<url>)
//   .desc(<description>)
//   .params(u => <...>)
//   .unimplemented();

func GetCtsIds(files []string) ([]string, error) {
	buff, err := ioutil.ReadFile(files[0])
	if err != nil {
		return []string{}, err
	}
	content := string(buff)
	// fmt.Println(content)

	foundIds := []string{}
	foundURLs := []string{}
	idTemplate := "$uniqueId"
	specURLTemplate := "$specUrl"
	for _, submatches := range reUniqueId.FindAllStringSubmatchIndex(content, -1) {
		id := []byte{}
		id = reUniqueId.ExpandString(id, idTemplate, content, submatches)
		foundIds = append(foundIds, string(id))
	}
	for _, submatches := range reSpecURL.FindAllStringSubmatchIndex(content, -1) {
		specUrl := []byte{}
		specUrl = reSpecURL.ExpandString(specUrl, specURLTemplate, content, submatches)
		foundURLs = append(foundURLs, string(specUrl))
	}

	fmt.Println(foundIds)
	fmt.Println(foundURLs)

	return foundIds, nil
}

func setNearestRule(src *[]Rule, dst []Rule, result *[]Rule) {
	for _, s := range *src {
		s.nearest = nearstRule(s, dst)
		// fmt.Println(s.nearest.desc)
		*result = append(*result, s)
	}
}
