#version 310 es
precision mediump float;

uint x_2 = 0u;

void main_1() {
  uint x_1 = 0u;
  x_2 = x_1;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


