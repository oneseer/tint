#version 310 es
precision mediump float;

void main_1() {
  switch(42u) {
    case 30u: {
      return;
      break;
    }
    case 20u: {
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


