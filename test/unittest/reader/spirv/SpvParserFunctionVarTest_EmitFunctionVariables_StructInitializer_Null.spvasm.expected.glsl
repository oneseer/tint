#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

void main_1() {
  uint tint_symbol_1[2] = uint[2](0u, 0u);
  S x_200 = S(0u, 0.0f, tint_symbol_1);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


