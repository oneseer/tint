RWByteAddressBuffer sb_rw : register(u0, space0);

void nonAtomicLoad_75649c() {
  uint res = sb_rw.Load(0u);
}

void fragment_main() {
  nonAtomicLoad_75649c();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  nonAtomicLoad_75649c();
  return;
}
