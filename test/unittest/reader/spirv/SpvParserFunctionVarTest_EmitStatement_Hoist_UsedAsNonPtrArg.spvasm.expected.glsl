#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

void x_500(int x_501) {
  return;
}

void main_1() {
  int x_200 = 0;
  if (true) {
    x_200 = 1;
  } else {
    return;
  }
  x_500(x_200);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


