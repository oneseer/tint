[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicLoad_d08e0c() {
  var res : u32 = atomicLoad(&(sb.arg_0));
}

[[stage(fragment)]]
fn fragment_main() {
  atomicLoad_d08e0c();
}

[[stage(compute)]]
fn compute_main() {
  atomicLoad_d08e0c();
}
