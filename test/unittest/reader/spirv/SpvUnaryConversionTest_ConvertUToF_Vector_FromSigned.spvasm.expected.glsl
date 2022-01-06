#version 310 es
precision mediump float;

void main_1() {
  ivec2 x_30 = ivec2(30, 40);
  vec2 x_1 = vec2(uvec2(x_30));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


