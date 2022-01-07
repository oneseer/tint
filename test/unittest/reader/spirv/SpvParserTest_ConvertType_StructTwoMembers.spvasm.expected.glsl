#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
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


