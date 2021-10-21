SKIP: FAILED

#version 310 es
precision mediump float;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f() {
  uvec3 a = uvec3(1u, 2u, 3u);
  ivec3 b = asint(a);
  return;
}
void main() {
  f();
}


Error parsing GLSL shader:
ERROR: 0:7: 'asint' : no matching overloaded function found 
ERROR: 0:7: '=' :  cannot convert from ' const float' to ' temp highp 3-component vector of int'
ERROR: 0:7: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



