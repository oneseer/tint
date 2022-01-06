#version 310 es
precision mediump float;

void main_1() {
  float x_1 = (50.0f - (60.0f * floor((50.0f / 60.0f))));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


