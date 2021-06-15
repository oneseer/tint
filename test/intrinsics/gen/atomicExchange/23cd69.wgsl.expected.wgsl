[[block]]
struct SB_RO {
  arg_0 : atomic<u32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicExchange_23cd69() {
  var res : u32 = atomicExchange(&(sb_ro.arg_0), 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicExchange_23cd69();
}

[[stage(compute)]]
fn compute_main() {
  atomicExchange_23cd69();
}
