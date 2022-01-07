#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};

void main_1() {
  vec2 x_1_1 = vec2(50.0f, 60.0f);
  x_1_1.y = 70.0f;
  vec2 x_1 = x_1_1;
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


