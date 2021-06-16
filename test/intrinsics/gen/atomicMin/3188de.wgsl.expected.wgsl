[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicMin_3188de() {
  var res : i32 = atomicMin(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicMin_3188de();
}

[[stage(compute)]]
fn compute_main() {
  atomicMin_3188de();
}
