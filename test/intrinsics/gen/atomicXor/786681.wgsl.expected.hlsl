RWByteAddressBuffer sb : register(u0, space0);

void atomicXor_786681() {
  uint atomic_result = 0;
  sb.InterlockedXor(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicXor_786681();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicXor_786681();
  return;
}
