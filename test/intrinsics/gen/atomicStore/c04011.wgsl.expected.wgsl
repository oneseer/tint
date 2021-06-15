[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicStore_c04011() {
  atomicStore(&(sb_ro.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicStore_c04011();
}

[[stage(compute)]]
fn compute_main() {
  atomicStore_c04011();
}
