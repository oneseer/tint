#version 310 es
precision mediump float;

struct S {
  float field0;
  float field1;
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


