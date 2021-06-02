void dpdyFine_d0a648() {
  float4 res = ddy_fine(float4(0.0f, 0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdyFine_d0a648();
  return;
}

void fragment_main() {
  dpdyFine_d0a648();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdyFine_d0a648();
  return;
}

