[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicStore_39c913() {
  atomicStore(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicStore_39c913();
}

[[stage(compute)]]
fn compute_main() {
  atomicStore_39c913();
}
