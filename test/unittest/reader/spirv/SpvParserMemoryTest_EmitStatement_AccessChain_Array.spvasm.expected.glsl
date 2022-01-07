#version 310 es
precision mediump float;

mat3x4 myvar = mat3x4(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

void main_1() {
  myvar[2u] = vec4(42.0f, 42.0f, 42.0f, 42.0f);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


