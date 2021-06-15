[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicLoad_2a2fbc() {
  var res : i32 = atomicLoad(&(sb_ro.arg_0));
}

[[stage(fragment)]]
fn fragment_main() {
  atomicLoad_2a2fbc();
}

[[stage(compute)]]
fn compute_main() {
  atomicLoad_2a2fbc();
}
