#version 310 es
precision mediump float;

void main_1() {
  float x_1 = 0.0f;
  x_1 = 42.0f;
  x_1 = 0.0f;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


