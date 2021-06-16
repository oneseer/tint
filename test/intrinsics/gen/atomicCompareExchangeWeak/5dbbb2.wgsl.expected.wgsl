[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicCompareExchangeWeak_5dbbb2() {
  var res : u32 = atomicCompareExchangeWeak(&(sb.arg_0), 1u, 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicCompareExchangeWeak_5dbbb2();
}

[[stage(compute)]]
fn compute_main() {
  atomicCompareExchangeWeak_5dbbb2();
}
