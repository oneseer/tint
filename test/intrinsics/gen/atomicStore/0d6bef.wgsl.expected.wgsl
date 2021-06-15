[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicStore_0d6bef() {
  atomicStore(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicStore_0d6bef();
}

[[stage(compute)]]
fn compute_main() {
  atomicStore_0d6bef();
}
