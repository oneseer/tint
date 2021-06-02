void dpdyCoarse_870a7e() {
  float res = ddy_coarse(1.0f);
}

void vertex_main() {
  dpdyCoarse_870a7e();
  return;
}

void fragment_main() {
  dpdyCoarse_870a7e();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdyCoarse_870a7e();
  return;
}

