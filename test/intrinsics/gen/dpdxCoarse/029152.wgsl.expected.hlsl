void dpdxCoarse_029152() {
  float res = ddx_coarse(1.0f);
}

void vertex_main() {
  dpdxCoarse_029152();
  return;
}

void fragment_main() {
  dpdxCoarse_029152();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdxCoarse_029152();
  return;
}

