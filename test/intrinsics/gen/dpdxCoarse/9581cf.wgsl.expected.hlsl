void dpdxCoarse_9581cf() {
  float2 res = ddx_coarse(float2(0.0f, 0.0f));
}

void vertex_main() {
  dpdxCoarse_9581cf();
  return;
}

void fragment_main() {
  dpdxCoarse_9581cf();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdxCoarse_9581cf();
  return;
}

