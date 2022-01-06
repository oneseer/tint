#version 310 es
precision mediump float;

void main_1() {
  bvec2 x_1 = greaterThanEqual(uvec2(ivec2(30, 40)), uvec2(20u, 10u));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


