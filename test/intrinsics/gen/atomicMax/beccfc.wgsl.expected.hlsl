groupshared uint arg_0;

void atomicMax_beccfc() {
  uint atomic_result = 0;
  InterlockedMax(arg_0, 1u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicMax_beccfc();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMax_beccfc();
  return;
}
