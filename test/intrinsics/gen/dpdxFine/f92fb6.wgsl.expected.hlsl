void dpdxFine_f92fb6() {
  float3 res = ddx_fine(float3(0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdxFine_f92fb6();
  return;
}

void fragment_main() {
  dpdxFine_f92fb6();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdxFine_f92fb6();
  return;
}

