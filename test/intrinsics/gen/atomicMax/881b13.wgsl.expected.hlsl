RWByteAddressBuffer sb : register(u0, space0);

void atomicMax_881b13() {
  int atomic_result = 0;
  sb.InterlockedMax(0u, 0u, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicMax_881b13();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMax_881b13();
  return;
}
