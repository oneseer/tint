[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicAnd_bda048() {
  var res : u32 = atomicAnd(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAnd_bda048();
}

[[stage(compute)]]
fn compute_main() {
  atomicAnd_bda048();
}
