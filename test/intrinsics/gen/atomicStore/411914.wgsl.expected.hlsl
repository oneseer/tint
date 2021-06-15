RWByteAddressBuffer sb : register(u0, space0);

void atomicStore_411914() {
  int atomic_result = 0;
  sb.InterlockedExchange(0u, 1, atomic_result);
}

void fragment_main() {
  atomicStore_411914();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicStore_411914();
  return;
}
