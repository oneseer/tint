RWByteAddressBuffer sb_rw : register(u0, space0);

void atomicCompareExchangeWeak_5dbbb2() {
  uint atomic_result = 0;
  sb_rw.InterlockedCompareExchange(0u, 0u, 1u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicCompareExchangeWeak_5dbbb2();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicCompareExchangeWeak_5dbbb2();
  return;
}
