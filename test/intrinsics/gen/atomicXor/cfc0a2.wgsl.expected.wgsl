[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicXor_cfc0a2() {
  var res : u32 = atomicXor(&(sb_ro.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicXor_cfc0a2();
}

[[stage(compute)]]
fn compute_main() {
  atomicXor_cfc0a2();
}
