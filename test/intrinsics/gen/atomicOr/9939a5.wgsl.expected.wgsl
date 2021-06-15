[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicOr_9939a5() {
  var res : u32 = atomicOr(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicOr_9939a5();
}

[[stage(compute)]]
fn compute_main() {
  atomicOr_9939a5();
}
