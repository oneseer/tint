[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicOr_6d1f17() {
  var res : u32 = atomicOr(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicOr_6d1f17();
}

[[stage(compute)]]
fn compute_main() {
  atomicOr_6d1f17();
}
