RWByteAddressBuffer sb : register(u0, space0);

void atomicMax_e05a8f() {
  uint atomic_result = 0;
  sb.InterlockedMax(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicMax_e05a8f();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMax_e05a8f();
  return;
}
