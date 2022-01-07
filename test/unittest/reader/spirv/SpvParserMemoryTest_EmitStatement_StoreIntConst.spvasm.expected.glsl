#version 310 es
precision mediump float;

void main_1() {
  int x_1 = 0;
  x_1 = 42;
  x_1 = 0;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


