void dpdx_c487fa() {
  float4 res = ddx(float4(0.0f, 0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdx_c487fa();
  return;
}

void fragment_main() {
  dpdx_c487fa();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdx_c487fa();
  return;
}

