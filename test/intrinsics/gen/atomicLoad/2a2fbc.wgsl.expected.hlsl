RWByteAddressBuffer sb : register(u0, space0);

void atomicLoad_2a2fbc() {
  int atomic_result = 0;
  sb.InterlockedOr(0u, 0, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicLoad_2a2fbc();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicLoad_2a2fbc();
  return;
}
