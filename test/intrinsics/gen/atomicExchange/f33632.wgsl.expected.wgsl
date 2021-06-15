[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicExchange_f33632() {
  var res : u32 = atomicExchange(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicExchange_f33632();
}

[[stage(compute)]]
fn compute_main() {
  atomicExchange_f33632();
}
