#version 310 es
precision mediump float;

void main_1() {
  mat2x3 x_1 = mat2x3(vec3(50.0f, 60.0f, 70.0f), vec3(60.0f, 70.0f, 50.0f));
  mat3x2 x_2 = transpose(x_1);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


