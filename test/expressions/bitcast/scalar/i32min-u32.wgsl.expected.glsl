SKIP: FAILED

#version 310 es
precision mediump float;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f() {
  uint b = asuint(-2147483648);
  return;
}
void main() {
  f();
}


Error parsing GLSL shader:
ERROR: 0:6: 'asuint' : no matching overloaded function found 
ERROR: 0:6: '=' :  cannot convert from ' const float' to ' temp highp uint'
ERROR: 0:6: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



