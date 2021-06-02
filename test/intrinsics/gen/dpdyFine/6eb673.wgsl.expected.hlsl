void dpdyFine_6eb673() {
  float res = ddy_fine(1.0f);
}

void vertex_main() {
  dpdyFine_6eb673();
  return;
}

void fragment_main() {
  dpdyFine_6eb673();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdyFine_6eb673();
  return;
}

