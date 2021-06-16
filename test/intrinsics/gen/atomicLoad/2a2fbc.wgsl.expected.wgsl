[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicLoad_2a2fbc() {
  var res : i32 = atomicLoad(&(sb.arg_0));
}

[[stage(fragment)]]
fn fragment_main() {
  atomicLoad_2a2fbc();
}

[[stage(compute)]]
fn compute_main() {
  atomicLoad_2a2fbc();
}
