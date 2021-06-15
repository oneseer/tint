[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicStore_6ee4e1() {
  atomicStore(&(sb_ro.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicStore_6ee4e1();
}

[[stage(compute)]]
fn compute_main() {
  atomicStore_6ee4e1();
}
