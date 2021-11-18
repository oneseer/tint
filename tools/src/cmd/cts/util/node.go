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
	"strings"

	"golang.org/x/net/html"
)

type Node html.Node

// getID returns the id of the section this node belongs to
func (node *Node) getID() (id string) {
	id = node.GetAttr("id")
	// iterate p over node's parent, grandparent, ...
	for parent := node; id == "" && parent != nil; parent = (*Node)(parent.Parent) {
		// iterate sp over p's prev siblings
		for sp := (*Node)(parent); sp != nil; sp = (*Node)(sp.PrevSibling) {
			if valid, id := sp.hasValidId(); valid {
				return id
			}
		}
	}
	return ""
}

// hasValidId returns a bool and the "id" attribute of "node"
// the returned boolean is true if the node id does not contain "issue-" or "example-"
// as they are not going to be a part of the final spec
func (node *Node) hasValidId() (valid bool, id string) {
	id = node.GetAttr("id")
	valid = (id != "" && !strings.Contains(id, "issue-") && !strings.Contains(id, "example-"))
	return valid, id
}

// GetText for each node and its children in BFS manner:
// 1. appends the 'Data' field to 'sb'.
// 2. appends the node to 'visitedNodes'
// if a rules gets created with this description,
//   the caller will mark visitedNodes to avoid visiting them again.
func (node *Node) GetText(sb *strings.Builder, visitedNodes *[]*Node) {
	if node.Type == html.TextNode {
		sb.WriteString(node.Data)
		*visitedNodes = append(*visitedNodes, node)

	}

	for child := (*Node)(node.FirstChild); child != nil; child = (*Node)(child.NextSibling) {
		child.GetText(sb, visitedNodes)
		*visitedNodes = append(*visitedNodes, node)
	}
}

// HasClass returns true if node has the "class" attribute.
func (node *Node) HasClass(class string) bool {
	for _, attr := range node.Attr {
		if attr.Key == "class" {
			classes := strings.Split(attr.Val, " ")
			for _, c := range classes {
				if c == class {
					return true
				}
			}
		}
	}
	return false
}

// GetData builds the rule's description from the HTML node's data and all of its siblings.
// the node data is a usually a partial sentence, so GetData builds the description from
// the node's data and all it's siblings to get a full context of a rule's description.
func (node *Node) GetData(visitedNodes *[]*Node) string {
	sb := strings.Builder{}
	var n *Node
	if node.Parent != nil {
		for n = (*Node)(node.Parent.FirstChild); n != nil; n = (*Node)(n.NextSibling) {
			n.GetText(&sb, visitedNodes)
		}
	} else {
		n.GetText(&sb, visitedNodes)
	}
	return sb.String()
}

// getSiblingSection return the section of this node's siblings
// iterates over all siblings and return the first one it can determine
func (node *Node) getSiblingSection() string {
	for sp := node; sp != nil; sp = (*Node)(sp.PrevSibling) {
		section := sp.GetAttr("data-level")
		if section != "" {
			return section
		}
	}
	return ""
}

// GetAttr scans attributes of a node and returns the value of attribute 'key'
// if 'node' doesn't have attribute 'key' returns ""
func (node *Node) GetAttr(key string) string {
	for _, attr := range node.Attr {
		if attr.Key == key {
			return attr.Val
		}
	}
	return ""
}

// IsValid returns true if 'n' or one it's siblings has a non-empty "data-level" filed
// otherwise return false. As this node is invalid ie. does not belong to a section in WGSL spec.
func (n *Node) HasSection() (isValid bool, attr string) {
	attr = n.GetAttr("data-level")
	for p := n; attr == "" && p != nil; p = (*Node)(p.Parent) {
		attr = p.getSiblingSection()
	}
	return attr != "", attr
}
