warning: code is unreachable
#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

void main_1() {
  uint x_25 = 0u;
  uint x_2 = (1u + 1u);
  x_25 = 1u;
  while (true) {
    {
      x_25 = x_2;
    }
  }
  x_25 = 2u;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


