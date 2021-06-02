void dpdy_7f8d84() {
  float res = ddy(1.0f);
}

void vertex_main() {
  dpdy_7f8d84();
  return;
}

void fragment_main() {
  dpdy_7f8d84();
  return;
}

[numthreads(1, 1, 1)]
void compute_main() {
  dpdy_7f8d84();
  return;
}

