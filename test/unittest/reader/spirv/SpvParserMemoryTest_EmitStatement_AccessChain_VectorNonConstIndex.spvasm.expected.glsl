#version 310 es
precision mediump float;

uvec4 myvar = uvec4(0u, 0u, 0u, 0u);
uvec4 x_10 = uvec4(0u, 0u, 0u, 0u);

void main_1() {
  uint a_dynamic_index = x_10.z;
  myvar[a_dynamic_index] = 42u;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


