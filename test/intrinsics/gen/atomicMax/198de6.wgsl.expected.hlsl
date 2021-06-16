RWByteAddressBuffer sb : register(u0, space0);

void atomicMax_198de6() {
  uint atomic_result = 0;
  sb.InterlockedMax(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicMax_198de6();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMax_198de6();
  return;
}
