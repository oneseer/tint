RWByteAddressBuffer sb_rw : register(u0, space0);

void nonAtomicLoad_35589b() {
  int res = asint(sb_rw.Load(0u));
}

void fragment_main() {
  nonAtomicLoad_35589b();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  nonAtomicLoad_35589b();
  return;
}
