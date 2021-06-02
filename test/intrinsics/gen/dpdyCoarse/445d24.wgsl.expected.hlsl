void dpdyCoarse_445d24() {
  float4 res = ddy_coarse(float4(0.0f, 0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdyCoarse_445d24();
  return;
}

void fragment_main() {
  dpdyCoarse_445d24();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdyCoarse_445d24();
  return;
}

