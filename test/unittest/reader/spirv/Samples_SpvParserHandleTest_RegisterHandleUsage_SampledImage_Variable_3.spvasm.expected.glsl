#version 310 es
precision mediump float;


uniform highp sampler2D x_20;

void main_1() {
  vec4 x_131 = textureLod(x_20, vec2(0.0f, 0.0f), 0.0f);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


