RWByteAddressBuffer sb : register(u0, space0);

void atomicStore_937c0e() {
  int atomic_result = 0;
  sb.InterlockedExchange(0u, 1, atomic_result);
}

void fragment_main() {
  atomicStore_937c0e();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicStore_937c0e();
  return;
}
