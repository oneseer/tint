SKIP: FAILED

#version 310 es
precision mediump float;

void main_1() {
  ivec2 x_1 = asint((uvec2(10u, 20u) >> uvec2(20u, 10u)));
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
ERROR: 0:5: 'asint' : no matching overloaded function found 
ERROR: 0:5: '=' :  cannot convert from ' const float' to ' temp mediump 2-component vector of int'
ERROR: 0:5: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



