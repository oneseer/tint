void dpdyFine_df33aa() {
  float2 res = ddy_fine(float2(0.0f, 0.0f));
}

void vertex_main() {
  dpdyFine_df33aa();
  return;
}

void fragment_main() {
  dpdyFine_df33aa();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdyFine_df33aa();
  return;
}

