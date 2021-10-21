SKIP: FAILED

#version 310 es
precision mediump float;

layout(local_size_x = 1, local_size_y = 1, local_size_z = 1) in;
void f() {
  vec3 a = vec3(1.0f, 2.0f, 3.0f);
  vec3 b = asfloat(a);
  return;
}
void main() {
  f();
}


Error parsing GLSL shader:
ERROR: 0:7: 'asfloat' : no matching overloaded function found 
ERROR: 0:7: '=' :  cannot convert from ' const float' to ' temp mediump 3-component vector of float'
ERROR: 0:7: '' : compilation terminated 
ERROR: 3 compilation errors.  No code generated.



