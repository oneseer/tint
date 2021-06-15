[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicCompareExchangeWeak_ec1d96() {
  var res : i32 = atomicCompareExchangeWeak(&(sb_ro.arg_0), 1, 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicCompareExchangeWeak_ec1d96();
}

[[stage(compute)]]
fn compute_main() {
  atomicCompareExchangeWeak_ec1d96();
}
