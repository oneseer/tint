#version 310 es
precision mediump float;

void main_1() {
  switch(42u) {
    case 50u: {
      if (false) {
      }
      break;
    }
    case 20u: {
      if (false) {
      }
      break;
    }
    default: {
      break;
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


