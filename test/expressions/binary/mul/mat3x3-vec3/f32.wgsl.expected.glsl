#version 310 es
precision mediump float;

struct S {
  mat3 matrix;
  vec3 vector;
};

uniform S data;

void tint_symbol() {
  vec3 x = (data.matrix * data.vector);
  return;
}
void main() {
  tint_symbol();
}


