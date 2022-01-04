#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};
struct S_1 {
  uint field0;
  mat3x2 field1[3];
};

void main_1() {
  S_1 x_37 = S_1(0u, mat3x2[3](mat3x2(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f), mat3x2(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f), mat3x2(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f)));
  S_1 x_2_1 = x_37;
  x_2_1.field1[2u][0u].y = 70.0f;
  S_1 x_2 = x_2_1;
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


