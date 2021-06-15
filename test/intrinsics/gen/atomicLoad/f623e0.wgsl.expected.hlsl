RWByteAddressBuffer sb : register(u0, space0);

void atomicLoad_f623e0() {
  uint atomic_result = 0;
  sb.InterlockedOr(0u, 0, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicLoad_f623e0();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicLoad_f623e0();
  return;
}
