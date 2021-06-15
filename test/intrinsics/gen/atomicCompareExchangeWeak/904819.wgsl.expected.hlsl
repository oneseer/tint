RWByteAddressBuffer sb : register(u0, space0);

void atomicCompareExchangeWeak_904819() {
  int atomic_result = 0;
  sb.InterlockedCompareExchange(0u, 0u, 1, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicCompareExchangeWeak_904819();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicCompareExchangeWeak_904819();
  return;
}
