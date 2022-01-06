warning: use of deprecated intrinsic
#version 310 es
precision mediump float;

void main_1() {
  bvec2 x_1 = isnan(vec2(50.0f, 60.0f));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


