#version 310 es
precision mediump float;

void main_1() {
  bvec2 x_1 = notEqual(bvec2(true, false), bvec2(false, true));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


