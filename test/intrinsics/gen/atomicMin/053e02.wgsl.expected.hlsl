RWByteAddressBuffer sb : register(u0, space0);

void atomicMin_053e02() {
  uint atomic_result = 0;
  sb.InterlockedMin(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicMin_053e02();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMin_053e02();
  return;
}
