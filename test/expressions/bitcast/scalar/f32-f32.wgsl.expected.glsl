SKIP: FAILED

#version 310 es
precision mediump float;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f() {
  float b = asfloat(1.0f);
  return;
}
void main() {
  f();
}


Error parsing GLSL shader:
ERROR: 0:6: 'asfloat' : no matching overloaded function found 
ERROR: 0:6: '' : compilation terminated 
ERROR: 2 compilation errors.  No code generated.



