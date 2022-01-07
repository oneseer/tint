#version 310 es
precision mediump float;

void main_1() {
  switch(42u) {
    default: {
      /* fallthrough */
    }
    case 200u: {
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


