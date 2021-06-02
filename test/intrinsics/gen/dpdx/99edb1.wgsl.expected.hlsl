void dpdx_99edb1() {
  float2 res = ddx(float2(0.0f, 0.0f));
}

void vertex_main() {
  dpdx_99edb1();
  return;
}

void fragment_main() {
  dpdx_99edb1();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdx_99edb1();
  return;
}

