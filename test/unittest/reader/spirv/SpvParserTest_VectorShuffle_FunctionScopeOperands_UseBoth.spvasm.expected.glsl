#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};

void main_1() {
  uvec2 x_1 = uvec2(3u, 4u);
  uvec2 x_2 = (uvec2(4u, 3u) + uvec2(3u, 4u));
  uvec4 x_10 = uvec4(x_2.y, x_2.x, x_1.y, x_1.x);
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


