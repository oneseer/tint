[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicMax_198de6() {
  var res : u32 = atomicMax(&(sb_ro.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicMax_198de6();
}

[[stage(compute)]]
fn compute_main() {
  atomicMax_198de6();
}
