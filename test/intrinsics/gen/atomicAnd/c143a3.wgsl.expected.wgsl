[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicAnd_c143a3() {
  var res : u32 = atomicAnd(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAnd_c143a3();
}

[[stage(compute)]]
fn compute_main() {
  atomicAnd_c143a3();
}
