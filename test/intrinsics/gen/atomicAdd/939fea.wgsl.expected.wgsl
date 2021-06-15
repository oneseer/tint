[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicAdd_939fea() {
  var res : i32 = atomicAdd(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAdd_939fea();
}

[[stage(compute)]]
fn compute_main() {
  atomicAdd_939fea();
}
