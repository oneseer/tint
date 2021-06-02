void dpdy_a8b56e() {
  float2 res = ddy(float2(0.0f, 0.0f));
}

void vertex_main() {
  dpdy_a8b56e();
  return;
}

void fragment_main() {
  dpdy_a8b56e();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdy_a8b56e();
  return;
}

