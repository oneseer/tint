RWByteAddressBuffer sb : register(u0, space0);

void atomicAnd_bda048() {
  uint atomic_result = 0;
  sb.InterlockedAnd(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicAnd_bda048();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicAnd_bda048();
  return;
}
