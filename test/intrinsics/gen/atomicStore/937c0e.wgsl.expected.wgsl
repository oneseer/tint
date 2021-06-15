[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicStore_937c0e() {
  atomicStore(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicStore_937c0e();
}

[[stage(compute)]]
fn compute_main() {
  atomicStore_937c0e();
}
