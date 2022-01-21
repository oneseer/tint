#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};

void main_1() {
  mat3x2 x_35 = mat3x2(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
  mat3x2 x_2_1 = x_35;
  x_2_1[2u] = vec2(50.0f, 60.0f);
  mat3x2 x_2 = x_2_1;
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


