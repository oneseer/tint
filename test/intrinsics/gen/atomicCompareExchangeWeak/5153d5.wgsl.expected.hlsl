SKIP: FAILED


var<workgroup> arg_0 : atomic<i32>;

fn atomicCompareExchangeWeak_5153d5() {
  var res : i32 = atomicCompareExchangeWeak(&(arg_0), 1, 1);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicCompareExchangeWeak_5153d5();
}

[[stage(compute)]]
fn compute_main() {
  atomicCompareExchangeWeak_5153d5();
}

Failed to generate: error: unknown type in EmitType
