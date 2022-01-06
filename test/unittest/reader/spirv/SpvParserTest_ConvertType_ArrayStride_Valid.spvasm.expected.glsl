#version 310 es
precision mediump float;

struct tint_padded_array_element {
  uint el;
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


