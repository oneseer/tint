#version 310 es
precision mediump float;

void main_1() {
  uint x_1 = 0u;
  x_1 = 42u;
  x_1 = 0u;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


