SKIP: FAILED

#version 310 es
precision mediump float;

void main_1() {
  uvec2 x_1 = asuint((asint(uvec2(10u, 20u)) >> asuint(ivec2(30, 40))));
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
ERROR: 0:5: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



