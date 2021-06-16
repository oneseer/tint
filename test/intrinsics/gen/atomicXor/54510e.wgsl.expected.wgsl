[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicXor_54510e() {
  var res : u32 = atomicXor(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicXor_54510e();
}

[[stage(compute)]]
fn compute_main() {
  atomicXor_54510e();
}
