#version 310 es
precision mediump float;

void main_1() {
  while (true) {
    if (false) {
    } else {
      break;
    }
    while (true) {
      if (true) {
      } else {
        break;
      }
      {
        if (false) {
        } else {
          break;
        }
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


