RWByteAddressBuffer sb : register(u0, space0);

void atomicAdd_217fd3() {
  uint atomic_result = 0;
  sb.InterlockedAdd(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicAdd_217fd3();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicAdd_217fd3();
  return;
}
