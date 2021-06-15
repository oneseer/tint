[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read> sb : SB;

fn atomicAdd_9cc12b() {
  var res : i32 = atomicAdd(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAdd_9cc12b();
}

[[stage(compute)]]
fn compute_main() {
  atomicAdd_9cc12b();
}
