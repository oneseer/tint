RWByteAddressBuffer sb : register(u0, space0);

void atomicExchange_7c2c35() {
  uint atomic_result = 0;
  sb.InterlockedExchange(0u, 0u, atomic_result);
  uint res = atomic_result;
}

void fragment_main() {
  atomicExchange_7c2c35();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicExchange_7c2c35();
  return;
}
