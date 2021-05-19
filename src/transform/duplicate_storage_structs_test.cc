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

#include "src/transform/duplicate_storage_structs.h"

#include "src/transform/test_helper.h"
namespace tint {
namespace transform {
namespace {

using DuplicateStorageStructsTransformTest = TransformTest;

TEST_F(DuplicateStorageStructsTransformTest, Simple) {
  auto* src = R"(
[[block]]
  struct S {
  a : f32;
};

[[group(0), binding(0)]] var<storage> r : [[access(read)]] S;
[[group(0), binding(1)]] var<storage> w : [[access(write)]] S;

[[stage(compute)]]
  fn main() {
}
)";

  auto* expect = R"(
[[block]]
struct S_1 {
  a : f32;
};

[[block]]
struct S_2 {
  a : f32;
};

[[group(0), binding(0)]] var<storage> r : [[access(read)]] S_1;

[[group(0), binding(1)]] var<storage> w : [[access(write)]] S_2;

[[stage(compute)]]
fn main() {
}
)";

  auto got = Run<DuplicateStorageStructs>(src);
  EXPECT_EQ(expect, str(got));
}

TEST_F(DuplicateStorageStructsTransformTest, MultipleStorageStructs) {
  auto* src = R"(
[[block]]
  struct S1 {
  a : f32;
};

[[block]]
  struct S2 {
  a : i32;
};

[[group(0), binding(0)]] var<storage> r1 : [[access(read)]] S1;
[[group(0), binding(1)]] var<storage> w1 : [[access(write)]] S1;

[[group(0), binding(2)]] var<storage> r2 : [[access(read)]] S2;
[[group(0), binding(3)]] var<storage> w2 : [[access(write)]] S2;

[[stage(compute)]]
  fn main() {
}
)";

  auto* expect = R"(
[[block]]
struct S1_1 {
  a : f32;
};

[[block]]
struct S1_2 {
  a : f32;
};

[[block]]
struct S2_1 {
  a : i32;
};

[[block]]
struct S2_2 {
  a : i32;
};

[[group(0), binding(0)]] var<storage> r1 : [[access(read)]] S1_1;

[[group(0), binding(1)]] var<storage> w1 : [[access(write)]] S1_2;

[[group(0), binding(2)]] var<storage> r2 : [[access(read)]] S2_1;

[[group(0), binding(3)]] var<storage> w2 : [[access(write)]] S2_2;

[[stage(compute)]]
fn main() {
}
)";

  auto got = Run<DuplicateStorageStructs>(src);
  EXPECT_EQ(expect, str(got));
}

TEST_F(DuplicateStorageStructsTransformTest, MultipleStorageVariables) {
  auto* src = R"(
[[block]]
  struct S {
  a : f32;
};

[[group(0), binding(0)]] var<storage> r1 : [[access(read)]] S;
[[group(0), binding(1)]] var<storage> r2 : [[access(read)]] S;
[[group(0), binding(2)]] var<storage> r3 : [[access(read)]] S;
[[group(0), binding(3)]] var<storage> w1 : [[access(write)]] S;
[[group(0), binding(4)]] var<storage> w2 : [[access(write)]] S;
[[group(0), binding(5)]] var<storage> w3 : [[access(write)]] S;
[[group(0), binding(3)]] var<storage> rw1 : [[access(read_write)]] S;
[[group(0), binding(4)]] var<storage> rw2 : [[access(read_write)]] S;
[[group(0), binding(5)]] var<storage> rw3 : [[access(read_write)]] S;

[[stage(compute)]]
  fn main() {
}
)";

  auto* expect = R"(
[[block]]
struct S_1 {
  a : f32;
};

[[block]]
struct S_2 {
  a : f32;
};

[[block]]
struct S_3 {
  a : f32;
};

[[group(0), binding(0)]] var<storage> r1 : [[access(read)]] S_1;

[[group(0), binding(1)]] var<storage> r2 : [[access(read)]] S_1;

[[group(0), binding(2)]] var<storage> r3 : [[access(read)]] S_1;

[[group(0), binding(3)]] var<storage> w1 : [[access(write)]] S_2;

[[group(0), binding(4)]] var<storage> w2 : [[access(write)]] S_2;

[[group(0), binding(5)]] var<storage> w3 : [[access(write)]] S_2;

[[group(0), binding(3)]] var<storage> rw1 : [[access(read_write)]] S_3;

[[group(0), binding(4)]] var<storage> rw2 : [[access(read_write)]] S_3;

[[group(0), binding(5)]] var<storage> rw3 : [[access(read_write)]] S_3;

[[stage(compute)]]
fn main() {
}
)";

  auto got = Run<DuplicateStorageStructs>(src);
  EXPECT_EQ(expect, str(got));
}

TEST_F(DuplicateStorageStructsTransformTest, MixedStructTypes) {
  auto* src = R"(

[[block]]
struct S_1 {
  a : f32;
};

[[block]]
struct S_2 {
  a : f32;
};

[[block]]
struct S_3 {
  a : f32;
};

[[group(0), binding(0)]] var<storage> r1 : [[access(read)]] S_1;

[[group(0), binding(1)]] var<storage> r2 : [[access(read)]] S_1;

[[group(0), binding(2)]] var<storage> r3 : [[access(read)]] S_1;

[[group(0), binding(3)]] var<storage> w1 : [[access(write)]] S_2;

[[group(0), binding(4)]] var<storage> w2 : [[access(write)]] S_2;

[[group(0), binding(5)]] var<storage> w3 : [[access(write)]] S_2;

[[group(0), binding(3)]] var<storage> rw1 : [[access(read_write)]] S_3;

[[group(0), binding(4)]] var<storage> rw2 : [[access(read_write)]] S_3;

[[group(0), binding(5)]] var<storage> rw3 : [[access(read_write)]] S_3;

[[stage(compute)]]
fn main() {
}
)";

  auto* expect = R"(
[[block]]
struct S_1_1 {
  a : f32;
};

[[block]]
struct S_2_1 {
  a : f32;
};

[[block]]
struct S_3_1 {
  a : f32;
};

[[group(0), binding(0)]] var<storage> r1 : [[access(read)]] S_1_1;

[[group(0), binding(1)]] var<storage> r2 : [[access(read)]] S_1_1;

[[group(0), binding(2)]] var<storage> r3 : [[access(read)]] S_1_1;

[[group(0), binding(3)]] var<storage> w1 : [[access(write)]] S_2_1;

[[group(0), binding(4)]] var<storage> w2 : [[access(write)]] S_2_1;

[[group(0), binding(5)]] var<storage> w3 : [[access(write)]] S_2_1;

[[group(0), binding(3)]] var<storage> rw1 : [[access(read_write)]] S_3_1;

[[group(0), binding(4)]] var<storage> rw2 : [[access(read_write)]] S_3_1;

[[group(0), binding(5)]] var<storage> rw3 : [[access(read_write)]] S_3_1;

[[stage(compute)]]
fn main() {
}
)";

  auto got = Run<DuplicateStorageStructs>(src);
  EXPECT_EQ(expect, str(got));
}

TEST_F(DuplicateStorageStructsTransformTest, BrokenProgram) {
  auto* src =
      R"(
struct Timestamp {
    low  : u32;
    high : u32;
};

[[block]] struct TimestampArr {
    t : array<Timestamp>;
};

[[block]] struct AvailabilityArr {
    v : array<u32>;
};

[[block]] struct TimestampParams {
    first  : u32;
    count  : u32;
    offset : u32;
    period : f32;
};

[[group(0), binding(0)]]
    var<storage> timestamps : [[access(read_write)]] TimestampArr;
[[group(0), binding(1)]]
    var<storage> availability : [[access(read)]] AvailabilityArr;
[[group(0), binding(2)]] var<uniform> params : TimestampParams;


const sizeofTimestamp : u32 = 8u;

[[stage(compute), workgroup_size(8, 1, 1)]]
fn main([[builtin(global_invocation_id)]] GlobalInvocationID : vec3<u32>) {
    if (GlobalInvocationID.x >= params.count) { return; }

    var index : u32 = GlobalInvocationID.x + params.offset / sizeofTimestamp;

    var timestamp : Timestamp = timestamps.t[index];

    // Return 0 for the unavailable value.
    if (availability.v[GlobalInvocationID.x + params.first] == 0u) {
        timestamps.t[index].low = 0u;
        timestamps.t[index].high = 0u;
        return;
    }

    // Multiply the values in timestamps buffer by the period.
    var period : f32 = params.period;
    var w : u32 = 0u;

    // If the product of low 32-bits and the period does not exceed the maximum of u32,
    // directly do the multiplication, otherwise, use two u32 to represent the high
    // 16-bits and low 16-bits of this u32, then multiply them by the period separately.
    if (timestamp.low <= u32(f32(0xFFFFFFFFu) / period)) {
        timestamps.t[index].low = u32(round(f32(timestamp.low) * period));
    } else {
        var lo : u32 = timestamp.low & 0xFFFFu;
        var hi : u32 = timestamp.low >> 16u;

        var t0 : u32 = u32(round(f32(lo) * period));
        var t1 : u32 = u32(round(f32(hi) * period)) + (t0 >> 16u);
        w = t1 >> 16u;

        var result : u32 = t1 << 16u;
        result = result | (t0 & 0xFFFFu);
        timestamps.t[index].low = result;
    }

    // Get the nearest integer to the float result. For high 32-bits, the round
    // function will greatly help reduce the accuracy loss of the final result.
    timestamps.t[index].high = u32(round(f32(timestamp.high) * period)) + w;
})";
  auto* expect = "something";

  auto got = Run<DuplicateStorageStructs>(src);
  EXPECT_EQ(expect, str(got));
}

}  // namespace
}  // namespace transform
}  // namespace tint
