[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicLoad_e55a1d() {
  var res : u32 = atomicLoad(&(sb.arg_0));
}

[[stage(fragment)]]
fn fragment_main() {
  atomicLoad_e55a1d();
}

[[stage(compute)]]
fn compute_main() {
  atomicLoad_e55a1d();
}
