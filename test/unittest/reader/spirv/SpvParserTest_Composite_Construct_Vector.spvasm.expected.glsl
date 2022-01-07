#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};

void main_1() {
  uvec2 x_1 = uvec2(10u, 20u);
  ivec2 x_2 = ivec2(30, 40);
  vec2 x_3 = vec2(50.0f, 60.0f);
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


