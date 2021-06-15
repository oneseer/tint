[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicAdd_217fd3() {
  var res : u32 = atomicAdd(&(sb_ro.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAdd_217fd3();
}

[[stage(compute)]]
fn compute_main() {
  atomicAdd_217fd3();
}
