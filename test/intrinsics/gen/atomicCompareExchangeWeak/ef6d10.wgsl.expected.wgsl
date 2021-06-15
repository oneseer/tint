[[block]]
struct SB_RW {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb_rw : SB_RW;

fn atomicCompareExchangeWeak_ef6d10() {
  var res : i32 = atomicCompareExchangeWeak(&(sb_rw.arg_0), 1, 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicCompareExchangeWeak_ef6d10();
}

[[stage(compute)]]
fn compute_main() {
  atomicCompareExchangeWeak_ef6d10();
}
