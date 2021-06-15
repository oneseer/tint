[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicMax_1a8a03() {
  var res : u32 = atomicMax(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicMax_1a8a03();
}

[[stage(compute)]]
fn compute_main() {
  atomicMax_1a8a03();
}
