[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicOr_d2696b() {
  var res : u32 = atomicOr(&(sb_ro.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicOr_d2696b();
}

[[stage(compute)]]
fn compute_main() {
  atomicOr_d2696b();
}
