[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicMax_201a39() {
  var res : i32 = atomicMax(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicMax_201a39();
}

[[stage(compute)]]
fn compute_main() {
  atomicMax_201a39();
}
