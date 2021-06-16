[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicMin_053e02() {
  var res : u32 = atomicMin(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicMin_053e02();
}

[[stage(compute)]]
fn compute_main() {
  atomicMin_053e02();
}
