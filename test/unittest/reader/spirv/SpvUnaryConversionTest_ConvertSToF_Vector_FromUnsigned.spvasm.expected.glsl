SKIP: FAILED

#version 310 es
precision mediump float;

void main_1() {
  uvec2 x_30 = uvec2(10u, 20u);
  vec2 x_1 = vec2(asint(x_30));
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
ERROR: 0:6: 'asint' : no matching overloaded function found 
ERROR: 0:6: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



