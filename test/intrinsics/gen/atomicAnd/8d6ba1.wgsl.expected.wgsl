[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicAnd_8d6ba1() {
  var res : u32 = atomicAnd(&(sb_ro.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAnd_8d6ba1();
}

[[stage(compute)]]
fn compute_main() {
  atomicAnd_8d6ba1();
}
