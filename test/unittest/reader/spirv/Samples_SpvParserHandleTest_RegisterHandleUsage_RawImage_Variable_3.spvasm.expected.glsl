#version 310 es
precision mediump float;

uniform highp sampler2D x_20;

void main_1() {
  uvec2 x_125 = uvec2(textureSize(x_20, int(1u)));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


