#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};

void main_1() {
  uvec2 x_1 = uvec2(3u, 4u);
  uint x_2 = 3u;
  int x_3 = 1;
  uvec2 x_10_1 = x_1;
  x_10_1[x_3] = x_2;
  uvec2 x_10 = x_10_1;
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


