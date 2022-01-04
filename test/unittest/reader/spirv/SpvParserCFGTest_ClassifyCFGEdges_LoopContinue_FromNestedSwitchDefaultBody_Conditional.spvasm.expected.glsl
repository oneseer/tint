#version 310 es
precision mediump float;

void main_1() {
  while (true) {
    if (false) {
    } else {
      break;
    }
    switch(42u) {
      default: {
        if (true) {
          continue;
        }
        break;
      }
      case 79u: {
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


