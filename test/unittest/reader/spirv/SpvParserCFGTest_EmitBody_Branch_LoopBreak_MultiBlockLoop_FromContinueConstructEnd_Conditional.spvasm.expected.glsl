#version 310 es
precision mediump float;

uint var_1 = 0u;

void main_1() {
  while (true) {
    {
      var_1 = 1u;
      if (false) {
      } else {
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


