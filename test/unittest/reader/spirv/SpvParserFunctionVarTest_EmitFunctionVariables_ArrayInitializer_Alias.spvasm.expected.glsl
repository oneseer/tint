#version 310 es
precision mediump float;

struct tint_padded_array_element {
  uint el;
};
struct S {
  uint field0;
  float field1;
  tint_padded_array_element field2[2];
};

void main_1() {
  tint_padded_array_element x_200[2] = tint_padded_array_element[2](tint_padded_array_element(1u), tint_padded_array_element(2u));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


