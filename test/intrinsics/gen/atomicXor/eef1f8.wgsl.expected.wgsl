[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicXor_eef1f8() {
  var res : i32 = atomicXor(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicXor_eef1f8();
}

[[stage(compute)]]
fn compute_main() {
  atomicXor_eef1f8();
}
