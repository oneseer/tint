#version 310 es
precision mediump float;

struct tint_padded_array_element {
  vec2 el;
};
struct S {
  tint_padded_array_element field0[3];
};

void main_1() {
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


