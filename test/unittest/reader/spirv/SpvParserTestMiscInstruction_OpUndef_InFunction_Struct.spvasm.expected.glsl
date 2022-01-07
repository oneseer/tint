#version 310 es
precision mediump float;

struct S {
  bool field0;
  uint field1;
  int field2;
  float field3;
};

void main_1() {
  S x_11 = S(false, 0u, 0, 0.0f);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


