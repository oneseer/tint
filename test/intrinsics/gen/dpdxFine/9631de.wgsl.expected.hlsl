void dpdxFine_9631de() {
  float2 res = ddx_fine(float2(0.0f, 0.0f));
}

void vertex_main() {
  dpdxFine_9631de();
  return;
}

void fragment_main() {
  dpdxFine_9631de();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdxFine_9631de();
  return;
}

