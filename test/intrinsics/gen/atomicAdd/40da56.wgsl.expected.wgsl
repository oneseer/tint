[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicAdd_40da56() {
  var res : i32 = atomicAdd(&(sb_ro.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAdd_40da56();
}

[[stage(compute)]]
fn compute_main() {
  atomicAdd_40da56();
}
