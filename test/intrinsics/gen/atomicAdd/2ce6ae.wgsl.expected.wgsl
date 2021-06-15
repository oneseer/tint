[[block]]
struct SB {
  arg_0 : atomic<u32>;
};

[[group(0), binding(0)]] var<storage, read_write> sb : SB;

fn atomicAdd_2ce6ae() {
  var res : u32 = atomicAdd(&(sb.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicAdd_2ce6ae();
}

[[stage(compute)]]
fn compute_main() {
  atomicAdd_2ce6ae();
}
