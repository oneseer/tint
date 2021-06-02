void dpdyCoarse_3e1ab4() {
  float2 res = ddy_coarse(float2(0.0f, 0.0f));
}

void vertex_main() {
  dpdyCoarse_3e1ab4();
  return;
}

void fragment_main() {
  dpdyCoarse_3e1ab4();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdyCoarse_3e1ab4();
  return;
}

