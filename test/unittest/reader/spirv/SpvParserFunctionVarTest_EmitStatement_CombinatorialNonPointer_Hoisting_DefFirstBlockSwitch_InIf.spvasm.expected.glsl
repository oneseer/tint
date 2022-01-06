#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

uint x_200 = 0u;

void main_1() {
  if (true) {
    uint x_1 = 1u;
    switch(1u) {
      case 0u: {
        break;
      }
      default: {
        break;
      }
    }
    x_200 = x_1;
  }
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


