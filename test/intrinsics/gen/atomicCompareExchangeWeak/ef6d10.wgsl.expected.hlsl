RWByteAddressBuffer sb_rw : register(u0, space0);

void atomicCompareExchangeWeak_ef6d10() {
  int atomic_result = 0;
  sb_rw.InterlockedCompareExchange(0u, 0u, 1, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicCompareExchangeWeak_ef6d10();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicCompareExchangeWeak_ef6d10();
  return;
}
