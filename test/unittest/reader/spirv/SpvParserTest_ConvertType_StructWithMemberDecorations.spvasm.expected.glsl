#version 310 es
precision mediump float;

struct S {
  float field0;
  vec2 field1;
  mat2 field2;
};

void x_100_1() {
  return;
}

void x_100() {
  x_100_1();
  return;
}
void main() {
  x_100();
}


