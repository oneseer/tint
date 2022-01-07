#version 310 es
precision mediump float;

void main_1() {
  while (true) {
    if (false) {
    } else {
      break;
    }
    switch(42u) {
      case 45u: {
        break;
      }
      case 40u: {
        continue;
        break;
      }
      default: {
        break;
      }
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


