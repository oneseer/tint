void dpdy_699a05() {
  float4 res = ddy(float4(0.0f, 0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdy_699a05();
  return;
}

void fragment_main() {
  dpdy_699a05();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdy_699a05();
  return;
}

