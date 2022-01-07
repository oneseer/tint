#version 310 es
precision mediump float;

uint x_50() {
  return 42u;
}

void x_100_1() {
  uint x_1 = x_50();
  return;
}

void x_100() {
  x_100_1();
  return;
}
void main() {
  x_100();
}


