RWByteAddressBuffer sb : register(u0, space0);

void atomicStore_0d6bef() {
  uint atomic_result = 0;
  sb.InterlockedExchange(0u, 1u, atomic_result);
}

void fragment_main() {
  atomicStore_0d6bef();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicStore_0d6bef();
  return;
}
