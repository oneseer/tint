void dpdxFine_8c5069() {
  float4 res = ddx_fine(float4(0.0f, 0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdxFine_8c5069();
  return;
}

void fragment_main() {
  dpdxFine_8c5069();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdxFine_8c5069();
  return;
}

