#version 310 es
precision mediump float;

void main_1() {
  switch(42u) {
    case 200u:
    case 300u: {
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


