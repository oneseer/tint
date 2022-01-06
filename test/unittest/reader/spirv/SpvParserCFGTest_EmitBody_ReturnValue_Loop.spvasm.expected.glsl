warning: code is unreachable
#version 310 es
precision mediump float;

uint x_200() {
  while (true) {
    return 2u;
  }
  return 3u;
}

void main_1() {
  uint x_11 = x_200();
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


