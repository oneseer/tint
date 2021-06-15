RWByteAddressBuffer sb : register(u0, space0);

void atomicMin_392aec() {
  int atomic_result = 0;
  sb.InterlockedMin(0u, 0u, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicMin_392aec();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMin_392aec();
  return;
}
