RWByteAddressBuffer sb : register(u0, space0);

void atomicAnd_d95b45() {
  int atomic_result = 0;
  sb.InterlockedAnd(0u, 0u, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicAnd_d95b45();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicAnd_d95b45();
  return;
}
