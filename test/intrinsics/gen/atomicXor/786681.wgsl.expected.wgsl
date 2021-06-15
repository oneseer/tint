[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicXor_786681() {
  var res : u32 = atomicXor(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicXor_786681();
}

[[stage(compute)]]
fn compute_main() {
  atomicXor_786681();
}
