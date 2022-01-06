#version 310 es
precision mediump float;

void main_1() {
  if (false) {
    if (false) {
    }
  } else {
    if (false) {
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


