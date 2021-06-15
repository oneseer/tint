RWByteAddressBuffer sb : register(u0, space0);

void atomicOr_675537() {
  int atomic_result = 0;
  sb.InterlockedOr(0u, 0u, atomic_result);
  int res = atomic_result;
}

void fragment_main() {
  atomicOr_675537();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  atomicOr_675537();
  return;
}
