RWByteAddressBuffer sb : register(u0, space0);

void atomicMax_624d9b() {
  uint atomic_result = 0;
  sb.InterlockedMax(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicMax_624d9b();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMax_624d9b();
  return;
}
