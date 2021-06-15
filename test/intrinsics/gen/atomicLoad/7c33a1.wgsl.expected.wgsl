[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicLoad_7c33a1() {
  var res : u32 = atomicLoad(&(sb_ro.arg_0));
}

[[stage(fragment)]]
fn fragment_main() {
  atomicLoad_7c33a1();
}

[[stage(compute)]]
fn compute_main() {
  atomicLoad_7c33a1();
}
