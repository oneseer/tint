RWByteAddressBuffer sb : register(u0, space0);

void atomicExchange_8ad39e() {
  int atomic_result = 0;
  sb.InterlockedExchange(0u, 0u, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicExchange_8ad39e();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicExchange_8ad39e();
  return;
}
