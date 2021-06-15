[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicStore_9e270f() {
  atomicStore(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicStore_9e270f();
}

[[stage(compute)]]
fn compute_main() {
  atomicStore_9e270f();
}
