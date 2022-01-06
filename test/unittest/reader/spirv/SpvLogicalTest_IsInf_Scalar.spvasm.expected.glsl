warning: use of deprecated intrinsic
#version 310 es
precision mediump float;

void main_1() {
  bool x_1 = isinf(50.0f);
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


