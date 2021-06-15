RWByteAddressBuffer sb : register(u0, space0);

void atomicMin_37a5c8() {
  int atomic_result = 0;
  sb.InterlockedMin(0u, 0u, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicMin_37a5c8();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMin_37a5c8();
  return;
}
