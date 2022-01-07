#version 310 es
precision mediump float;

uint x_1 = 0u;

void main_1() {
  x_1 = 42u;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


