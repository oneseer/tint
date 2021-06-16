groupshared int arg_0;

void atomicCompareExchangeWeak_5153d5() {
  int atomic_result = 0;
  InterlockedCompareExchange(arg_0, 1, 1, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicCompareExchangeWeak_5153d5();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicCompareExchangeWeak_5153d5();
  return;
}
