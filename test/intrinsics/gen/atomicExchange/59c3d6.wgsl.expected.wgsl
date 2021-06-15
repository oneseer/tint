[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicExchange_59c3d6() {
  var res : i32 = atomicExchange(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicExchange_59c3d6();
}

[[stage(compute)]]
fn compute_main() {
  atomicExchange_59c3d6();
}
