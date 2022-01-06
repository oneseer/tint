#version 310 es
precision mediump float;

uvec4 myvar = uvec4(0u, 0u, 0u, 0u);

void main_1() {
  myvar.z = 42u;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


