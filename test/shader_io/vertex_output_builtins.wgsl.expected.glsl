#version 310 es
precision mediump float;

vec4 tint_symbol() {
  return vec4(1.0f, 2.0f, 3.0f, 4.0f);
}

void main() {
  vec4 inner_result = tint_symbol();
  gl_Position = inner_result;
  return;
}
