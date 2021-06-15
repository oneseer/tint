[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicLoad_f576b7() {
  var res : i32 = atomicLoad(&(sb.arg_0));
}

[[stage(fragment)]]
fn fragment_main() {
  atomicLoad_f576b7();
}

[[stage(compute)]]
fn compute_main() {
  atomicLoad_f576b7();
}
