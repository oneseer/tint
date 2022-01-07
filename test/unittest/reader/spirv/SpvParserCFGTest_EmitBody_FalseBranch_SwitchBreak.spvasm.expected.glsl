#version 310 es
precision mediump float;

void main_1() {
  switch(20u) {
    case 20u: {
      if (false) {
      } else {
        break;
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


