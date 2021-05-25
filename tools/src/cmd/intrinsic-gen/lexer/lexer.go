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

package lexer

import (
	"fmt"
	"unicode"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/tok"
)

// Lex produces a list of tokens for the given source code
func Lex(src []rune, filepath string) ([]tok.Token, error) {
	l := lexer{tok.Location{1, 1, 0, filepath}, src, []tok.Token{}}
	if err := l.lex(); err != nil {
		return nil, err
	}
	return l.tokens, nil
}

type lexer struct {
	loc    tok.Location
	runes  []rune
	tokens []tok.Token
}

func (l *lexer) lex() error {
	for len(l.runes) > 0 {
		r := l.runes[0]
		switch r {
		case ' ', '\t':
			l.loc.Column++
			l.runes = l.runes[1:]
		case '\n':
			l.loc.Line++
			l.loc.Column = 1
			l.runes = l.runes[1:]
		case '<':
			l.tok(1, tok.Lt)
		case '>':
			l.tok(1, tok.Gt)
		case '(':
			l.tok(1, tok.Lparen)
		case ')':
			l.tok(1, tok.Rparen)
		case '{':
			l.tok(1, tok.Lbrace)
		case '}':
			l.tok(1, tok.Rbrace)
		case ':':
			l.tok(1, tok.Colon)
		case ',':
			l.tok(1, tok.Comma)
		case '|':
			l.tok(1, tok.Or)
		default:
			switch {
			case r == '/' && l.peek(1) == '/':
				l.runes = l.runes[2:]
				for len(l.runes) > 0 && l.runes[0] != '\n' {
					l.runes = l.runes[1:]
				}
			case r == '"':
				// Skip opening quote
				l.runes = l.runes[1:]
				l.loc.Rune++
				l.loc.Column++

				n := 0
				endFound := false

			loop:
				for n < len(l.runes) {
					switch l.runes[n] {
					case '"':
						endFound = true
						break loop
					case '\n':
						break loop
					default:
						n++
					}
				}

				if !endFound {
					return fmt.Errorf("%v unterminated string", l.loc)
				}

				l.tok(n, tok.String)

				// Skip closing quote
				l.runes = l.runes[1:]
				l.loc.Rune++
				l.loc.Column++

			case l.match("[[", tok.Ldeco):
			case l.match("]]", tok.Rdeco):
			case l.match("->", tok.Arrow):
			case l.match("fn", tok.Function):
			case l.match("enum", tok.Enum):
			case l.match("type", tok.Type):
			case l.match("match", tok.Match):
			case unicode.IsLetter(r):
				n := 1
				for ; isAlphaNumericOrUnderscore(l.peek(n)); n++ {
				}
				l.tok(n, tok.Identifier)
			case unicode.IsNumber(r):
				n := 1
				for ; unicode.IsNumber(l.peek(n)); n++ {
				}
				l.tok(n, tok.Integer)
			default:
				return fmt.Errorf("%v: unexpected '%v'", l.loc, string(l.runes[0]))
			}
		}

	}
	return nil
}

func (l *lexer) peek(i int) rune {
	if len(l.runes) <= i {
		return 0
	}
	return l.runes[i]
}

func (l *lexer) tok(n int, k tok.Kind) {
	start := l.loc
	l.loc.Column += n
	l.loc.Rune += n
	end := l.loc

	src := tok.Source{S: start, E: end}
	l.tokens = append(l.tokens, tok.Token{Kind: k, Source: src, Runes: l.runes[:n]})
	l.runes = l.runes[n:]
}

func (l *lexer) match(s string, kind tok.Kind) bool {
	runes := []rune(s)
	if len(l.runes) < len(runes) {
		return false
	}
	for i, r := range runes {
		if l.runes[i] != r {
			return false
		}
	}
	l.tok(len(runes), kind)
	return true
}

func isAlphaNumericOrUnderscore(r rune) bool {
	return r == '_' || unicode.IsLetter(r) || unicode.IsNumber(r)
}
