RWByteAddressBuffer sb : register(u0, space0);

void atomicAdd_40da56() {
  int atomic_result = 0;
  sb.InterlockedAdd(0u, 0u, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicAdd_40da56();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicAdd_40da56();
  return;
}
