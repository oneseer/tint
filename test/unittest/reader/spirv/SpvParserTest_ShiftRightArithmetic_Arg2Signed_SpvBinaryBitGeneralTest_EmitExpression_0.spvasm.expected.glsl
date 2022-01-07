#version 310 es
precision mediump float;

void main_1() {
  uint x_1 = uint((int(10u) >> uint(30)));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


