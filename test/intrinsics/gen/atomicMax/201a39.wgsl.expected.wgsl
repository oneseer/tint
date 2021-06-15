[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicMax_201a39() {
  var res : i32 = atomicMax(&(sb_ro.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicMax_201a39();
}

[[stage(compute)]]
fn compute_main() {
  atomicMax_201a39();
}
