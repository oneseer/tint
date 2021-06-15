RWByteAddressBuffer sb : register(u0, space0);

void atomicMax_4d569c() {
  int atomic_result = 0;
  sb.InterlockedMax(0u, 0u, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicMax_4d569c();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicMax_4d569c();
  return;
}
