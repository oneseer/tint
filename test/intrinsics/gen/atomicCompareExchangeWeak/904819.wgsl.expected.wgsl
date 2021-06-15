[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicCompareExchangeWeak_904819() {
  var res : i32 = atomicCompareExchangeWeak(&(sb.arg_0), 1, 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicCompareExchangeWeak_904819();
}

[[stage(compute)]]
fn compute_main() {
  atomicCompareExchangeWeak_904819();
}
