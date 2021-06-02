void dpdyCoarse_ae1873() {
  float3 res = ddy_coarse(float3(0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdyCoarse_ae1873();
  return;
}

void fragment_main() {
  dpdyCoarse_ae1873();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdyCoarse_ae1873();
  return;
}

