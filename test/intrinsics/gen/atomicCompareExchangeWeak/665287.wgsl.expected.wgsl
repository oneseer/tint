[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicCompareExchangeWeak_665287() {
  var res : u32 = atomicCompareExchangeWeak(&(sb_ro.arg_0), 1u, 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicCompareExchangeWeak_665287();
}

[[stage(compute)]]
fn compute_main() {
  atomicCompareExchangeWeak_665287();
}
