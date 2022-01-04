#version 310 es
precision mediump float;

uint x_50(uint x_51, uint x_52) {
  return (x_51 + x_52);
}

void x_100_1() {
  uint x_1 = x_50(42u, 84u);
  return;
}

void x_100() {
  x_100_1();
  return;
}
void main() {
  x_100();
}


