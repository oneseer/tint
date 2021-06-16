[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicXor_c1b78c() {
  var res : i32 = atomicXor(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicXor_c1b78c();
}

[[stage(compute)]]
fn compute_main() {
  atomicXor_c1b78c();
}
