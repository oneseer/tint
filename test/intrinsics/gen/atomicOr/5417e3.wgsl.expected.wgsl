[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicOr_5417e3() {
  var res : i32 = atomicOr(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicOr_5417e3();
}

[[stage(compute)]]
fn compute_main() {
  atomicOr_5417e3();
}
