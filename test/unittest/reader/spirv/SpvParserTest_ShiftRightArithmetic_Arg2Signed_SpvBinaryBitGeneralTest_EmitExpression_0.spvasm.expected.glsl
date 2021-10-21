SKIP: FAILED

#version 310 es
precision mediump float;

void main_1() {
  uint x_1 = asuint((asint(10u) >> asuint(30)));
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



