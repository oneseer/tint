[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicAdd_40da56() {
  var res : i32 = atomicAdd(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAdd_40da56();
}

[[stage(compute)]]
fn compute_main() {
  atomicAdd_40da56();
}
