[[block]]
struct SB_RO {
  arg_0 : atomic<i32>;
};

[[group(0), binding(1)]] var<storage, read> sb_ro : SB_RO;

fn atomicExchange_8ad39e() {
  var res : i32 = atomicExchange(&(sb_ro.arg_0), 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicExchange_8ad39e();
}

[[stage(compute)]]
fn compute_main() {
  atomicExchange_8ad39e();
}
