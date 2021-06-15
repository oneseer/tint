RWByteAddressBuffer sb : register(u0, space0);

void atomicOr_0e9490() {
  uint atomic_result = 0;
  sb.InterlockedOr(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicOr_0e9490();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicOr_0e9490();
  return;
}
