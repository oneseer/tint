#version 310 es
precision mediump float;

struct S {
  mat3x2 matrix;
  vec3 vector;
};

uniform S data;

void tint_symbol() {
  vec2 x = (data.matrix * data.vector);
  return;
}
void main() {
  tint_symbol();
}


