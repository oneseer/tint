void dpdx_0763f7() {
  float3 res = ddx(float3(0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdx_0763f7();
  return;
}

void fragment_main() {
  dpdx_0763f7();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdx_0763f7();
  return;
}

