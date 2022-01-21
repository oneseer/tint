#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

void main_1() {
  ivec2 x_200 = ivec2(0, 0);
  if (true) {
    x_200 = ivec2(0, 0);
    x_200[1] = 3;
  } else {
    return;
  }
  ivec2 x_201 = x_200;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


