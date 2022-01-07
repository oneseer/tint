#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};

void main_1() {
  S x_35 = S(vec2(0.0f, 0.0f), 0u, 0);
  int x_2 = x_35.field2;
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


