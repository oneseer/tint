void dpdxFine_f401a2() {
  float res = ddx_fine(1.0f);
}

void vertex_main() {
  dpdxFine_f401a2();
  return;
}

void fragment_main() {
  dpdxFine_f401a2();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdxFine_f401a2();
  return;
}

