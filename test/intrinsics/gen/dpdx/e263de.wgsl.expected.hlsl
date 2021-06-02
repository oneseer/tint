void dpdx_e263de() {
  float res = ddx(1.0f);
}

void vertex_main() {
  dpdx_e263de();
  return;
}

void fragment_main() {
  dpdx_e263de();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdx_e263de();
  return;
}

