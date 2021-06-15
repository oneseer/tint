RWByteAddressBuffer sb : register(u0, space0);

void atomicMin_e4224c() {
  uint atomic_result = 0;
  sb.InterlockedMin(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicMin_e4224c();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMin_e4224c();
  return;
}
