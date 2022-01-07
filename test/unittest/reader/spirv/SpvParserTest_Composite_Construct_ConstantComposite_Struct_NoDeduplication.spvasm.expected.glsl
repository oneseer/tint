#version 310 es
precision mediump float;

struct S {
  vec2 field0;
  uint field1;
  int field2;
};
struct S_1 {
  uint field0;
};
struct S_2 {
  uint field0;
};

void main_1() {
  S_1 x_2 = S_1(10u);
  S_2 x_3 = S_2(10u);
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


