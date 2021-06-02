void dpdy_feb40f() {
  float3 res = ddy(float3(0.0f, 0.0f, 0.0f));
}

void vertex_main() {
  dpdy_feb40f();
  return;
}

void fragment_main() {
  dpdy_feb40f();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdy_feb40f();
  return;
}

