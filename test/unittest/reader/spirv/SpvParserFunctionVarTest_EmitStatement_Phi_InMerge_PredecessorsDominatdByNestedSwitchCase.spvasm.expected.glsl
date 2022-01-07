#version 310 es
precision mediump float;

struct S {
  uint field0;
  float field1;
  uint field2[2];
};

void main_1() {
  uint x_41_phi = 0u;
  switch(1u) {
    default: {
      /* fallthrough */
    }
    case 0u: {
      /* fallthrough */
    }
    case 1u: {
      if (true) {
      } else {
        x_41_phi = 0u;
        break;
      }
      x_41_phi = 1u;
      break;
    }
  }
  uint x_41 = x_41_phi;
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


