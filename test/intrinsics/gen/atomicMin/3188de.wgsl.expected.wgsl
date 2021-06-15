[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicMin_3188de() {
  var res : i32 = atomicMin(&(sb_ro.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicMin_3188de();
}

[[stage(compute)]]
fn compute_main() {
  atomicMin_3188de();
}
