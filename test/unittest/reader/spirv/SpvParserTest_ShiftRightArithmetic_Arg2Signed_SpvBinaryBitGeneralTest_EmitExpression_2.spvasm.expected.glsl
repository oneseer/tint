#version 310 es
precision mediump float;

void main_1() {
  uvec2 x_1 = uvec2((ivec2(uvec2(10u, 20u)) >> uvec2(ivec2(30, 40))));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


