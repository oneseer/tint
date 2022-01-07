warning: code is unreachable
#version 310 es
precision mediump float;

void main_1() {
  while (true) {
    discard;
  }
  discard;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


