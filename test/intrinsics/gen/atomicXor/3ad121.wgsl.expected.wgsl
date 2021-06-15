[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicXor_3ad121() {
  var res : i32 = atomicXor(&(sb_ro.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicXor_3ad121();
}

[[stage(compute)]]
fn compute_main() {
  atomicXor_3ad121();
}
