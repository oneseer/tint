RWByteAddressBuffer sb : register(u0, space0);

void atomicStore_9e270f() {
  uint atomic_result = 0;
  sb.InterlockedExchange(0u, 1u, atomic_result);
}

void fragment_main() {
  atomicStore_9e270f();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicStore_9e270f();
  return;
}
