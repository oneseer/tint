SKIP: FAILED

#version 310 es
precision mediump float;

void main_1() {
  bvec2 x_1 = (uvec2(10u, 20u) == uvec2(20u, 10u));
  return;
}

void tint_symbol() {
  main_1();
  return;
}
void main() {
  tint_symbol();
}


Error parsing GLSL shader:
ERROR: 0:5: '=' :  cannot convert from ' const bool' to ' temp 2-component vector of bool'
ERROR: 0:5: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



