[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicAnd_d95b45() {
  var res : i32 = atomicAnd(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAnd_d95b45();
}

[[stage(compute)]]
fn compute_main() {
  atomicAnd_d95b45();
}
