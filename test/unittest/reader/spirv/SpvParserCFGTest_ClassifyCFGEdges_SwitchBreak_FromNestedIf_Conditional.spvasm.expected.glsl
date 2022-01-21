#version 310 es
precision mediump float;

void main_1() {
  switch(42u) {
    case 20u: {
      if (false) {
        if (true) {
          break;
        }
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


