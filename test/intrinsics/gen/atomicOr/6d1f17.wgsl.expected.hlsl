RWByteAddressBuffer sb : register(u0, space0);

void atomicOr_6d1f17() {
  uint atomic_result = 0;
  sb.InterlockedOr(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicOr_6d1f17();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicOr_6d1f17();
  return;
}
