[[block]]
struct SB {
  arg_0 : atomic<i32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicStore_6ee4e1() {
  atomicStore(&(sb.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicStore_6ee4e1();
}

[[stage(compute)]]
fn compute_main() {
  atomicStore_6ee4e1();
}
