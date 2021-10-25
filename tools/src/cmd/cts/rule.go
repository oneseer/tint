package main

import (
	"fmt"
	"sort"
	"strings"
)

// Holds all the information about a wgsl rule
type Rule struct {
	Number      int    // The index of this obj in an array of 'rules'
	Section     int    // The section this rule belongs to
	SubSection  string // The section this rule belongs to
	URL         string // The section's URL of this rule
	Description string // The rule's description
	TestName    string // The suggested test name to use when writing CTS
	Keyword     string // The keyword eg. MUST, ALGORITHM, ..., ie. Indicating why the rule is added
	Sha         string
}

type closest struct {
	editDistance int
	rule         *Rule
}

type RuleMap map[UniqueId]*Rule

func sortRules(rules []Rule) {
	sort.SliceStable(rules, func(i, j int) bool {
		str := []string{rules[i].Sha, rules[j].Sha}
		sort.Strings(str)
		return str[0] == rules[i].Sha
	})
}

func GetSpecRules(path string, rules *[]Rule) error {
	for t := range testNamesSet {
		delete(testNamesSet, t)
	}
	for s := range sha1sSet {
		delete(sha1sSet, s)
	}
	// Parse spec
	spec, err := ParseSpec([]string{path})
	if err != nil {
		return err
	}

	parser, err := Parse(spec)
	if err != nil {
		return err
	}
	for _, r := range parser.rules {
		*rules = append(*rules, r)
	}
	return nil
}

func printRules(rules []Rule, title string) {
	txt, _ := debug(rules)
	dash := strings.Repeat("-", 20)
	fmt.Println(dash + title + dash + "\n" + txt)
}

func makeRulesMap(rules *[]Rule) RuleMap {
	result := make(RuleMap, len(*rules))
	for _, x := range *rules {
		result[UniqueId(x.Sha)] = &x
	}
	return result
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

// func (c *Compare) d(a, b *[]Rule) (diff, same []Rule) {
// 	mb := make(map[string]struct{}, len(*b))
// 	for _, x := range *b {
// 		mb[x.Sha] = struct{}{}
// 	}
// 	for _, x := range *a {
// 		if _, found := mb[x.Sha]; !found {
// 			diff = append(diff, x)
// 		} else {
// 			same = append(same, x)
// 		}
// 	}
// 	return diff, same
// }

// debug concatnate rule slice to and makes two string output
// txt is a human readable string
// tsv is a tab saparated string
func debug(rules []Rule) (txt, tsv string) {
	txtLines := []string{}
	tsvLines := []string{"Number\tUniqueId\tSection\tURL\tDescription\tProposed Test Name\tkeyword"}
	for _, r := range rules {
		txtLines = append(txtLines, strings.Join([]string{
			"testName: 		" + r.TestName,
			"UniqueId: 		" + r.Sha,
			"specURL:		" + r.URL,
			r.Description,
			// "*NEARST:",
			// "*nearstRule.testName: " + r.nearest.name,
			// "*nearstRule.uniqueId: " + r.nearest.uniqueId,
			// "*nearstRule.Index:    " + strconv.Itoa(r.nearest.index),
			// "*nearstRule.desc:     " + r.nearest.desc + "\n",
		}, "\n"))
	}
	txt = strings.Join(txtLines, "\n")
	tsv = strings.Join(tsvLines, "\n")
	return txt, tsv
}

func printRulesP(rules []*Rule, title string) {
	txt, _ := debugP(rules)
	dash := strings.Repeat("-", 20)
	fmt.Println(dash + title + dash + "\n" + txt)
}

// debug concatnate rule slice to and makes two string output
// txt is a human readable string
// tsv is a tab saparated string
func debugP(rules []*Rule) (txt, tsv string) {
	txtLines := []string{}
	tsvLines := []string{"Number\tUniqueId\tSection\tURL\tDescription\tProposed Test Name\tkeyword"}
	for _, r := range rules {
		if r == nil {
			return "", ""
		}
		txtLines = append(txtLines, strings.Join([]string{
			"testName: 		" + r.TestName,
			"UniqueId: 		" + r.Sha,
			"specURL:		" + r.URL,
			r.Description,
			// "*NEARST:",
			// "*nearstRule.testName: " + r.nearest.name,
			// "*nearstRule.uniqueId: " + r.nearest.uniqueId,
			// "*nearstRule.Index:    " + strconv.Itoa(r.nearest.index),
			// "*nearstRule.desc:     " + r.nearest.desc + "\n",
		}, "\n"))
	}
	txt = strings.Join(txtLines, "\n")
	tsv = strings.Join(tsvLines, "\n")
	return txt, tsv
}

func getNearestRule(r Rule, rules *[]Rule) (editDistance int, n *Rule) {
	l := Rule{}
	for _, l = range *rules {
		dis := levenshtein([]rune(l.Description), []rune(r.Description))

		// out += fmt.Sprintf("Distance between %v and %v: %d\n", l, "abs", dis)
		if dis < editDistance || editDistance == -1 {
			editDistance = dis
		}
	}
	return editDistance, &l
}
