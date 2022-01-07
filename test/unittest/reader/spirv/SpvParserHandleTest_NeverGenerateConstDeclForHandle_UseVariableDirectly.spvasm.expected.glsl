#version 310 es
precision mediump float;

uniform highp sampler2D x_2;


void main_1() {
  vec4 var_1 = vec4(0.0f, 0.0f, 0.0f, 0.0f);
  vec4 x_22 = texture(x_2, vec2(0.0f, 0.0f));
  vec4 x_26 = texture(x_2, vec2(0.0f, 0.0f));
  var_1 = (x_22 + x_26);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


