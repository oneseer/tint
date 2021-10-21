SKIP: FAILED

#version 310 es
precision mediump float;

void main_1() {
  ivec2 x_30 = ivec2(30, 40);
  vec2 x_1 = vec2(asuint(x_30));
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
ERROR: 0:6: 'asuint' : no matching overloaded function found 
ERROR: 0:6: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



