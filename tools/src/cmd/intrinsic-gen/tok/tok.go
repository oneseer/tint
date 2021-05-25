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

package tok

import "fmt"

// Kind is an enumerator of token kinds
type Kind string

// Token enumerator types
const (
	InvalidToken Kind = "<invalid>"
	Identifier   Kind = "ident"
	Integer      Kind = "integer"
	Match        Kind = "match"
	Function     Kind = "fn"
	Type         Kind = "type"
	Enum         Kind = "enum"
	Colon        Kind = ":"
	Comma        Kind = ","
	Lt           Kind = "<"
	Gt           Kind = ">"
	Lbrace       Kind = "{"
	Rbrace       Kind = "}"
	Lbrack       Kind = "["
	Rbrack       Kind = "]"
	Lparen       Kind = "("
	Rparen       Kind = ")"
	Or           Kind = "|"
	Arrow        Kind = "->"
)

// Invalid represents an invalid token
var Invalid = Token{Kind: InvalidToken}

// Location describes a rune location in the source code
type Location struct {
	// 1-based line index
	Line int
	// 1-based column index
	Column int
	// 0-based rune index
	Rune int
	// Optional file path
	Filepath string
}

func (l Location) String() string {
	if l.Filepath != "" {
		return fmt.Sprintf("%v:%v:%v", l.Filepath, l.Line, l.Column)
	}
	return fmt.Sprintf("%v:%v", l.Line, l.Column)
}

// Source describes a start and end range in the source code
type Source struct {
	S, E Location
}

func (s Source) String() string {
	return fmt.Sprintf("%v", s.S)
}

// Token describes a parsed token
type Token struct {
	Kind   Kind
	Runes  []rune
	Source Source
}

func (t Token) String() string {
	return fmt.Sprintf("[%v %v %v]", t.Source, t.Kind, string(t.Runes))
}
