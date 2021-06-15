[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicOr_19e5ac() {
  var res : i32 = atomicOr(&(sb_ro.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicOr_19e5ac();
}

[[stage(compute)]]
fn compute_main() {
  atomicOr_19e5ac();
}
