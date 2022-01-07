#version 310 es
precision mediump float;

void main_1() {
  int x_1 = int((uint(30) >> uint(40)));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


