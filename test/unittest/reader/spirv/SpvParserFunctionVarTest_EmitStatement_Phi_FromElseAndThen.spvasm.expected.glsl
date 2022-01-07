warning: code is unreachable
#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

uint x_1 = 0u;
bool x_7 = false;
bool x_8 = false;

void main_1() {
  bool x_101 = x_7;
  bool x_102 = x_8;
  while (true) {
    uint x_2_phi = 0u;
    if (x_101) {
      break;
    }
    if (x_102) {
      x_2_phi = 0u;
      {
        x_1 = x_2_phi;
      }
      continue;
    } else {
      x_2_phi = 1u;
      {
        x_1 = x_2_phi;
      }
      continue;
    }
    x_2_phi = 0u;
    {
      x_1 = x_2_phi;
    }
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


