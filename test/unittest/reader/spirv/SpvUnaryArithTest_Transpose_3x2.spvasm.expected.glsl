#version 310 es
precision mediump float;

void main_1() {
  mat3x2 x_1 = mat3x2(vec2(50.0f, 60.0f), vec2(60.0f, 50.0f), vec2(50.0f, 60.0f));
  mat2x3 x_2 = transpose(x_1);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


