void dpdxCoarse_c28641() {
  float4 res = ddx_coarse(float4(0.0f, 0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdxCoarse_c28641();
  return;
}

void fragment_main() {
  dpdxCoarse_c28641();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdxCoarse_c28641();
  return;
}

