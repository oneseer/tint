SKIP: FAILED

#version 310 es
precision mediump float;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f() {
  vec3 a = vec3(1.0f, 2.0f, 3.0f);
  uvec3 b = asuint(a);
  return;
}
void main() {
  f();
}


Error parsing GLSL shader:
ERROR: 0:7: 'asuint' : no matching overloaded function found 
ERROR: 0:7: '=' :  cannot convert from ' const float' to ' temp highp 3-component vector of uint'
ERROR: 0:7: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



