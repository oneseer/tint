[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicMin_053e02() {
  var res : u32 = atomicMin(&(sb_ro.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicMin_053e02();
}

[[stage(compute)]]
fn compute_main() {
  atomicMin_053e02();
}
