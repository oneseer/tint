[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicAnd_f067a1() {
  var res : i32 = atomicAnd(&(sb_ro.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAnd_f067a1();
}

[[stage(compute)]]
fn compute_main() {
  atomicAnd_f067a1();
}
