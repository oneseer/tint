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

package lut

import (
	"reflect"
	"sort"
)

// Storage holds a sequential list of comparable items
type Storage interface {
	// Get returns the element a the index i
	Get(i int) interface{}
	// Copy copies the elements at [dst..dst+count) to [src..src+count)
	Copy(dst, src, count int)
	// Reduces the size of the storage to count elements
	Resize(count int)
}

// SliceStorage returns a Storage that wraps a slice pointer
func SliceStorage(s interface{}) Storage {
	ptr := reflect.ValueOf(s)
	if ptr.Kind() != reflect.Ptr || ptr.Elem().Kind() != reflect.Slice {

	}
	return sliceStorage{ptr.Elem()}
}

type sliceStorage struct{ v reflect.Value }

func (s sliceStorage) Get(i int) interface{} {
	return s.v.Index(i).Interface()
}
func (s sliceStorage) Copy(dst, src, count int) {
	reflect.Copy(s.v.Slice(dst, dst+count), s.v.Slice(src, src+count))
}
func (s sliceStorage) Resize(count int) {
	new := reflect.MakeSlice(s.v.Type(), count, count)
	reflect.Copy(new, s.v)
	s.v.Set(new)
}

// Compressor compacts lookup tables
type Compressor interface {
	AddSequence(offset, count int) *int
	Compact()
}

// NewCompressor returns a new look up table compressor
func NewCompressor(storage Storage) Compressor {
	return &compressor{storage: storage}
}

type span struct {
	offset, count int
}

type sequence struct {
	offset *int
	count  int
}

type compressor struct {
	storage     Storage
	sequences   []sequence
	storageSize int
}

func (t *compressor) AddSequence(offset, count int) *int {
	handle := &offset
	t.sequences = append(t.sequences, sequence{
		handle, count,
	})
	if end := offset + count; end > t.storageSize {
		t.storageSize = end
	}
	return handle
}

func (t compressor) Compact() {
	srcIDs := t.itemIDs()
	dstIDs := make([]int32, len(srcIDs))

	// Grow the storage so that we have room to shuffle things around without
	// collisions
	t.storage.Resize(t.storageSize * 2)
	t.storage.Copy(t.storageSize, 0, t.storageSize)
	srcBase := t.storageSize

	// Sort all the sequences by length, with the largest first
	sort.Slice(t.sequences, func(i, j int) bool {
		return t.sequences[i].count > t.sequences[j].count
	})

	// unplaced is the list of sequences that have not yet been placed
	unplaced := make([]sequence, len(t.sequences))
	copy(unplaced, t.sequences)

	// placed is the list of sequences that have been placed
	placed := make([]sequence, 0, len(t.sequences))

	newSize := 0

	remove := func(i int) {
		placed = append(placed, unplaced[i])
		if i > 0 {
			if i < len(unplaced)-1 {
				copy(unplaced[i:], unplaced[i+1:])
			}
			unplaced = unplaced[:len(unplaced)-1]
		} else {
			unplaced = unplaced[1:]
		}
	}

	cp := func(dst, src, cnt int) {
		t.storage.Copy(dst, srcBase+src, cnt)
		copy(dstIDs[dst:dst+cnt], srcIDs[src:src+cnt])
	}

	type match struct {
		dst int
		src sequence
		len int
		idx int
	}

	for len(unplaced) > 0 {
		// Place the next largest, unplaced sequence at the end of the new list
		cp(newSize, *unplaced[0].offset, unplaced[0].count)
		*unplaced[0].offset = newSize
		newSize += unplaced[0].count
		remove(0)

		for true {
			// Update the links for all sequential spans in placed
			best := match{}
			for i := 0; i < len(unplaced); i++ {
				seq := unplaced[i]

				for shift := -seq.count + 1; shift < newSize; shift++ {
					dstS := max(shift, 0)
					dstE := min(shift+seq.count, newSize)
					count := dstE - dstS
					srcS := *seq.offset - min(shift, 0)
					srcE := srcS + count

					if best.len < count {
						if equal(srcIDs[srcS:srcE], dstIDs[dstS:dstE]) {
							best = match{shift, seq, count, i}
						}
					}
				}
			}

			if best.src.offset == nil {
				break
			}

			if best.dst < 0 {
				// We need to insert at the front. Time to shuffle everything
				n := -best.dst
				t.storage.Copy(n, 0, newSize)
				copy(dstIDs[n:n+newSize], dstIDs)
				newSize += n
				best.dst = 0
				for _, p := range placed {
					*p.offset += n
				}
			}
			cp(best.dst, *best.src.offset, best.src.count)
			newSize = max(newSize, best.dst+best.src.count)
			*best.src.offset = best.dst
			remove(best.idx)

			continue
		}
	}

	t.storage.Resize(newSize)
}

func max(a, b int) int {
	if a < b {
		return b
	}
	return a
}

func min(a, b int) int {
	if a > b {
		return b
	}
	return a
}

func equal(a, b []int32) bool {
	for i, v := range a {
		if b[i] != v {
			return false
		}
	}
	return true
}

// Generate a set of identifiers for all the unique items in storage
func (t compressor) itemIDs() []int32 {
	keys := make([]int32, t.storageSize)
	dataToKey := map[interface{}]int32{}
	for i := 0; i < t.storageSize; i++ {
		data := t.storage.Get(i)
		key, found := dataToKey[data]
		if !found {
			key = int32(len(dataToKey))
			dataToKey[data] = key
		}
		keys[i] = key
	}
	return keys
}
