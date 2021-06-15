RWByteAddressBuffer sb : register(u0, space0);

void atomicLoad_e55a1d() {
  uint atomic_result = 0;
  sb.InterlockedOr(0u, 0, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicLoad_e55a1d();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicLoad_e55a1d();
  return;
}
