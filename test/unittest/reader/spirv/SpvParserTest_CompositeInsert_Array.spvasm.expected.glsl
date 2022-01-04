#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};

void main_1() {
  uint x_35[5] = uint[5](0u, 0u, 0u, 0u, 0u);
  uint x_2_1[5] = x_35;
  x_2_1[3u] = 20u;
  uint x_2[5] = x_2_1;
  return;
}

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


