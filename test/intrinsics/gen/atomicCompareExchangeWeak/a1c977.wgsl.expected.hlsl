groupshared uint arg_0;

void atomicCompareExchangeWeak_a1c977() {
  uint atomic_result = 0;
  InterlockedCompareExchange(arg_0, 1u, 1u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicCompareExchangeWeak_a1c977();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicCompareExchangeWeak_a1c977();
  return;
}
