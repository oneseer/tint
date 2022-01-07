#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

void main_1() {
  mat3x2 x_200 = mat3x2(vec2(1.5f, 2.0f), vec2(2.0f, 3.0f), vec2(3.0f, 4.0f));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


