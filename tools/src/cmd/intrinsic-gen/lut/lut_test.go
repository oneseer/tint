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

package lut_test

import (
	"reflect"
	"testing"

	"dawn.googlesource.com/tint/tools/src/cmd/intrinsic-gen/lut"
)

type LUT struct {
	Runes      []rune
	Compressor lut.Compressor
}

func (l *LUT) Get(i int) interface{} { return l.Runes[i] }
func (l *LUT) Copy(dst, src, count int) {
	// fmt.Printf("Copy(dst: %v, src: %v, count: %v): '%v'\n", dst, src, count, string(l.Runes[src:src+count]))
	// fmt.Printf("was:\n  %v\n", string(l.Runes))
	copy(l.Runes[dst:dst+count], l.Runes[src:src+count])
	// fmt.Printf("now:\n  %v\n", string(l.Runes))
	// fmt.Println()
}
func (l *LUT) Resize(count int) {
	if count < len(l.Runes) {
		l.Runes = l.Runes[:count]
	} else {
		new := make([]rune, count)
		copy(new, l.Runes)
		l.Runes = new
	}
}
func (l *LUT) Add(s string) *int {
	runes := []rune(s)
	offset := l.Compressor.AddSequence(len(l.Runes), len(runes))
	l.Runes = append(l.Runes, runes...)
	return offset
}

func TestCompactWithFragments(t *testing.T) {
	l := LUT{}
	l.Compressor = lut.NewCompressor(&l)

	indicies := []*int{
		l.Add("the life in your"),
		l.Add("in your life that count"),
		l.Add("In the end,"),
		l.Add("the life in"),
		l.Add("count. It's the"),
		l.Add("years"),
		l.Add("in your years."),
		l.Add("it's not the years in"),
		l.Add("not the years"),
		l.Add("not the years in your"),
		l.Add("end, it's"),
	}

	l.Compressor.Compact()

	expect := "In the end, it's not the years in your life that count. It's the life in your years."
	got := string(l.Runes)
	if got != expect {
		t.Errorf("Compact result was not as expected\nExpected: '%v'\nGot:      '%v'", expect, got)
	}

	expectedIndices := []int{
		61, //                                                              the life in your
		31, //                                in your life that count
		0,  // In the end,
		61, //                                                              the life in
		49, //                                                  count. It's the
		25, //                          years
		70, //                                                                       in your years.
		12, //             it's not the years in
		17, //                  not the years
		17, //                  not the years in your
		7,  //        end, it's
	}
	for i, p := range indicies {
		if expected, got := expectedIndices[i], *p; expected != got {
			t.Errorf("Index %v was not expected. Expected %v, got %v", i, expected, got)
		}
	}
}

func TestCompactWithFragmentsUsingSliceStorage(t *testing.T) {
	runes := []rune{}
	compressor := lut.NewCompressor(lut.SliceStorage(&runes))

	add := func(s string) *int {
		r := []rune(s)
		ptr := compressor.AddSequence(len(runes), len(r))
		runes = append(runes, r...)
		return ptr
	}

	indicies := []*int{
		add("the life in your"),
		add("in your life that count"),
		add("In the end,"),
		add("the life in"),
		add("count. It's the"),
		add("years"),
		add("in your years."),
		add("it's not the years in"),
		add("not the years"),
		add("not the years in your"),
		add("end, it's"),
	}

	compressor.Compact()

	expect := "In the end, it's not the years in your life that count. It's the life in your years."
	got := string(runes)
	if got != expect {
		t.Errorf("Compact result was not as expected\nExpected: '%v'\nGot:      '%v'", expect, got)
	}
	expectedIndices := []int{
		61, //                                                              the life in your
		31, //                                in your life that count
		0,  // In the end,
		61, //                                                              the life in
		49, //                                                  count. It's the
		25, //                          years
		70, //                                                                       in your years.
		12, //             it's not the years in
		17, //                  not the years
		17, //                  not the years in your
		7,  //        end, it's
	}
	for i, p := range indicies {
		if expected, got := expectedIndices[i], *p; expected != got {
			t.Errorf("Index %v was not expected. Expected %v, got %v", i, expected, got)
		}
	}
}
func TestSliceStorage(t *testing.T) {
	slice := []int{}

	ss := lut.SliceStorage(&slice)

	// Grow
	ss.Resize(10)
	if len(slice) != 10 {
		t.Errorf("len(slice) after Resize(10) is %v", len(slice))
	}

	// Shrink
	ss.Resize(5)
	if len(slice) != 5 {
		t.Errorf("len(slice) after Resize(5) is %v", len(slice))
	}

	// Copy
	slice[1] = 10
	slice[2] = 20
	if !reflect.DeepEqual(slice, []int{0, 10, 20, 0, 0}) {
		t.Errorf("initial conditions for copy are invalid: %v", slice)
	}

	ss.Copy(3, 1, 2)
	if !reflect.DeepEqual(slice, []int{0, 10, 20, 10, 20}) {
		t.Errorf("Copy() did not give expected slice value: %v", slice)
	}

	// Get
	if n := ss.Get(0); n != 0 {
		t.Errorf("Get(0): %v", n)
	}
	if n := ss.Get(1); n != 10 {
		t.Errorf("Get(1): %v", n)
	}
	if n := ss.Get(2); n != 20 {
		t.Errorf("Get(2): %v", n)
	}
	if n := ss.Get(3); n != 10 {
		t.Errorf("Get(3): %v", n)
	}
	if n := ss.Get(4); n != 20 {
		t.Errorf("Get(4): %v", n)
	}
}
