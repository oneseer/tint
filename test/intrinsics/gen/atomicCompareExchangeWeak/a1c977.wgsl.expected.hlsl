SKIP: FAILED


var<workgroup> arg_0 : atomic<u32>;

fn atomicCompareExchangeWeak_a1c977() {
  var res : u32 = atomicCompareExchangeWeak(&(arg_0), 1u, 1u);
}

[[stage(fragment)]]
fn fragment_main() {
  atomicCompareExchangeWeak_a1c977();
}

[[stage(compute)]]
fn compute_main() {
  atomicCompareExchangeWeak_a1c977();
}

Failed to generate: error: unknown type in EmitType
